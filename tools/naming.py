#!/usr/bin/env python3
"""One naming style for functions: System_Verb (docs/STYLE.md, "Names").

    python3 -I tools/naming.py                # how many names follow the style, break it, or are exceptions
    python3 -I tools/naming.py --check        # refuse a new function name that breaks the style
    python3 -I tools/naming.py --known        # after renaming: take the renamed names off config/naming_allowed.txt
    python3 -I tools/naming.py --exceptions   # the names kept in another project's form, each with its `// src:` line
    python3 -I tools/naming.py --left FOLDER  # the older names in one folder that still break the style

A function the project names is `System_Verb`: a capitalised word for the part of the game, an underscore, then
capitalised words that say what it does (Moth_LeaveWall, SaveScreen_Run, Coll_ResolveHits). A File 2 twin may end in
`F2` (Card_SetUpScreenF2) or `_f2`. These keep their own form:
- address names (func_005D2AF0): tools/ratchet.py counts them;
- code in libraries/: a library keeps its authors' names;
- names whose symbol-list `// src:` line gives another source than our own reading: a Capcom symbol table (MH1-SYM,
  CFE-SYM, ...), the game's own text (STRING), a library's source or another decomp (MH2-DECOMP, ...). Our own readings
  are BEHAVIOUR, TWIN, PORT-DOCS, COMMUNITY and PAL-SERVER;
- `static inline` helpers inside one file (IdF32): they have no symbol and are named for the expression they wrap.
config/naming_allowed.txt lists the older names that break the style. It can only shrink: --check refuses a name the
list gained against the copy on the hab3x branch (where there is one), a name the code no longer has (run --known), and any new name that breaks the style.
It needs no disc.
"""
import argparse
import collections
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import names  # noqa: E402

ROOT = csource.ROOT
ALLOWED = ROOT / "config" / "naming_allowed.txt"
STYLE = re.compile(r"[A-Z][A-Za-z0-9]*_[A-Z0-9][A-Za-z0-9]*(?:_f[12])?")
ADDRESS = names.PLACEHOLDER
OUR_READINGS = ("BEHAVIOUR", "TWIN", "PORT-DOCS", "COMMUNITY", "PAL-SERVER")
HEADER = ("# Function names from before the naming rule (docs/STYLE.md, \"Names\") that do not follow it.\n"
          "# tools/naming.py --known takes renamed names off; never add one.\n")


def defined():
    """{name: [path, ...]} of every function the project's own C (src/) defines, static inline helpers left out."""
    out = collections.defaultdict(list)
    for path, text in csource.project_files().items():
        if not path.endswith(".c") or csource.is_library(path):
            continue
        for f in csource.parse(path, text).functions:
            head = text[text.rfind("\n", 0, f.start) + 1:f.start + 200]
            if re.match(r"\s*static\s+inline\b", head):
                continue
            out[f.name].append(path)
    return out


def sources():
    """{name: the `// src:` line above it} for names whose evidence is another project's name, not our reading."""
    out = {}
    for name, _, _, _, said, _ in names.listed():
        if said and re.match(r"[\w-]+", said[-1])[0] not in OUR_READINGS:
            out.setdefault(name, said[-1])
    return out


def judge():
    """(follows, breaks, exceptions) over the defined names; exceptions is {name: why}."""
    found, other = defined(), sources()
    follows, breaks, exceptions = set(), set(), {}
    for name in found:
        if STYLE.fullmatch(name):
            follows.add(name)
        elif ADDRESS.fullmatch(name):
            exceptions[name] = "address name"
        elif name in other:
            exceptions[name] = other[name]
        else:
            breaks.add(name)
    return found, follows, breaks, exceptions


def listed(text):
    return {line.strip() for line in text.splitlines() if line.strip() and not line.startswith("#")}


def on_hab3x():
    """The allowed list as hab3x has it, or None when hab3x has none yet (or this is no git checkout)."""
    r = subprocess.run(["git", "show", "hab3x:config/naming_allowed.txt"], cwd=ROOT, capture_output=True, text=True)
    return listed(r.stdout) if r.returncode == 0 else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--known", action="store_true")
    ap.add_argument("--exceptions", action="store_true")
    ap.add_argument("--left", metavar="FOLDER")
    ap.add_argument("--start", action="store_true", help=argparse.SUPPRESS)  # writes the first list; used once
    args = ap.parse_args()
    found, follows, breaks, exceptions = judge()
    allowed = listed(ALLOWED.read_text()) if ALLOWED.exists() else set()
    if args.start:
        ALLOWED.write_text(HEADER + "".join(f"{n}\n" for n in sorted(breaks)))
        print(f"naming: {len(breaks):,} older names written to {ALLOWED.relative_to(ROOT)}")
        return
    if args.exceptions:
        for name in sorted(exceptions):
            if exceptions[name] != "address name":
                print(f"{name}\t{exceptions[name]}")
        return
    if args.left:
        for name in sorted(n for n in breaks if any(p.startswith(args.left.rstrip("/") + "/") for p in found[n])):
            print(f"{name}\t{found[name][0]}")
        return
    if args.known:
        keep = allowed & breaks
        ALLOWED.write_text(HEADER + "".join(f"{n}\n" for n in sorted(keep)))
        print(f"naming: {len(allowed) - len(keep):,} names taken off the list; {len(keep):,} left")
        return
    problems = []
    new = sorted(breaks - allowed)
    if new:
        problems.append("these function names break the style (System_Verb, docs/STYLE.md \"Names\"):\n  "
                        + "\n  ".join(f"{n} ({found[n][0]})" for n in new))
    stale = sorted(allowed - breaks)
    if stale:
        problems.append(f"config/naming_allowed.txt lists {len(stale):,} names that no longer break the style or no "
                        f"longer exist (for example {', '.join(stale[:5])}): run tools/naming.py --known")
    base = on_hab3x()
    if base is not None and allowed - base:
        gained = sorted(allowed - base)
        problems.append(f"config/naming_allowed.txt gained {len(gained):,} names against hab3x's copy (for example "
                        f"{', '.join(gained[:5])}): the list can only shrink; rename them to System_Verb instead")
    if problems:
        sys.exit("naming: " + "\nnaming: ".join(problems))
    print(f"naming: {len(follows):,} names follow the style, {len(exceptions):,} keep another form (address, Capcom, "
          f"library or donor names), {len(breaks):,} older names still break it (config/naming_allowed.txt)")


if __name__ == "__main__":
    main()
