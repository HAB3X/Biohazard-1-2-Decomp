#!/usr/bin/env python3
"""Check that every draft still compiles, for each game its file is built for.

    python3 -I tools/drafts.py                       # every C file with a draft
    python3 -I tools/drafts.py src/.../title.c       # only these files
    python3 -I tools/drafts.py -v                    # and say how many were checked

A draft is code under `#ifdef NON_MATCHING` (or NON_EQUIVALENT): the build leaves it out, so nothing else notices when
a rename or a moved declaration breaks it, and tools/try.py can no longer compare it. Each draft is compiled on its own
(the file with that one draft switched on), with the file's compiler and flags, as tools/try.py does. A result is kept
in the object cache under the source, its headers and the compiler, so a second run only compiles what changed.

Without the Metrowerks compilers (python3 configure.py --compilers) there is nothing to compile with: it says so and
lets the change through, as on GitHub.
"""
import argparse
import hashlib
import importlib
import os
import re
import shutil
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build as _build  # noqa: E402
import csource  # noqa: E402
import eegcc  # noqa: E402
import folders  # noqa: E402

trying = importlib.import_module("try")                     # tools/try.py: its compiler call, so both judge alike
ROOT = csource.ROOT
DRAFTS_ON = "-DNON_MATCHING -DNON_EQUIVALENT"
DEFINITION = re.compile(r"(?m)^[A-Za-z_][\w \t\*]*?\b(\w+)[ \t]*\([^;{]*\)[ \t]*\{")
KEEP = 4                                                     # compiler lines shown for each broken draft
KNOWN = ROOT / "config" / "drafts_broken.txt"                # drafts already broken when the check came; it only shrinks
SELF = hashlib.sha1(Path(__file__).read_bytes()).hexdigest()[:12]   # an edit to this tool makes its old answers stale
ONE_AT_A_TIME = threading.Lock()                             # ee-gcc runs in one VM: two at once lose their output


def games_of(path):
    """The games a file is built for: f1, f2 or both."""
    built = folders.built_for(path)
    return list(csource.GAMES) if built == folders.BOTH else [built]


def draft_name(text, start, end):
    """The function a draft defines; for a draft of declarations only, the first name it declares."""
    code = csource.without_comments(text[start:end])
    for pattern in (DEFINITION, re.compile(r"\}\s*(\w+)\s*;"), re.compile(r"\b(?!if\b|while\b|sizeof\b)([A-Za-z_]\w*)\s*\("),
                    re.compile(r'#\s*include\s+"([^"]+)"')):
        if m := pattern.search(code):
            return m[1]
    return f"line_{text.count(chr(10), 0, start) + 1}"


def missing_compiler(cc):
    if eegcc.is_eegcc(cc):
        return sys.platform == "darwin" and not shutil.which("limactl")
    return not (ROOT / "tools/compilers" / cc / "mwccps2.exe").exists()


def check(job):
    """[(draft, game, what the compiler said)] for one file and game; the answer is cached by source and headers."""
    rel, game, cc, flags = job
    src = ROOT / rel
    text = src.read_text(errors="surrogateescape")
    flags = f"{flags} -DVERSION_{game.upper()}"
    # what the compiler says holds no folder, so the answer is shared between worktrees (and the hooks' copy)
    key = _build.object_key(Path(rel), f"drafts {SELF} {cc} {flags}", src, cc, by_worktree=False)
    cached = _build.OBJ_CACHE / "drafts" / key[:2] / f"{key}.txt" if key else None
    if cached and cached.exists():
        body = cached.read_text()
        return [tuple(line.split("\t", 2)) for line in body.split("\0") if line]
    broken = []
    for start, end in csource.CFile(rel, text).drafts:
        tmp_dir = ROOT / "build" / "drafts" / f"{os.getpid()}-{hashlib.sha1(f'{rel}{game}{start}'.encode()).hexdigest()[:12]}"
        tmp_dir.mkdir(parents=True, exist_ok=True)              # its own folder: ee-gcc keeps a job list beside the object
        alone = tmp_dir / "draft.c"
        obj = alone.with_suffix(".o")
        alone.write_text(csource.one_draft(text, start), errors="surrogateescape")
        try:
            if eegcc.is_eegcc(cc):
                with ONE_AT_A_TIME:
                    said = trying.compile_errors(alone, cc, f"{flags} -I{src.parent}", obj)
            else:
                said = trying.compile_errors(alone, cc, f"{flags} -I{src.parent}", obj)
        finally:
            alone.unlink(missing_ok=True)
            obj.unlink(missing_ok=True)
            shutil.rmtree(tmp_dir, ignore_errors=True)
        if said:
            errors = [l.lstrip("# ").rstrip() for l in said.splitlines()
                      if l.startswith("#") and "File:" not in l and not re.match(r"#\s+Error:\s+\^+\s*$", l)
                      and not re.match(r"#\s*-+\s*$", l) and "Compiler:" not in l] or said.splitlines()
            broken.append((draft_name(text, start, end), game, "\n".join(errors[:KEEP]) or said[:300]))
    if cached:
        cached.parent.mkdir(parents=True, exist_ok=True)
        cached.write_text("\0".join("\t".join(b) for b in broken))
    return broken


def read_known():
    """{(file, draft, game)} that config/drafts_broken.txt still lets through, each with why."""
    if not KNOWN.exists():
        return set()
    return {tuple(line.split("#")[0].split()) for line in KNOWN.read_text().splitlines()
            if line.split("#")[0].strip()}


def write_known(broken):
    lines = [l for l in KNOWN.read_text().splitlines() if l.startswith("#")] if KNOWN.exists() else []
    lines += [f"{rel} {name} {game}  # {said.splitlines()[0][:100] if said else ''}"
              for rel, name, game, said in sorted(broken)]
    KNOWN.write_text("\n".join(lines) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", type=Path, help="only these C files (default: every one with a draft)")
    ap.add_argument("--games", help="f1, f2 or f1,f2 (default: what the file's name and folder say)")
    ap.add_argument("--known", action="store_true", help="write the broken ones found into " + str(KNOWN.name) +
                    " (only shrinks it: one that compiles again leaves the list)")
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()
    if a.files:
        files = {str(f.resolve().relative_to(ROOT)): f.read_text(errors="surrogateescape") for f in a.files}
    else:
        files = {p: t for p, t in csource.project_files().items() if p.endswith(".c") and "NON_" in t}
    jobs = []
    for rel, text in files.items():
        if not csource.CFile(rel, text).drafts:
            continue
        for game in (a.games.split(",") if a.games else games_of(rel)):
            cc, flags = _build.compiler_for(ROOT / rel, game)
            jobs.append((rel, game, cc, flags))
    if missing := sorted({cc for _, _, cc, _ in jobs if missing_compiler(cc)}):
        print(f"drafts: not checked, no compiler here ({', '.join(missing)}): python3 configure.py --compilers")
        return
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) // 2)) as pool:
        results = list(pool.map(check, jobs))
    broken = [(job[0], *b) for job, found in zip(jobs, results) for b in found]
    known = read_known()
    if not a.files:                                          # a draft whose file was moved or renamed keeps its place
        gone = known - {b[:3] for b in broken}
        moved = {(n, g) for _, n, g in gone}
        known |= {b[:3] for b in broken if b[:3] not in known and (b[1], b[2]) in moved}
        known -= {k for k in gone if any(b[1:3] == k[1:] and b[:3] in known for b in broken)}
    if a.known:
        if a.files:
            sys.exit("drafts: --known needs the whole tree, not a few files")
        write_known([b for b in broken if b[:3] in known] if known else broken)
        print(f"drafts: {KNOWN.relative_to(ROOT)} lists {len(read_known())} broken drafts")
        return
    new = [b for b in broken if b[:3] not in known]
    for rel, name, game, said in new:
        print(f"{rel}: draft {name} ({game}) does not compile:")
        print("\n".join("    " + line for line in said.splitlines()))
    mended = known - {b[:3] for b in broken} if not a.files else set()
    for rel, name, game in sorted(mended):
        print(f"{rel}: draft {name} ({game}) compiles again: run tools/drafts.py --known to take it off the list")
    if a.verbose or new or mended:
        print(f"drafts: {len(new)} newly broken, {len(broken) - len(new)} still on {KNOWN.name}, in "
              f"{len({j[0] for j in jobs})} files with drafts ({len(jobs)} file and game pairs)")
    if new:
        sys.exit("drafts: fix them: rename what the draft uses to what the tree calls it now (docs/CHECKS.md, Drafts)")
    if mended:
        sys.exit("drafts: the list of broken drafts is out of date")
    print(f"drafts: every draft compiles, but for the {len(broken)} on {KNOWN.name}" if broken else
          "drafts: every draft compiles")


if __name__ == "__main__":
    main()
