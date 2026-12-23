#!/usr/bin/env python3
"""Land a branch on hab3x: rebase and check it, build it clean, then merge it under the shared lock.

    .venv/bin/python -I tools/land.py --check [--add NAME ...]  # rebase onto hab3x, write the lists again, ratchet,
                                                                # checks, and what hab3x gained that your files use
        [--raise FOLDER PROBLEM N --reason "lead ruling: ..."]  # raise one ratchet cell by N (lead's ruling only)
    .venv/bin/python -I tools/land.py --build                   # clean build through the slot gate; 19 hashes vs base;
                                                                # functions.tsv and the lists written from it
    .venv/bin/python -I tools/land.py --land "what changed"     # lock, rebase, refuse if the build is stale, checks,
                                                                # one commit, fast-forward hab3x, merge-log line, unlock
    .venv/bin/python -I tools/land.py --queue "what changed"    # instead of --build and --land: hand the branch, as
                                                                # --check left it, to the landing queue
    .venv/bin/python -I tools/land.py --train                   # the lander: every queued branch onto hab3x in order,
                                                                # ONE clean build and checks, then land them all
    .venv/bin/python -I tools/land.py --place-build             # put the last landing's build in the main checkout
                                                                # (for tools/publish/publish.py), if it is hab3x's

Run it from your own worktree, on your own branch, with nothing uncommitted. docs/CHECKS.md ("Landing a branch on
hab3x") says what each step does and why. The run's folders (lock, merge log, base hashes, slot gate, scratch) are found
from the main checkout: <workspace>/repos/Outbreak-decomp, so <workspace>/api-run and <workspace>/scratch-search.
"""
import argparse
import datetime
import importlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
from collections import namedtuple
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TARGET = "hab3x"
GAMES = {"file1": "SLPM_654.28", "file2": "SLPM_656.92"}
PROGRAMS = 19
POLL = 30                                                    # seconds between tries for a held lock
CLAIM = "(19 match, checks pass)"
TRAIN_CLAIM = "(train of {n}: 19 match, checks pass)"         # the combined build of the train's branches
AUDIT_SHARE = "0.02"                                         # the share of cache hits --build recompiles and compares
SQUASHED = "(squashed by land.py)"

# Files the tools write. On a rebase conflict hab3x's copy wins and the tools write them again.
GENERATED = re.compile(r"^(config/ratchet\.tsv|config/drafts_broken\.txt|config/[^/]+/functions\.tsv|config/progress/.*"
                       r"|docs/UNFINISHED\.md|docs/unfinished/.*|docs/ORIGINAL_BUGS\.md|docs/VERSIONS\.md"
                       r"|(src|libraries|include)/.+/README\.md)$")
SYMBOLS = re.compile(r"^config/[^/]+/[^/]*symbol_addrs\.txt$")
ADDRESS_NAME = re.compile(r"_([0-9A-F]{8})$")                # func_005B31B0, D_0023B7E0: a name made from an address
SYMBOLS_ONLY = "rebased over symbol-list-only changes; changed files recompiled"
ENTRY = re.compile(r"^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", re.M)
# What the build reads: the code, its config, and the build tools (found from their imports, see build_tools()).
BUILD_INPUT = re.compile(r"^(src|include|libraries|config)/")
NOT_BUILD_INPUT = re.compile(r"(\.md$|^config/(ratchet\.tsv|drafts_broken\.txt|names_without_evidence\.txt"
                             r"|progress/.*|donors/.*|[^/]+/functions\.tsv)$)")
INCLUDE = re.compile(r'^\s*[#.]include\s+"([^"]+)"', re.M)
RESULT = re.compile(r"^\[([a-z0-9.]+)\] OK +([0-9a-f]{40})", re.M)
UNFINISHED_ROW = re.compile(r"^\| `(\w+)` \| `(\w+)` ([0-9A-F]{8}) \|", re.M)
RULING = "lead ruling:"
Raise = namedtuple("Raise", "folder problem n reason")      # one ratchet cell raised on the lead's ruling
LEFT = re.compile(r"\*\*[\d,]+ functions are unfinished: ([\d,]+) in File 1 and ([\d,]+) in File 2\.")


class Refused(Exception):
    """A step that must not go on; the message says why and what to do."""


# --- git -----------------------------------------------------------------------------------------------------------

def git(where, *args, check=True, env=None):
    r = subprocess.run(["git", *args], cwd=where, capture_output=True, text=True,
                       env={**os.environ, **(env or {})})
    if check and r.returncode:
        raise Refused(f"git {' '.join(args)}: {(r.stderr or r.stdout).strip()}")
    return r.stdout.strip() if check else r


def changed_files(where, old, new="HEAD"):
    return set(git(where, "diff", "--name-only", "--no-renames", old, new).split())


def is_ancestor(where, old, new="HEAD"):
    return git(where, "merge-base", "--is-ancestor", old, new, check=False).returncode == 0


def require_clean(where):
    if dirty := git(where, "status", "--porcelain", "--untracked-files=normal"):
        raise Refused("commit or remove these first:\n" + dirty)


def branch_of(where):
    name = git(where, "symbolic-ref", "--short", "-q", "HEAD", check=False).stdout.strip()
    if not name or name == TARGET:
        raise Refused(f"run this on your own branch in your own worktree, not on {TARGET} or a detached HEAD")
    return name


# --- the lock ------------------------------------------------------------------------------------------------------

class Lock:
    """The shared merge lock: a folder made with mkdir (atomic) and a file saying who holds it. A held lock is waited
    for, never broken; it is released only while the owner file still holds this landing's own line."""

    def __init__(self, folder, line, wait_minutes):
        self.folder, self.owner, self.line = Path(folder), Path(f"{folder}.owner"), line
        self.deadline = time.monotonic() + wait_minutes * 60

    def __enter__(self):
        said = False
        while True:
            try:
                self.folder.mkdir()
                break
            except FileExistsError:
                held_by = self.owner.read_text().strip() if self.owner.exists() else "(no owner file yet)"
                if time.monotonic() >= self.deadline:
                    raise Refused(f"the merge lock is held by: {held_by}. Gave up waiting; the lock was not touched")
                if not said:
                    print(f"land: waiting for the merge lock, held by: {held_by}", flush=True)
                    said = True
                time.sleep(max(0.0, min(POLL, self.deadline - time.monotonic())))
        try:
            self.owner.write_text(self.line + "\n")
        except BaseException:
            self.folder.rmdir()
            raise
        return self

    def __exit__(self, *_):
        release(self.folder, self.line)


def release(folder, line):
    """Remove the lock only if its owner file holds `line`. True when removed."""
    owner = Path(f"{folder}.owner")
    held_by = owner.read_text().strip() if owner.exists() else None
    if held_by != line:
        print(f"land: the merge lock's owner is now {held_by!r}, not this landing: left as it is", file=sys.stderr)
        return False
    owner.unlink()
    Path(folder).rmdir()
    return True


# --- rebase --------------------------------------------------------------------------------------------------------

def rebase_in_progress(where):
    gd = Path(git(where, "rev-parse", "--absolute-git-dir"))
    return (gd / "rebase-merge").exists() or (gd / "rebase-apply").exists()


def merge_symbol_lists(text):
    """A symbol list with conflict markers -> both sides' lines, or None when the two sides give one name two
    addresses or one address two names (that needs a person)."""
    out, ours, theirs, side = [], [], [], None
    for line in text.splitlines(keepends=True):
        if line.startswith("<<<<<<< "):
            side, ours, theirs = "ours", [], []
        elif line.startswith("=======") and side == "ours":
            side = "theirs"
        elif line.startswith(">>>>>>> ") and side == "theirs":
            seen = {m[1]: m[2].lower() for m in ENTRY.finditer("".join(ours))}
            at = {a: n for n, a in seen.items()}
            for m in ENTRY.finditer("".join(theirs)):
                if seen.get(m[1], m[2].lower()) != m[2].lower() or at.get(m[2].lower(), m[1]) != m[1]:
                    return None
            out += ours + [line for line in theirs if line not in ours]
            side = None
        elif side == "ours":
            ours.append(line)
        elif side == "theirs":
            theirs.append(line)
        else:
            out.append(line)
    return "".join(out)


def rebase(where, onto):
    """Rebase the branch onto `onto`. Generated files and the ratchet take hab3x's side (the tools write them again
    afterwards); symbol lists keep both sides' lines. Anything else stops the rebase and puts the branch back."""
    if is_ancestor(where, onto):
        return False
    r = git(where, "rebase", onto, check=False)
    env = {"GIT_EDITOR": "true"}
    while rebase_in_progress(where):
        conflicted = git(where, "diff", "--name-only", "--diff-filter=U").split()
        by_hand = [f for f in conflicted if not GENERATED.match(f) and not SYMBOLS.match(f)]
        for f in conflicted:
            if f in by_hand:
                continue
            if GENERATED.match(f):
                if git(where, "cat-file", "-e", f":2:{f}", check=False).returncode == 0:
                    git(where, "checkout", "--ours", "--", f)
                    git(where, "add", "--", f)
                else:
                    git(where, "rm", "-q", "--", f)
            elif (merged := merge_symbol_lists((Path(where) / f).read_text())) is None:
                by_hand.append(f)
            else:
                (Path(where) / f).write_text(merged)
                git(where, "add", "--", f)
        if by_hand or (not conflicted and r.returncode):
            git(where, "rebase", "--abort", check=False)
            raise Refused("the rebase stopped on files to merge by hand (the branch is back as it was): "
                          + ", ".join(by_hand or [(r.stderr or r.stdout).strip()]))
        if git(where, "diff", "--cached", "--quiet", check=False).returncode == 0:
            r = git(where, "rebase", "--skip", check=False, env=env)
        else:
            r = git(where, "rebase", "--continue", check=False, env=env)
    return True


# --- the lists and the ratchet -------------------------------------------------------------------------------------

def tool(where, *args):
    r = subprocess.run([sys.executable, "-I", f"tools/{args[0]}", *args[1:]], cwd=where, capture_output=True, text=True)
    return r.returncode, (r.stdout + r.stderr).strip()


def regenerate(where):
    """Write every generated list again, in the order the brief gives: the C comments' lines first (game_lines.py and
    name_lines.py --mark, only when their check fails), then the lists that read them (signs before the pages)."""
    for name in ("game_lines.py", "name_lines.py"):
        if tool(where, name, "--check")[0] and (failed := tool(where, name, "--mark"))[0]:
            raise Refused(f"tools/{name} --mark failed:\n{failed[1][-2000:]}")
    for args in (("signs.py",), ("skipped.py", "--mark"), ("bugs.py", "--write"), ("todo.py", "--write"),
                 ("versions.py",), ("drafts.py", "--known")):
        code, said = tool(where, *args)
        if code:
            raise Refused(f"tools/{' '.join(args)} failed:\n{said[-2000:]}")


def refresh_lists(where, built):
    """After a clean build of `built` (HEAD): write config/<ELF>/functions.tsv again from the build's link maps
    (tools/functions.py --from-disc) and the lists that read it, and commit what changed, so that a function put back to
    assembly shows as unfinished again and the lists never go stale. The new commit changes no build input, so the
    build still stands for the branch. Returns the new commit, or None when nothing changed."""
    code, said = tool(where, "functions.py", "--from-disc")
    if code:
        raise Refused(f"tools/functions.py --from-disc failed:\n{said[-2000:]}")
    regenerate(where)
    git(where, "add", "-A")
    if git(where, "diff", "--cached", "--quiet", check=False).returncode == 0:
        return None
    tools = build_tools(where)
    inputs = [f for f in git(where, "diff", "--cached", "--name-only").split() if is_build_input(f, tools)]
    git(where, "commit", "-q", "-m", f"Lists written again from the clean build of {built[:9]}")
    if inputs:
        raise Refused("writing the lists again changed what the build reads (committed; run --build again): "
                      + ", ".join(inputs))
    return git(where, "rev-parse", "HEAD")


def symbol_names(where, elf, program):
    """{address: name} from the symbol lists a program's split reads, later lists winning."""
    found = {}
    spec = Path(where, "config", elf, f"{program}.yaml")
    for rel in re.findall(r"config/\S+symbol_addrs\.txt", spec.read_text() if spec.exists() else ""):
        if (path := Path(where, rel)).exists():
            found |= {int(m[2], 16): m[1] for m in ENTRY.finditer(path.read_text())}
    return found


def finished_functions(where, onto):
    """Functions on hab3x's unfinished pages that the branch's pages no longer list, under their names now."""
    names = []
    for page, elf in GAMES.items():
        rel = f"docs/unfinished/{page}.md"
        before = {(p, a): n for n, p, a in UNFINISHED_ROW.findall(git(where, "show", f"{onto}:{rel}"))}
        now = {(p, a) for _, p, a in UNFINISHED_ROW.findall(Path(where, rel).read_text())}
        for program, address in sorted(set(before) - now):
            names.append(symbol_names(where, elf, program).get(int(address, 16), before[program, address]))
    return list(dict.fromkeys(names))


def ratchet(where, names):
    """ratchet.py --add for newly finished functions of the games' own code, else --update. Library functions (the
    ratchet leaves library code out) and functions both games already built (a shared C body that a game now links,
    e.g. after a symbol split; they bring no new code) need no allowance, so they are dropped. Returns (names added,
    names dropped, what it said)."""
    names, dropped = list(names), []
    while True:
        code, said = tool(where, "ratchet.py", *(("--add", *names) if names else ("--update",)))
        if not code:
            return names, dropped, said.splitlines()[-1]
        needless = (re.search(r"no C file of the games' own code defines (\w+)", said)
                    or re.search(r"ratchet: (\w+) is not new: its games already had C for it", said))
        if not needless or needless[1] not in names:
            raise Refused(f"tools/ratchet.py refused:\n{said[-3000:]}")
        names.remove(needless[1])
        dropped.append(needless[1])


def raises(cells, reasons):
    """--raise FOLDER PROBLEM N and --reason pairs -> [Raise]. Each raise needs its own reason, starting "lead ruling:"
    (the brief allows a raise only on the lead's ruling), and N must be a whole number above 0."""
    if len(reasons) != len(cells):
        raise Refused(f"give each --raise its own --reason (\"{RULING} ...\"): {len(cells)} raises, "
                      f"{len(reasons)} reasons")
    out = []
    for (folder, problem, n), reason in zip(cells, reasons):
        if not reason or not reason.strip().lower().startswith(RULING) or not reason.strip()[len(RULING):].strip():
            raise Refused(f"--raise {folder} {problem} {n}: the reason must say \"{RULING} <what the lead ruled>\"")
        if not n.isdigit() or int(n) < 1:
            raise Refused(f"--raise {folder} {problem} {n}: N must be a whole number above 0")
        out.append(Raise(folder, problem, int(n), reason.strip()))
    return out


def apply_raises(path, cells):
    """Raise each named cell of a ratchet.tsv by exactly its N (a folder without a row gets one)."""
    lines = Path(path).read_text().splitlines(keepends=True)
    at = next(i for i, line in enumerate(lines) if line.startswith("folder\t"))
    head = lines[at].rstrip("\n").split("\t")
    for r in cells:
        if r.problem not in head[1:]:
            raise Refused(f"--raise: no problem {r.problem!r} in config/ratchet.tsv (columns: {', '.join(head[1:])})")
        col = head.index(r.problem)
        row = next((i for i, line in enumerate(lines) if line.split("\t")[0] == r.folder and i > at), None)
        if row is None:
            lines.append("\t".join([r.folder, *["0"] * (len(head) - 1)]) + "\n")
            row = len(lines) - 1
        cells_now = lines[row].rstrip("\n").split("\t")
        cells_now[col] = str(int(cells_now[col]) + r.n)
        lines[row] = "\t".join(cells_now) + "\n"
    Path(path).write_text("".join(lines))


def raise_lines(cells):
    return [f"Ratchet raised: {r.folder} {r.problem} +{r.n} ({r.reason})" for r in cells]


def squashed_subjects(where, onto):
    """The branch's commit subjects as a list, taking the list out of commits this tool made earlier."""
    lines = []
    for commit in git(where, "rev-list", "--reverse", f"{onto}..HEAD").split():
        subject, _, body = git(where, "log", "-1", "--format=%s%n%b", commit).partition("\n")
        if subject.endswith(SQUASHED):
            lines += [line for line in body.splitlines() if line.startswith("- ")]
        else:
            lines.append(f"- {subject}")
    return "\n".join(lines)


def squash(where, onto, extra_names, message, cells=()):
    """Make the branch one commit on `onto`, with hab3x's ratchet numbers, the lists written again, any lead-ruled
    raises (`cells`) applied, and the ratchet's --add run for the functions the branch finishes. The raises go before
    --add, which refuses numbers above what is allowed, and into the commit message. Doing it on one commit avoids the trap in docs/CHECKS.md, "After
    a rebase": --add says "not new" when the function sits in a commit that also changed the numbers. On failure the
    branch is put back as it was."""
    head = git(where, "rev-parse", "HEAD")
    subjects = squashed_subjects(where, onto)
    try:
        git(where, "reset", "-q", "--soft", onto)
        git(where, "checkout", onto, "--", "config/ratchet.tsv")
        regenerate(where)
        if cells:
            apply_raises(Path(where, "config/ratchet.tsv"), cells)
        added, dropped, said = ratchet(where, dict.fromkeys([*extra_names, *finished_functions(where, onto)]))
        git(where, "add", "-A")
        if git(where, "diff", "--cached", "--quiet", check=False).returncode == 0:
            raise Refused(f"the branch changes nothing on {TARGET}: nothing to land")
        raised = "\n".join(raise_lines(cells))
        git(where, "commit", "-q", "-m", f"{message} {SQUASHED}" + (f"\n\n{raised}" if raised else "")
            + (f"\n\nSquashed:\n{subjects}" if subjects else ""))
    except BaseException:
        git(where, "reset", "-q", "--hard", head)
        git(where, "clean", "-fdq", "--", "docs", "config", "src", "libraries", "include")
        raise
    return added, dropped, said


# --- what the build read -------------------------------------------------------------------------------------------

def build_tools(where):
    """configure.py, tools/build.py and the project modules they import, and the compiler list."""
    found, todo = set(), ["configure.py", "tools/build.py"]
    while todo:
        rel = todo.pop()
        if rel in found or not (path := Path(where, rel)).exists():
            continue
        found.add(rel)
        todo += [f"tools/{m}.py" for m in re.findall(r"^(?:import|from) (\w+)", path.read_text(), re.M)]
    return found | {"tools/compilers.json"}


def is_build_input(rel, tools):
    return rel in tools or (bool(BUILD_INPUT.match(rel)) and not NOT_BUILD_INPUT.search(rel))


def included(where, files):
    """Headers the files include, followed through the headers they include (from the file's folder, then include/)."""
    seen, todo = set(), [f for f in files if f.endswith((".c", ".h", ".s", ".inc"))]
    while todo:
        rel = todo.pop()
        path = Path(where, rel)
        if not path.exists():
            continue
        for name in INCLUDE.findall(path.read_text(errors="replace")):
            for place in (path.parent / name, Path(where, "include", name)):
                if place.exists():
                    hit = os.path.relpath(place.resolve(), Path(where).resolve())
                    if hit not in seen:
                        seen.add(hit)
                        todo.append(hit)
                    break
    return seen


def removed_symbols(where, old, new):
    """Names hab3x took out of a symbol list between old and new (renamed away), not put back elsewhere."""
    diff = git(where, "diff", "--no-renames", "-U0", old, new, "--", "config/*symbol_addrs.txt")
    gone = {m[1] for m in re.finditer(r"^-(\w+)\s*=", diff, re.M)}
    return gone - {m[1] for m in re.finditer(r"^\+(\w+)\s*=", diff, re.M)}


def list_lines(where, commit, rel):
    """The lines of a symbol list at a commit, as a set (empty when the commit has no such file)."""
    r = git(where, "show", f"{commit}:{rel}", check=False)
    return {line.strip() for line in r.stdout.splitlines() if line.strip()} if r.returncode == 0 else set()


def touched(lines):
    """(names, addresses) of the symbol lines among `lines`."""
    found = [m for line in lines if (m := ENTRY.match(line))]
    return {m[1] for m in found}, {int(m[2], 16) for m in found}


def symbol_list_reasons(where, rel, built, built_base, onto, words):
    """Why a symbol list that both hab3x and the branch changed since the clean build needs a new build. Empty when
    the list now on the branch is the plain union of the two sides' line changes, hab3x's changed lines share no name
    or address with the branch's changed lines, and the branch's code (`words`, its identifiers) uses none of the
    names hab3x's lines add, remove or move, by name or by address name (func_<address>, D_<address>)."""
    base, theirs = list_lines(where, built_base, rel), list_lines(where, onto, rel)
    ours, now = list_lines(where, built, rel), list_lines(where, "HEAD", rel)
    if now != (theirs - (base - ours)) | (ours - base):
        return [f"{rel}: the two sides' lines did not merge as a plain union"]
    their_names, their_addresses = touched(theirs ^ base)
    my_names, my_addresses = touched(ours ^ base)
    by_address = {m[1] for w in words if (m := ADDRESS_NAME.search(w))}
    reasons = [f"{rel}: {name} changed on both {TARGET} and the branch" for name in sorted(their_names & my_names)]
    reasons += [f"{rel}: 0x{a:08X} changed on both {TARGET} and the branch"
                for a in sorted(their_addresses & my_addresses)]
    reasons += [f"{rel}: {name} changed on {TARGET}, and the branch's code uses it"
                for name in sorted(their_names & words)]
    reasons += [f"{rel}: 0x{a:08X} changed on {TARGET}, and the branch's code uses its address name"
                for a in sorted(their_addresses) if f"{a:08X}" in by_address]
    return reasons


def branch_code(where, mine):
    """The text of the C files and headers the branch changed."""
    return " ".join(Path(where, f).read_text(errors="replace") for f in sorted(mine)
                    if f.endswith((".c", ".h")) and Path(where, f).exists())


def lists_changed_on_both(where, built, built_base, onto):
    """The symbol lists that differ from the clean build's and that both hab3x and the branch changed."""
    gained = changed_files(where, built_base, onto)
    return sorted(f for f in changed_files(where, built) & gained & changed_files(where, onto) if SYMBOLS.match(f))


def rebuild_reasons(where, built, built_base, onto):
    """Why a clean build of `built` (made on hab3x at `built_base`) does not stand for HEAD (now on `onto`). Empty
    when every build input that differs came from hab3x and is neither one of the branch's own files nor a header
    they include, no build tool changed, and no name the branch's code uses was renamed away. A symbol list is the
    one file both sides may change: it is judged line by line (symbol_list_reasons)."""
    tools = build_tools(where)
    differs = {f for f in changed_files(where, built) if is_build_input(f, tools)}
    gained = changed_files(where, built_base, onto)
    mine = {f for f in changed_files(where, onto) if is_build_input(f, tools)}
    used = mine | included(where, mine)
    code = branch_code(where, mine)
    words = set(re.findall(r"\w+", code))
    reasons = []
    for f in sorted(differs):
        if f not in gained:
            reasons.append(f"{f}: changed on the branch after the build")
        elif f in mine and SYMBOLS.match(f):
            reasons += symbol_list_reasons(where, f, built, built_base, onto, words)
        elif f in mine:
            reasons.append(f"{f}: changed on both {TARGET} and the branch")
        elif f in used:
            reasons.append(f"{f}: changed on {TARGET}, and the branch's files include it")
        elif f in tools:
            reasons.append(f"{f}: a build tool changed on {TARGET}")
    for name in sorted(removed_symbols(where, built_base, onto)):
        if re.search(rf"\b{name}\b", code):
            reasons.append(f"{name}: renamed on {TARGET}, and the branch's code still uses it")
    return reasons


def recompile(where, files):
    """Compile each C file for every game it is built for, with the compiler and flags the build gives it (as
    tools/try.py does). Returns ["file (game): what the compiler said"] for the ones that fail. The build modules
    work on the tree this tool sits in, so `where` must be that tree."""
    if Path(where).resolve() != ROOT:
        raise Refused(f"land.py compiles only its own tree ({ROOT}), not {where}")
    sys.path.insert(0, str(ROOT / "tools"))
    trying, folders, builder = (importlib.import_module(m) for m in ("try", "folders", "build"))   # try is a keyword
    failed = []
    (ROOT / "build").mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="land-", dir=ROOT / "build") as own:
        for rel in files:
            built_for = folders.built_for(rel)
            for game in (["f1", "f2"] if built_for == folders.BOTH else [built_for]):
                cc, flags = builder.compiler_for(ROOT / rel, game)
                said = trying.compile_errors(ROOT / rel, cc, f"{flags} -DVERSION_{game.upper()}", Path(own) / "land.o")
                if said:
                    failed.append(f"{rel} ({game}): {said.strip()[-600:]}")
    return failed


# --- the build -----------------------------------------------------------------------------------------------------

def compare(log_text, base_text):
    """(programs built OK, [differences]) of a build log against the base results' program hashes."""
    built, base = dict(RESULT.findall(log_text)), dict(RESULT.findall(base_text))
    differ = [f"{p}: {'hash differs' if p in built else 'not built OK'}" for p in sorted(base)
              if built.get(p) != base[p]]
    differ += [f"{p}: not in the base results" for p in sorted(set(built) - set(base))]
    return len(built), differ


def record_path(where):
    return Path(git(where, "rev-parse", "--absolute-git-dir")) / "land.json"


def read_record(where):
    path = record_path(where)
    return json.loads(path.read_text()) if path.exists() else {}


def write_record(where, record):
    record_path(where).write_text(json.dumps(record, indent=1) + "\n")


# --- the three steps -----------------------------------------------------------------------------------------------

class Run:
    """The run's places, found from the main checkout (<workspace>/repos/<main>)."""

    def __init__(self, where, agent, scratch):
        self.where = where
        self.main = Path(git(where, "rev-parse", "--path-format=absolute", "--git-common-dir")).parent
        self.home = self.main.parent.parent
        self.api = self.home / "api-run"
        self.lock = self.api / "merge.lock"
        self.log = self.api / "merge-log.md"
        self.base = self.api / "audit" / "base-results.txt"
        self.slot = self.home / "scratch-search" / "slot.py"
        self.cross = self.home / "tools" / "mips-wrap" / "mips-linux-gnu-"
        self.queue = self.api / "land-queue.jsonl"
        self.queue_lock = self.api / "land-queue.lock"
        self.dropped = self.api / "land-queue-dropped.md"
        self.last_build = self.api / "last-landing-build.json"
        self.cache = self.home / "objcache"
        self.agent = agent
        self.scratch = Path(scratch) if scratch else self.api / "rewrite" / "scratch" / agent


def overlap_report(where, record, base_then, onto):
    built = record.get("built")
    if built and built.get("equal"):
        reasons = rebuild_reasons(where, built["commit"], built["base"], onto)
        return (["land: the last clean build still stands (nothing hab3x gained touches your files)"] if not reasons
                else ["land: rebuild needed before --land; since the last clean build:", *("  " + r for r in reasons)])
    tools = build_tools(where)
    mine = {f for f in changed_files(where, onto) if is_build_input(f, tools)}
    shared = sorted((mine | included(where, mine)) & changed_files(where, base_then, onto))
    return ["land: no clean build recorded yet: run --build",
            *(f"  {f}: also changed on {TARGET} since your last base" for f in shared)]


def recorded_raises(record, cells):
    """The raises recorded by --check, with any given now replacing the one for the same cell."""
    kept = {(r[0], r[1]): Raise(*r) for r in record.get("raises", [])}
    kept |= {(r.folder, r.problem): r for r in cells}
    return list(kept.values())


def check(run, names, cells):
    where = run.where
    branch_of(where)
    require_clean(where)
    onto = git(where, "rev-parse", TARGET)
    base_then = git(where, "merge-base", "HEAD", onto)
    moved = rebase(where, onto)
    record = read_record(where)
    cells = recorded_raises(record, cells)
    added, dropped, said = squash(where, onto, names, f"WIP: {branch_of(where)} on {TARGET}", cells)
    record["names"] = sorted(set(record.get("names", [])) | set(names))
    record["raises"] = [list(r) for r in cells]
    write_record(where, record)
    head = git(where, "rev-parse", "--short", "HEAD")
    print(f"land: {'rebased onto' if moved else 'already on'} {onto[:9]}; the branch is one commit, {head}")
    print(f"land: ratchet --add {' '.join(added)}" if added else "land: ratchet --update (no newly finished function)")
    if dropped:
        print(f"land: library code, or built by both games already, left out of the ratchet: {' '.join(dropped)}")
    for line in raise_lines(cells):
        print(f"land: {line}")
    print(f"land: {said}")
    print("\n".join(overlap_report(where, record, base_then, onto)))
    code, out = tool(where, "checks.py")
    if code:
        raise Refused(f"checks.py fails:\n{out[-3000:]}")
    record["checked"] = git(where, "rev-parse", "HEAD")
    record.pop("dropped", None)
    write_record(where, record)
    print("land: checks pass")


def clean_build(run, where):
    """Build HEAD clean: remove build/, configure f1 f2 and tools/build.py f1 f2 through the slot gate, with the shared
    object cache (BUILD_CACHE, default <workspace>/objcache) and a random share of its hits recompiled and compared
    (BUILD_CACHE_AUDIT, default 2%). Returns (exit code, programs built OK, [differences from the base], log)."""
    head = git(where, "rev-parse", "HEAD")
    for need in (run.slot, run.base, Path(where, "orig"), Path(where, ".venv"), Path(where, "tools", "compilers")):
        if not need.exists():
            raise Refused(f"{need} is missing (link orig, .venv and tools/compilers from the main checkout)")
    folder = Path(where).resolve() / "build"
    if folder.exists():
        print(f"land: removing {folder}")
        shutil.rmtree(folder)
    for elf in GAMES.values():
        for path in Path(where, "config", elf).glob("*symbol_addrs.txt"):
            path.touch()
    run.scratch.mkdir(parents=True, exist_ok=True)
    log = run.scratch / "build.log"
    env = {**os.environ, "CROSS": str(run.cross), "BUILD_JOBS": "4",
           "BUILD_CACHE": os.environ.get("BUILD_CACHE", str(run.cache)),
           "BUILD_CACHE_AUDIT": os.environ.get("BUILD_CACHE_AUDIT", AUDIT_SHARE)}
    steps = ".venv/bin/python -I configure.py f1 f2 && .venv/bin/python -I tools/build.py f1 f2 --keep-going"
    print(f"land: building {head[:9]} (log: {log})", flush=True)
    started = time.monotonic()
    with log.open("w") as out:
        code = subprocess.run([sys.executable, "-I", str(run.slot), "--", "sh", "-c", steps], cwd=where, env=env,
                              stdout=out, stderr=subprocess.STDOUT).returncode
    if git(where, "rev-parse", "HEAD") != head:
        raise Refused("HEAD moved during the build: build again")
    count, differ = compare(log.read_text(errors="replace"), run.base.read_text())
    print(f"land: built in {time.monotonic() - started:.0f} s", flush=True)
    return code, count, differ, log


def build(run):
    where = run.where
    require_clean(where)
    head, base = git(where, "rev-parse", "HEAD"), git(where, "merge-base", "HEAD", TARGET)
    code, count, differ, log = clean_build(run, where)
    equal = count == PROGRAMS and not differ
    record = read_record(where)
    record["built"] = {"commit": head, "base": base, "equal": equal, "log": str(log),
                       "time": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M")}
    write_record(where, record)
    if not equal:
        raise Refused(f"build exit {code}: {count} programs built OK; " + "; ".join(differ or ["see the log"]))
    print(f"land: build exit {code}, {count} programs equal to base (commit {head[:9]})")
    lists = refresh_lists(where, head)
    print(f"land: functions.tsv and the lists written again from this build: {lists[:9]}" if lists
          else "land: functions.tsv and the lists were already current")


def fast_forward(main, commit):
    """Move hab3x in the main checkout to `commit`, only as a fast-forward and only while it has hab3x checked out
    (never check out another branch there)."""
    if git(main, "symbolic-ref", "--short", "-q", "HEAD", check=False).stdout.strip() != TARGET:
        raise Refused(f"the main checkout {main} is not on {TARGET}: nothing landed; tell the lead")
    r = git(main, "merge", "--ff-only", "-q", commit, check=False)
    if r.returncode:
        raise Refused(f"{TARGET} would not fast-forward (nothing landed): {(r.stderr or r.stdout).strip()}")


def left(text):
    m = LEFT.search(text)
    if not m:
        raise Refused("docs/UNFINISHED.md has no count line")
    return [int(n.replace(",", "")) for n in m.groups()]


def allowance(text):
    return sum(int(n) for line in text.splitlines() if not line.startswith(("#", "folder\t"))
               for n in line.split("\t")[1:])


def land(run, what, names, cells, wait_minutes):
    where = run.where
    branch = branch_of(where)
    require_clean(where)
    record = read_record(where)
    built = record.get("built")
    if not built or not built.get("equal"):
        raise Refused("no clean build with 19 equal is recorded for this branch: run --build")
    now = datetime.datetime.now(datetime.timezone.utc)
    line = f"{run.agent} {now:%Y-%m-%dT%H:%M:%SZ} {branch} pid {os.getpid()}"
    with Lock(run.lock, line, wait_minutes):
        onto = git(where, "rev-parse", TARGET)
        rebase(where, onto)
        cells = recorded_raises(record, cells)
        added, dropped, said = squash(where, onto, [*record.get("names", []), *names], f"WIP: {branch} on {TARGET}",
                                      cells)
        if reasons := rebuild_reasons(where, built["commit"], built["base"], onto):
            raise Refused("rebuild needed (run --build, then --land again):\n" + "\n".join("  " + r for r in reasons))
        lists = lists_changed_on_both(where, built["commit"], built["base"], onto)
        if lists and (failed := recompile(where, sorted(f for f in changed_files(where, onto)
                                                          if f.endswith(".c") and Path(where, f).exists()))):
            raise Refused("rebuild needed (run --build, then --land again); after the rebase these do not compile:\n"
                          + "\n".join("  " + f for f in failed))
        code, out = tool(where, "checks.py")
        if code:
            raise Refused(f"checks.py fails:\n{out[-3000:]}")
        body = git(where, "log", "-1", "--format=%b")
        git(where, "commit", "-q", "--amend", "-m", f"{what} {CLAIM}" + (f"\n\n{body}" if body else ""))
        new = git(where, "rev-parse", "HEAD")
        fast_forward(run.main, new)
        f1, f2 = (a - b for a, b in zip(left(git(where, "show", f"{onto}:docs/UNFINISHED.md")),
                                         left(Path(where, "docs/UNFINISHED.md").read_text())))
        rebuilt = built["base"] != onto
        how = (f"clean build of {built['commit'][:9]}: 19 match base"
               + (f"; {SYMBOLS_ONLY}" if lists else
                  f"; the rebase onto {onto[:9]} touched none of its sources, included headers or build tools"
                  if rebuilt else "") + "; checks pass")
        ratcheted = f"ratchet allowance {allowance(Path(where, 'config/ratchet.tsv').read_text()):,}"
        if added:
            ratcheted += f" (--add {' '.join(added)})"
        if cells:
            ratcheted += "; " + "; ".join(line[0].lower() + line[1:] for line in raise_lines(cells))
        entry = (f"{now:%Y-%m-%d %H:%M} UTC | {run.agent} | {onto[:9]} -> {new[:9]} | {what} | functions matched "
                 f"File 1 {f1:+d}, File 2 {f2:+d}; {ratcheted} | {how}")
        with run.log.open("a") as f:
            f.write(entry + "\n")
    record_landing_build(run, where, built["commit"], new)
    record.pop("built")
    record.pop("names", None)
    record.pop("raises", None)
    record.pop("checked", None)
    write_record(where, record)
    print(f"land: landed {onto[:9]} -> {new[:9]}")


# --- the landing queue and the train -------------------------------------------------------------------------------

def read_queue(path):
    path = Path(path)
    return [json.loads(line) for line in path.read_text().splitlines() if line.strip()] if path.exists() else []


def write_queue(path, entries):
    tmp = Path(f"{path}.{os.getpid()}.tmp")
    tmp.write_text("".join(json.dumps(e) + "\n" for e in entries))
    os.replace(tmp, path)


def lock_line(run, branch):
    return f"{run.agent} {datetime.datetime.now(datetime.timezone.utc):%Y-%m-%dT%H:%M:%SZ} {branch} pid {os.getpid()}"


def queue(run, what):
    """Hand the branch, exactly as --check left it, to the landing queue (no build: the train builds)."""
    where = run.where
    branch = branch_of(where)
    require_clean(where)
    record, head = read_record(where), git(where, "rev-parse", "HEAD")
    if record.get("checked") != head:
        raise Refused("run --check first: the queue takes the branch as --check left it, with no commit since")
    entry = {"branch": branch, "commit": head, "agent": run.agent, "worktree": str(Path(where).resolve()),
             "what": what, "names": record.get("names", []), "raises": record.get("raises", []),
             "time": f"{datetime.datetime.now(datetime.timezone.utc):%Y-%m-%d %H:%M} UTC"}
    with Lock(run.queue_lock, lock_line(run, branch), wait_minutes=5):
        entries = [e for e in read_queue(run.queue) if e["branch"] != branch] + [entry]
        write_queue(run.queue, entries)
    print(f"land: queued {branch} at {head[:9]}, number {len(entries)} in {run.queue}")


def apply_entry(where, tip, entry):
    """Make the worktree's branch the queued commit put on `tip` as one commit: rebase (generated files and symbol
    lists as --check does), the lists written again, its raises and ratchet --add. Returns the commit, or Refused with
    the worktree back on `tip`."""
    if git(where, "cat-file", "-e", f"{entry['commit']}^{{commit}}", check=False).returncode:
        raise Refused(f"its commit {entry['commit'][:9]} is gone")
    git(where, "reset", "-q", "--hard", entry["commit"])
    try:
        rebase(where, tip)
        squash(where, tip, entry["names"], f"WIP: {entry['branch']} in a train", [Raise(*r) for r in entry["raises"]])
    except Refused:
        git(where, "reset", "-q", "--hard", tip)
        raise
    return git(where, "rev-parse", "HEAD")


def apply_all(where, start, entries, dropped):
    """[(entry, commit)] of the entries put on `start` one after another; those that do not go on are added to
    `dropped` ({branch: reason}) and left out."""
    applied, tip = [], start
    for entry in entries:
        try:
            tip = apply_entry(where, tip, entry)
            applied.append((entry, tip))
            print(f"land: train: {entry['branch']} on, {tip[:9]}", flush=True)
        except Refused as e:
            dropped[entry["branch"]] = f"does not go onto {TARGET} with the branches before it: {e}"
            print(f"land: train: {entry['branch']} dropped: {e}", flush=True)
    return applied


def verify(run, where, commit):
    """Check out `commit`, build it clean, write the lists again from that build (a commit when they change) and run
    checks.py. Returns (None, the commit that passed) or (why it fails, None)."""
    git(where, "reset", "-q", "--hard", commit)
    for _ in range(2):
        code, count, differ, _ = clean_build(run, where)
        if count != PROGRAMS or differ:
            return f"the clean build differs from the base (exit {code}): " + "; ".join(differ or ["see the log"]), None
        run.built = git(where, "rev-parse", "HEAD")      # the commit build/ was made from (the lists commit comes after)
        try:
            refresh_lists(where, run.built)
            break
        except Refused as e:
            if "run --build again" not in str(e):
                return str(e), None
            print("land: train: the lists changed a build input; building again", flush=True)
    else:
        return "writing the lists again keeps changing what the build reads", None
    code, said = tool(where, "checks.py")
    return (f"checks.py fails:\n{said[-2000:]}", None) if code else (None, git(where, "rev-parse", "HEAD"))


def first_failing(run, where, applied):
    """The index of the first entry whose prefix of the train fails verify (the whole train failed), and why."""
    low, high, why = 0, len(applied), None                   # prefix `low` passes (hab3x itself), prefix `high` fails
    while high - low > 1:
        mid = (low + high) // 2
        failed, _ = verify(run, where, applied[mid - 1][1])
        if failed:
            high, why = mid, failed
        else:
            low = mid
    return high - 1, why


def drop_back(run, entry, reason):
    """Tell a dropped branch's owner why: a line in api-run/land-queue-dropped.md and in their worktree's record."""
    now = datetime.datetime.now(datetime.timezone.utc)
    with run.dropped.open("a") as f:
        f.write(f"{now:%Y-%m-%d %H:%M} UTC | {entry['agent']} | {entry['branch']} {entry['commit'][:9]} | "
                f"{reason.splitlines()[0][:400]}\n")
    if Path(entry["worktree"]).is_dir():
        try:
            record = read_record(entry["worktree"])
            record["dropped"] = {"time": f"{now:%Y-%m-%d %H:%M} UTC", "commit": entry["commit"], "reason": reason}
            record.pop("checked", None)
            write_record(entry["worktree"], record)
        except Refused:
            pass


def train(run, wait_minutes):
    """Land every queued branch: each put on hab3x in queue order as one commit, then ONE clean build and checks of the
    combined result. A branch that does not go on, or whose part of the train fails the build or the checks (found by
    halving), is dropped back to its owner and the rest go on. On success hab3x is fast-forwarded with one commit per
    branch and the merge log gets a line per branch and one for the train."""
    where = run.where
    branch = branch_of(where)
    require_clean(where)
    entries = read_queue(run.queue)
    if not entries:
        print("land: the queue is empty")
        return
    with Lock(run.lock, lock_line(run, branch), wait_minutes):
        start = git(where, "rev-parse", TARGET)
        if not is_ancestor(where, "HEAD", start):
            raise Refused(f"--train resets this worktree's branch: run it on one with no commits of its own "
                          f"(git worktree add -b hab3x-train ../wt-train {TARGET})")
        dropped, pending, final, applied = {}, list(entries), None, []
        while pending:
            applied = apply_all(where, start, pending, dropped)
            if not applied:
                break
            failed, final = verify(run, where, applied[-1][1])
            if not failed:
                break
            if len(applied) == 1:
                bad, why = 0, failed
            else:
                bad, why = first_failing(run, where, applied)
                if why is None:                              # every shorter train passes: the last branch breaks it
                    why = failed
            dropped[applied[bad][0]["branch"]] = why
            print(f"land: train: {applied[bad][0]['branch']} dropped: {why.splitlines()[0]}", flush=True)
            pending = [e for e, _ in applied if e["branch"] not in dropped]
            applied, final = [], None
        landed = landed_commits(where, start, applied, final) if final else []
        if landed:
            fast_forward(run.main, landed[-1])
            log_train(run, start, applied, landed)
            record_landing_build(run, where, run.built, landed[-1])
            git(where, "reset", "-q", "--hard", landed[-1])
        done = {(e["branch"], e["commit"]) for e, _ in applied} | {(e["branch"], e["commit"]) for e in entries
                                                                   if e["branch"] in dropped}
        with Lock(run.queue_lock, lock_line(run, branch), wait_minutes=5):
            write_queue(run.queue, [e for e in read_queue(run.queue) if (e["branch"], e["commit"]) not in done])
        for e in entries:
            if e["branch"] in dropped:
                drop_back(run, e, dropped[e["branch"]])
    for name, why in dropped.items():
        print(f"land: train: NOT landed {name}: {why.splitlines()[0]}")
    print(f"land: train landed {len(applied)} of {len(entries)}: {start[:9]} -> {landed[-1][:9]}" if landed
          else "land: train landed nothing")


def landed_commits(where, start, applied, final):
    """The train's commits again with their messages (one per branch, then the lists' commit, if any), on the same trees
    that passed: only the messages change, so the build and the checks stand."""
    n = len(applied)
    lists = git(where, "rev-list", "--reverse", f"{applied[-1][1]}..{final}").split()
    parent, out = start, []
    for entry, commit in applied:
        body = git(where, "log", "-1", "--format=%b", commit)
        message = f"{entry['what']} {TRAIN_CLAIM.format(n=n)}" + (f"\n\n{body}" if body else "")
        parent = git(where, "commit-tree", f"{commit}^{{tree}}", "-p", parent, "-m", message)
        out.append(parent)
    for commit in lists:
        parent = git(where, "commit-tree", f"{commit}^{{tree}}", "-p", parent, "-m",
                     git(where, "log", "-1", "--format=%B", commit))
        out.append(parent)
    if git(where, "rev-parse", f"{parent}^{{tree}}") != git(where, "rev-parse", f"{final}^{{tree}}"):
        raise Refused("the train's commits do not end on the tree that passed (nothing landed)")
    return out


def log_train(run, start, applied, landed):
    """One merge-log line per branch, then the train's line with the functions matched over the whole train."""
    where, now = run.where, datetime.datetime.now(datetime.timezone.utc)
    final = landed[-1]
    names = ", ".join(e["branch"] for e, _ in applied)
    how = f"one clean build of the train ({final[:9]}): 19 match base; checks pass"
    lines, parent = [], start
    for (entry, _), commit in zip(applied, landed):
        allowed = allowance(git(where, "show", f"{commit}:config/ratchet.tsv"))
        added = f" (--add {' '.join(entry['names'])})" if entry["names"] else ""
        raised = "".join(f"; ratchet raised: {f} {p} +{n} ({r})" for f, p, n, r in entry["raises"])
        lines.append(f"{now:%Y-%m-%d %H:%M} UTC | {entry['agent']} | {parent[:9]} -> {commit[:9]} | {entry['what']} | "
                     f"in a train of {len(applied)}, functions counted on the train's line; ratchet allowance "
                     f"{allowed:,}{added}{raised} | {how}")
        parent = commit
    f1, f2 = (a - b for a, b in zip(left(git(where, "show", f"{start}:docs/UNFINISHED.md")),
                                     left(git(where, "show", f"{final}:docs/UNFINISHED.md"))))
    lines.append(f"{now:%Y-%m-%d %H:%M} UTC | train ({run.agent}) | {start[:9]} -> {final[:9]} | "
                 f"{len(applied)} branches: {names} | functions matched File 1 {f1:+d}, File 2 {f2:+d}; ratchet allowance "
                 f"{allowance(git(where, 'show', f'{final}:config/ratchet.tsv')):,} | {how}")
    with run.log.open("a") as f:
        f.write("".join(line + "\n" for line in lines))


# --- the last landing's build, for publishing ----------------------------------------------------------------------

def record_landing_build(run, where, built, landed):
    """Say where the build of the last landing is: api-run/last-landing-build.json (for --place-build)."""
    tmp = Path(f"{run.last_build}.{os.getpid()}.tmp")
    tmp.write_text(json.dumps({"landed": landed, "built": built, "worktree": str(Path(where).resolve()),
                               "time": f"{datetime.datetime.now(datetime.timezone.utc):%Y-%m-%d %H:%M} UTC"}, indent=1)
                   + "\n")
    os.replace(tmp, run.last_build)


def placeable(main, record):
    """Why the last landing's build cannot stand for hab3x in the main checkout, or None: hab3x is still the commit it
    landed or has no build input changed since, every program's build folder says it was built from the recorded commit
    with no uncommitted change, and none of the files the build reads differs between that commit and hab3x."""
    head = git(main, "rev-parse", TARGET)
    built, tree = record["built"], Path(record["worktree"])
    build = tree / "build"
    maps = sorted(build.glob("SLPM_*/*/link.map"))
    if len(maps) != PROGRAMS:
        return f"{build} has {len(maps)} link maps, not {PROGRAMS} (removed, or another build since)"
    for link in maps:
        said = dict(line.split(" ", 1) for line in (link.parent / "built-from.txt").read_text().splitlines()
                    if " " in line) if (link.parent / "built-from.txt").exists() else {}
        if said.get("commit") != built or said.get("changes") != "none":
            return f"{link.parent} was not built from {built[:9]} with nothing uncommitted (another build since?)"
    if git(main, "cat-file", "-e", f"{built}^{{commit}}", check=False).returncode:
        return f"the built commit {built[:9]} is gone"
    tools = build_tools(main)
    if differ := sorted(f for f in changed_files(main, built, head) if is_build_input(f, tools)):
        return (f"{TARGET} ({head[:9]}) differs from the build ({built[:9]}) in what the build reads: "
                f"{', '.join(differ[:5])}")
    if not (tree / "asm").is_dir():
        return f"{tree / 'asm'} is missing"
    return None


def place_build(run):
    """Copy the last landing's build/ and asm/ into the main checkout, when they stand for hab3x (placeable), so
    tools/publish/publish.py needs no build of its own. Each program's built-from.txt then names hab3x's commit."""
    if not run.last_build.exists():
        raise Refused(f"no landing build is recorded ({run.last_build})")
    record = json.loads(run.last_build.read_text())
    with Lock(run.lock, lock_line(run, "place-build"), wait_minutes=30):
        if git(run.main, "symbolic-ref", "--short", "-q", "HEAD", check=False).stdout.strip() != TARGET:
            raise Refused(f"the main checkout {run.main} is not on {TARGET}")
        require_clean(run.main)
        if why := placeable(run.main, record):
            raise Refused(f"the last landing's build does not stand for {TARGET}: {why}. Build the main checkout "
                          f"instead (STATUS.md PUSH a)")
        head = git(run.main, "rev-parse", TARGET)
        for name in ("build", "asm"):
            source, there, fresh = Path(record["worktree"]) / name, run.main / name, run.main / f".{name}.placing"
            shutil.rmtree(fresh, ignore_errors=True)
            shutil.copytree(source, fresh, symlinks=True, copy_function=shutil.copy)     # copied now: new times
            if there.exists():
                shutil.rmtree(there)
            fresh.rename(there)
        for stamp in (run.main / "build").glob("SLPM_*/*/built-from.txt"):
            stamp.write_text(f"commit {head}\nchanges none\nplaced-from {record['worktree']} build of "
                             f"{record['built']} (no build input differs)\n")
    print(f"land: the build of {record['built'][:9]} ({record['worktree']}) is now the main checkout's, for "
          f"{TARGET} {head[:9]}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    step = ap.add_mutually_exclusive_group(required=True)
    step.add_argument("--check", action="store_true")
    step.add_argument("--build", action="store_true")
    step.add_argument("--land", metavar="WHAT")
    step.add_argument("--queue", metavar="WHAT")
    step.add_argument("--train", action="store_true")
    step.add_argument("--place-build", action="store_true")
    ap.add_argument("--add", nargs="+", default=[], metavar="NAME",
                    help="newly finished functions for ratchet --add (found from the unfinished pages if not given)")
    ap.add_argument("--raise", nargs=3, action="append", default=[], dest="cells", metavar=("FOLDER", "PROBLEM", "N"),
                    help="raise one cell of config/ratchet.tsv by N, on the lead's ruling only (repeatable)")
    ap.add_argument("--reason", action="append", default=[],
                    help='why, for each --raise in order: "lead ruling: ..." (goes into the commit and merge log)')
    ap.add_argument("--agent", help="your agent name for the lock and the merge log (default: the branch less hab3x-)")
    ap.add_argument("--scratch", help="your scratch folder (default: api-run/rewrite/scratch/<agent>)")
    ap.add_argument("--wait", type=float, default=120, metavar="MINUTES", help="how long to wait for the lock")
    a = ap.parse_args()
    try:
        agent = a.agent or ("lead" if a.place_build else branch_of(ROOT).removeprefix(f"{TARGET}-"))
        run = Run(ROOT, agent, a.scratch)
        cells = raises(a.cells, a.reason)
        if cells and not (a.check or a.land):
            raise Refused("--raise goes with --check or --land (--queue takes the raises --check recorded)")
        what = a.land or a.queue
        if what and (CLAIM in what or "(train of " in what):
            raise Refused("leave the claim out of the message: land.py adds it")
        if a.check:
            check(run, a.add, cells)
        elif a.build:
            build(run)
        elif a.queue:
            queue(run, a.queue)
        elif a.train:
            train(run, a.wait)
        elif a.place_build:
            place_build(run)
        else:
            land(run, a.land, a.add, cells, a.wait)
    except Refused as e:
        sys.exit(f"land: NOT done: {e}")


if __name__ == "__main__":
    main()
