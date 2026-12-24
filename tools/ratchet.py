#!/usr/bin/env python3
"""Refuse a change that makes the code harder to read.

    python3 -I tools/ratchet.py                      # one line when all is well, else the lines that made it worse
    python3 -I tools/ratchet.py --update             # after a clean-up or a move: keep the better numbers
    python3 -I tools/ratchet.py --add Moth_FlyAndPerch  # after finishing a new function: allow its unnamed fields and data
                                                        # (new means new for a game: File 2's copy of a File 1 function is new)
                                                        # and for a first NON_MATCHING draft of a function

config/ratchet.tsv holds how much of each problem (tools/problems.py) each folder may have. It is a ratchet: --update only
lowers the numbers. Code that moves takes its share along, so moving files does not count as damage; to see what moved, the
tool compares with the commit that last changed the numbers. Library code is left out. It needs no disc.
docs/CHECKS.md says what to do when it refuses something.
"""
import argparse
import collections
import io
import re
import subprocess
import sys
import tarfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402
import functions  # noqa: E402
import game_lines  # noqa: E402
import problems  # noqa: E402
import todo  # noqa: E402
from problems import PROBLEMS  # noqa: E402

ROOT = csource.ROOT
NUMBERS = ROOT / "config" / "ratchet.tsv"
SHOWN = 40                                                   # lines listed for one problem
# a newly finished function may bring these: nobody knows the names yet
WITH_NEW_CODE = ("fields", "addresses")


def counted(found):
    return collections.Counter((f.folder, f.problem) for f in found)


def read_numbers():
    head, *rows = [line.split("\t") for line in NUMBERS.read_text().splitlines() if not line.startswith("#")]
    if head != ["folder", *PROBLEMS]:
        sys.exit(f"{NUMBERS.relative_to(ROOT)}: its columns are not the problems in tools/problems.py")
    return collections.Counter({(row[0], p): int(n) for row in rows for p, n in zip(PROBLEMS, row[1:], strict=True) if int(n)})


def write_numbers(allowed):
    folders = sorted({folder for (folder, _), n in allowed.items() if n})
    NUMBERS.write_text("# How much of each problem a folder may have. tools/ratchet.py writes this; do not raise a number "
                       "by hand.\n" +
                       "\t".join(["folder", *PROBLEMS]) + "\n" +
                       "".join("\t".join([f, *(str(allowed[f, p]) for p in PROBLEMS)]) + "\n" for f in folders))


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, check=True).stdout


def before():
    """(commit, {path: text}) of the project when the numbers last changed."""
    commit = git("log", "-1", "--format=%H", "--", str(NUMBERS.relative_to(ROOT))).decode().strip()
    if not commit:
        commit = git("rev-parse", "HEAD").decode().strip()   # the numbers are new and not committed yet
    elif git("rev-parse", "--is-shallow-repository").strip() == b"true":
        sys.exit("ratchet: this copy has no history, so it cannot tell what moved: git fetch --unshallow "
                 "(on GitHub: fetch-depth: 0)")
    had = [f for f in git("ls-tree", "--name-only", commit).decode().split() if f in csource.FOLDERS]
    with tarfile.open(fileobj=io.BytesIO(git("archive", commit, *had))) as tar:
        return commit, {m.name: tar.extractfile(m).read().decode(errors="replace")
                        for m in tar if m.isfile() and m.name.endswith((".c", ".h"))}


ADDRESS_NAMES = ("func_{:08X}", "f2_func_{:08X}")          # what code calls a function no list names
WORD = re.compile(r"\w+")
ENTRY = re.compile(r"^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", re.M)


def renames(commit):
    """What the functions renamed since commit are called now, from the symbol lists. Two answers:
    {old name: new name} where a list had a name at that address and has another now; and
    {the address name, func_005C0080 or f2_func_005C0080: {the other game, f1 or f2: new name}} where no list had one,
    so the code knew the function only by its address."""
    lists = [p for p in git("ls-tree", "-r", "--name-only", commit, "config").decode().split()
             if p.endswith("symbol_addrs.txt")]
    listed, unlisted = {}, collections.defaultdict(dict)
    for path in lists:
        if not (ROOT / path).exists():
            continue
        was = {int(a, 16): n for n, a in ENTRY.findall(git("show", f"{commit}:{path}").decode(errors="replace"))}
        others = [game for elf, game in folders.ONLY.items() if elf != path.split("/")[1]]
        for name, address in ENTRY.findall((ROOT / path).read_text(errors="replace")):
            old = was.get(int(address, 16))
            if old and old != name:
                listed[old] = name
            elif not old:
                for form in ADDRESS_NAMES:
                    claims = unlisted[form.format(int(address, 16))]
                    other = others[0]
                    claims[other] = name if claims.get(other, name) == name else None   # two names: take neither
    return listed, unlisted


def under_new_names(old, now, listed, unlisted):
    """The old findings under the names their code has now, so that renamed code is known again when it moves. An address
    name is only read as a function's new name if that finding is gone: another function at that address may remain."""
    still = {(f.problem, identity(f), f.folder) for f in now}
    out = []
    for f in old:
        names = dict(listed)
        if (f.problem, identity(f), f.folder) not in still:
            for word in set(WORD.findall(f"{f.key} {f.text}")) & unlisted.keys():
                for other, name in unlisted[word].items():
                    if name and folders.owner(f.path) != other:
                        names[word] = name
        out.append(f._replace(key=names.get(f.key, f.key), text=WORD.sub(lambda m: names.get(m[0], m[0]), f.text)))
    return out


def identity(f):
    """What a problem is known by when code moves: its function, or for a problem of a whole file or of lines outside
    any function, the line's text, since splitting or joining files changes their names but not their lines."""
    return f.text if f.key == f.path.rsplit("/", 1)[-1] else f.key


def follow_moves(allowed, now, old):
    """Give a folder the numbers of the code that moved into it, and take them from the folder it left."""
    keyed_now = collections.Counter((f.problem, identity(f), f.folder) for f in now)
    keyed_old = collections.Counter((f.problem, identity(f), f.folder) for f in old)
    left, came = collections.defaultdict(list), []
    for problem, key, folder in keyed_now.keys() | keyed_old.keys():
        more = keyed_now[problem, key, folder] - keyed_old[problem, key, folder]
        if more > 0:
            came.append((problem, key, folder, more))
        elif more < 0:
            left[problem, key].append([folder, -more])
    moved = allowed.copy()
    for problem, key, folder, more in sorted(came):
        for source in left[problem, key]:
            n = min(more, source[1], moved[source[0], problem])
            moved[source[0], problem] -= n
            moved[folder, problem] += n
            source[1] -= n
            more -= n
    return moved


def new_lines(now, old, folder, problem):
    """The places in a folder that were not there before, as near as the text can tell."""
    had = collections.Counter((identity(f), f.text) for f in old if f.problem == problem)
    had.subtract((identity(f), f.text) for f in now if f.problem == problem and f.folder != folder)
    out = []
    for f in now:
        if (f.folder, f.problem) == (folder, problem):
            if had[identity(f), f.text] > 0:
                had[identity(f), f.text] -= 1
            else:
                out.append(f)
    return out


def worse(now, allowed):
    """(allowed numbers with moves followed, [what to say about each folder that got worse])"""
    count = counted(now)
    if all(n <= allowed[k] for k, n in count.items()):
        return allowed, []
    commit, files = before()
    old = under_new_names(problems.find(files), now, *renames(commit))
    allowed = follow_moves(allowed, now, old)
    said = []
    for (folder, problem), n in sorted(count.items()):
        if n <= allowed[folder, problem]:
            continue
        _, what, instead = PROBLEMS[problem]
        said.append(f"{folder}: {what}: {n}, and {allowed[folder, problem]} allowed. Instead: {instead}.")
        found = new_lines(now, old, folder, problem)
        said += [f"  {f.path}:{f.line}: {f.text}" for f in found[:SHOWN]]
        if len(found) > SHOWN:
            said.append(f"  and {len(found) - SHOWN} more")
        if not found:
            said.append(f"  no line is new since {commit[:9]}; was {NUMBERS.relative_to(ROOT)} changed by hand?")
    return allowed, said


SKIP_LIST = re.compile(r"^config/(?P<elf>[^/]+)/(?P<program>\w+)\.shared_skip\.txt$")
Where = collections.namedtuple("Where", "path first last")    # a definition's file and lines


def skipped_at(commit=None):
    """{(game, program): names} a game does not take from the files of both games (config/<ELF>/<program>.shared_skip.txt),
    at commit, or on disk without one."""
    games = {elf: game for game, elf in functions.GAMES.items()}
    if commit is None:
        found = {p.relative_to(ROOT).as_posix(): p.read_text() for p in (ROOT / "config").glob("*/*.shared_skip.txt")}
    else:
        found = {p: git("show", f"{commit}:{p}").decode(errors="replace")
                 for p in git("ls-tree", "-r", "--name-only", commit, "config").decode().split()
                 if SKIP_LIST.match(p)}
    out = collections.defaultdict(set)
    for path, text in found.items():
        m = SKIP_LIST.match(path)
        if m and m["elf"] in games:
            out[games[m["elf"]], m["program"]] |= set(todo.read_skips(text))
    return out


F2_LIST = re.compile(r"^config/SLPM_656\.92/(?:(?P<program>\w+)\.)?(?:shared\.)?symbol_addrs\.txt$")
ADDRESS_NAME = re.compile(r"(?:f2_)?func_[0-9A-F]{6,8}")
LISTED = re.compile(r"(?m)^(\w+)\s*=\s*0x[0-9A-Fa-f]+\s*;")


def f2_names_at(commit=None):
    """{program: names} File 2's symbol lists give each program (its own lists and main's, which every program reads),
    at commit, or on disk without one. File 2 links a function of the files of both games only under a name its asm
    has, and its asm names a function only from these lists (or by its address)."""
    if commit is None:
        found = {p.relative_to(ROOT).as_posix(): p.read_text(errors="replace")
                 for p in (ROOT / "config/SLPM_656.92").glob("*symbol_addrs.txt")}
    else:
        found = {p: git("show", f"{commit}:{p}").decode(errors="replace")
                 for p in git("ls-tree", "-r", "--name-only", commit, "config").decode().split() if F2_LIST.match(p)}
    by_list = collections.defaultdict(set)
    for path, text in found.items():
        if m := F2_LIST.match(path):
            by_list[m["program"] or "main"] |= set(LISTED.findall(text))
    main = by_list["main"]
    return collections.defaultdict(lambda: set(main), {p: names | main for p, names in by_list.items()})


_INDEXED = {}


def games_in(side, skipped, f2_names):
    """{name: {game: [Where]}}: for each function of the games' own code, the games whose programs build a definition of
    it. A file for one game, or a block under #ifdef VERSION_F1/F2, builds for that game only; a game does not take a
    function of a file for both games that its skip list names (it uses its own copy); File 2 takes one only under a
    name its lists give that program (f2_names_at) or an address name, so a File 2 twin first named in its shared list
    is new for File 2; a NON_MATCHING draft builds for no game (drafts_in has those)."""
    return _index(side, skipped, f2_names)[0]


def drafts_in(side, skipped, f2_names):
    """{name: {game: [Where]}}: the NON_MATCHING drafts, under each game whose build would compile the draft were it
    switched on. No program links a draft, so the skip lists and File 2's names do not matter for it."""
    return _index(side, skipped, f2_names)[1]


def _index(side, skipped, f2_names):
    """(games_in, drafts_in) of one side, worked out once."""
    if id(side) not in _INDEXED:
        found = collections.defaultdict(lambda: collections.defaultdict(list))
        drafted = collections.defaultdict(lambda: collections.defaultdict(list))
        for p, t in side.items():
            if p.endswith(".c") and not csource.is_library(p):
                shared = p.startswith("src/") and folders.owner(p) == folders.BOTH
                program = folders.program_of(p) if shared else None
                renamed = dict(game_lines.DEFINE.findall(t))
                for d in game_lines.definitions(p, t, collections.defaultdict(set), collections.defaultdict(set)):
                    fn = d.function
                    where = Where(p, t.count("\n", 0, fn.start) + 1, t.count("\n", 0, fn.end) + 1)
                    if fn.draft:                            # a NON_MATCHING draft is built into no program
                        for game in d.compiled:
                            drafted[fn.name][game].append(where)
                        continue
                    names = {fn.name, renamed.get(fn.name, fn.name)}
                    for game in d.compiled:
                        if shared and names & skipped[game, program]:
                            continue
                        if shared and game == "f2" and not (names & f2_names[program]
                                                            or any(ADDRESS_NAME.fullmatch(n) for n in names)):
                            continue                         # File 2's asm has no such name: it links its own
                        found[fn.name][game].append(where)
        _INDEXED[id(side)] = found, drafted
    return _INDEXED[id(side)]


def is_new(name, now, old):
    """(here, fresh): where the function is defined now, finished or draft, and, for the games it is new in, where. now
    and old are (files, skipped, f2_names). A finished function counts as new when a game builds it that did not build a
    function of that name when the numbers last changed, so File 2's copy of a function that File 1 already had is new,
    and so is File 2's first use of a shared copy its skip list used to keep out. A NON_MATCHING draft counts as new for
    a game that then had no C of that name at all, finished or draft: a first draft is new work, a draft that was there
    is not."""
    built, drafted = games_in(*now).get(name, {}), drafts_in(*now).get(name, {})
    had_built = games_in(*old).get(name, {}).keys()
    had_c = had_built | drafts_in(*old).get(name, {}).keys()
    fresh = collections.defaultdict(list)
    for game, places in built.items():
        if game not in had_built:
            fresh[game] += places
    for game, places in drafted.items():
        if game not in had_c:
            fresh[game] += places
    return built.keys() | drafted.keys(), dict(fresh)


def allow_new(names, now, allowed):
    """Raise the numbers by the unnamed fields and addresses that new functions and first drafts use in their own lines.
    A use the numbers already held is not allowed again: when a draft is finished, or moves, only what is new counts."""
    files = csource.project_files()
    commit, old = before()
    then = (old, skipped_at(commit), f2_names_at(commit))
    was = None                                             # the old findings, read once if a name needs them
    for name in names:
        here, fresh = is_new(name, (files, skipped_at(), f2_names_at()), then)
        if not here:
            sys.exit(f"ratchet: no C file of the games' own code defines {name}")
        if not fresh:
            had = games_in(*then).get(name) or drafts_in(*then)[name]
            sys.exit(f"ratchet: {name} is not new: its games already had C for it in "
                     f"{next(iter(had.values()))[0].path}")
        places = {w for found in fresh.values() for w in found}
        mine = [f for f in now if f.key == name and f.problem in WITH_NEW_CODE]
        inside = [f for f in mine if any(f.path == w.path and w.first <= f.line <= w.last for w in places)]
        if was is None:
            was = under_new_names(problems.find(old), now, *renames(commit))
        held = collections.Counter((f.folder, f.problem, f.text) for f in was
                                   if f.key == name and f.problem in WITH_NEW_CODE)
        held.subtract((f.folder, f.problem, f.text) for f in mine if f not in inside)   # still outside the new code
        for f in inside:
            if held[f.folder, f.problem, f.text] > 0:
                held[f.folder, f.problem, f.text] -= 1
            else:
                allowed[f.folder, f.problem] += 1
    return allowed


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    what = ap.add_mutually_exclusive_group()
    what.add_argument("--update", action="store_true")
    what.add_argument("--add", nargs="+", metavar="FUNCTION")
    args = ap.parse_args()
    now = problems.find(csource.project_files())
    if not NUMBERS.exists():
        if not args.update or git("log", "-1", "--format=%H", "--", str(NUMBERS.relative_to(ROOT))):
            sys.exit(f"ratchet: {NUMBERS.relative_to(ROOT)} is missing: git checkout {NUMBERS.relative_to(ROOT)}")
        write_numbers(counted(now))
        print(f"ratchet: wrote the first {NUMBERS.relative_to(ROOT)}")
        return
    allowed = read_numbers()
    if args.add:
        allowed = allow_new(args.add, now, allowed)
    followed, said = worse(now, allowed)
    if said:
        print("\n".join(said))
        sys.exit("ratchet: this makes the code harder to read (docs/CHECKS.md says what to do)")
    count = counted(now)
    kept = collections.Counter({k: min(n, count[k]) for k, n in followed.items()})
    if args.update or args.add:
        write_numbers(kept)
        print(f"ratchet: {sum(allowed.values()):,} problems allowed before, {sum(kept.values()):,} now")
    elif +kept != +allowed:
        print("ratchet: fine, and better or moved: keep it with tools/ratchet.py --update")
    else:
        print("ratchet: fine")


if __name__ == "__main__":
    main()
