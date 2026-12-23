#!/usr/bin/env python3
"""Every function of both games, without a disc: its program, address, length and name, and whether it was ever C.

    python -I tools/functions.py --from-disc     # makes config/<ELF>/functions.tsv again (needs configure.py and build.py)

config/<ELF>/functions.tsv is the list that tools/todo.py, tools/where.py and tools/map.py read when there is no asm/
folder. It holds no code. Names come from the symbol lists, so a renamed function shows its new name at once; the table's
own name is only for functions the lists do not name. Make it again after the split changes (configure.py) and now and
then as functions are finished, so that the callers it records stay current.
"""
import argparse
import collections
import csv
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import folders  # noqa: E402

GAMES = {"f1": "SLPM_654.28", "f2": "SLPM_656.92"}
COLUMNS = ("program", "address", "instructions", "name", "kind", "calls")
# kind: C (built from C when the table was made), left (not yet), assembly (written in assembly by its makers: never C),
# padding (nops before a program's first function: no function at all).
# calls: the addresses of the functions it calls, in its own program or in main
LINKED = re.compile(r"^ \.text\.(\S+)\s+0x[0-9a-f]+\s+0x[0-9a-f]+\s+\S+", re.M)
PIECE = re.compile(r"(?m)^(?=nonmatching )")
INSTRUCTION = re.compile(r"(?m)^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)[ \t]*(.*)$")
ENTRY = re.compile(r"(?m)^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;[^\n]*type:func")
BUILT_FROM = "built-from.txt"                                # what tools/build.py writes beside link.map (build.BUILT_FROM)
ADDRESS_NAME = re.compile(r"(?:f[12]_)?(?:func|sub|fn|FUN)_[0-9A-Fa-f]{6,8}\w*")

Row = collections.namedtuple("Row", COLUMNS)


def table(elf):
    return ROOT / "config" / elf / "functions.tsv"


def names(elf, program):
    """{address: name} from the symbol lists the program's split reads, in its order: a later list wins."""
    config = (ROOT / "config" / elf / f"{program}.yaml").read_text()
    lists = re.search(r"symbol_addrs_path:\n((?:\s+- \S+\n)+)", config)
    out = {}
    for path in re.findall(r"- (\S+)", lists[1]) if lists else ():
        if (ROOT / path).exists():
            out |= {int(a, 16): n for n, a in ENTRY.findall((ROOT / path).read_text())}
    return out


def rows(game):
    """[Row] of a game, in each program's order, with the names the symbol lists give now."""
    elf = GAMES[game]
    if not table(elf).exists():
        sys.exit(f"{table(elf).relative_to(ROOT)} is missing: python -I tools/functions.py --from-disc")
    out, named = [], {}
    with table(elf).open(newline="") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            if row["program"] not in named:
                named[row["program"]] = names(elf, row["program"])
            out.append(Row(**(row | {"name": named[row["program"]].get(int(row["address"], 16), row["name"])})))
    return out


def callers(rows):
    """{(program, address): [addresses of the functions that call it]} of a game's rows; a call from an overlay into
    main is listed under main."""
    out = collections.defaultdict(list)
    programs = {(r.program, r.address.lstrip("0")) for r in rows}
    for r in rows:
        for to in r.calls.split():
            out[(r.program if (r.program, to) in programs else "main"), to.zfill(8)].append(r.address)
    return out


def neighbours(rows):
    """{(program, address): (names of its callers, names of what it calls)} of a game's rows, real names first."""
    named = {(r.program, r.address): r.name for r in rows}
    up = callers(rows)
    out = {}
    for r in rows:
        down = [(r.program, a.zfill(8)) if (r.program, a.zfill(8)) in named else ("main", a.zfill(8)) for a in r.calls.split()]
        both = ([(r.program, a) for a in up[r.program, r.address]], down)
        real_first = lambda n: bool(ADDRESS_NAME.fullmatch(n))  # noqa: E731
        out[r.program, r.address] = tuple(sorted((named[k] for k in keys if k in named), key=real_first)
                                          for keys in both)
    return out


def listing(elf, program):
    """[(address, name)] of a program in the game's order: from configure.py's asm when there is one, else from the table."""
    asm = ROOT / "asm" / elf / program / "text.s"
    if asm.exists():
        out, name = [], None
        for line in asm.open():
            if line.startswith("glabel "):
                name = line.split()[1]
            elif name and (m := INSTRUCTION.search(line)):
                out.append((int(m[1], 16), name))
                name = None
        return sorted(out)
    game = next(g for g, e in GAMES.items() if e == elf)
    return [(int(r.address, 16), r.name) for r in rows(game) if r.program == program] if table(elf).exists() else []


# ---- from the disc ----

# Library functions their makers wrote in assembly that the rule in never_c does not catch (owner's decision,
# 2026-12-22): each counts as assembly in every game that has it, never as C and never as left.
MMI = "hand-written assembly: uses 128-bit EE instructions ee-gcc cannot emit"
TIMER = ("hand-written assembly: the timer read is one fixed block (the same registers and movz in both functions); "
         "iGetTimerSystemTime leaves its jr $ra delay slot empty, which ee-gcc never does for C")
SA_MMI = "hand-written assembly: uses the EE's shift-amount register (mtsab, qfsrv) and 128-bit instructions ee-gcc cannot emit"
HAND_WRITTEN = {
    "Libc_Memchr": MMI, "memcmp": MMI, "memset": MMI, "strcat": MMI, "strchr": MMI, "strcmp": MMI, "strcpy": MMI,
    "strlen": MMI, "strncat": MMI, "strncmp": MMI, "strncpy": MMI, "_copyRefImage": MMI,
    "sceSifWriteBackDCache": "hand-written assembly: a loop of cache instructions, which ee-gcc cannot emit",
    "func_00116DBC": "hand-written assembly: a lone jr $ra whose delay slot is the next function's first instruction",
    # libmpeg's motion-compensation fetchers: the SA register (mtsab, qfsrv) and MMI byte/halfword ops (pextlb, paddh)
    **{f"_ri{kind}_{bits:03b}": SA_MMI for kind in "x0" for bits in range(8)},
    "_copyAddRefImage": MMI,
    # CRI Sofdec's colour converters: 2,500 instructions each of MMI saturating arithmetic (paddsh, pminh, pmaxh, ppacb)
    "cftraw_CnvMbRAW8toARGB": MMI, "cftraw_CnvMbRAW8toPlaneARGB": MMI,
    # libkernl (lead's ruling of 2026-12-23): the two timer reads share one fixed block of registers, and
    # iGetTimerSystemTime leaves its jr $ra delay slot empty; InitTLB32MB keeps its entry counter in t9, a caller-saved
    # register, across three calls to _SetTLBEntry, which no compiler does for an unpinned variable
    "iGetTimerSystemTime": TIMER, "GetTimerSystemTime": TIMER,
    "InitTLB32MB": "hand-written assembly: keeps a counter in t9 (caller-saved) across calls, and writes COP0 (mtc0)",
}


# Owner's decision (2026-12-22, relayed by the lead): the all-nop entry the split makes at the start of each program
# (func_xxxxx040 in the overlays, the first entry of main) is padding, not a function.
PADDING = "nop padding before the program's first function: not a function"


def padding(code):
    """Whether a piece of the split is only nops: padding, not a function."""
    return all(op == "nop" for op, _ in code)


def never_c(name, code):
    """Whether its makers wrote a function in assembly: Sony's kernel calls, code using the kernel's registers, the start,
    and the library functions in HAND_WRITTEN."""
    ops = [op for op, _ in code if op != "nop"]
    return name == "_start" or name in HAND_WRITTEN or "eret" in ops or ("syscall" in ops and len(ops) <= 4) or \
        any(re.search(r"\$k[01]\b", args) for _, args in code)


def stale(folder, head):
    """Why a target's build folder does not stand for commit `head`, or None when it does: tools/build.py writes the
    commit it built from beside link.map (build.BUILT_FROM)."""
    stamp = folder / BUILT_FROM
    said = dict(line.split(" ", 1) for line in stamp.read_text().splitlines() if " " in line) if stamp.exists() else {}
    if "commit" not in said:
        return "no record of the commit it was built from"
    if said["commit"] != head:
        return f"built from {said['commit'][:9]}, not HEAD ({head[:9]})"
    if said.get("changes") != "none":
        return "built with changes that were not committed"
    return None


def survey(elf):
    """The rows of config/<ELF>/functions.tsv, from configure.py's asm and build.py's link maps. Refuses a build that
    was not made from HEAD: its link maps would give the wrong functions as finished."""
    out, main = [], {}
    head = subprocess.run(["git", "rev-parse", "HEAD"], cwd=ROOT, capture_output=True, text=True, check=True).stdout.strip()
    for target in folders.PROGRAMS:
        listing_s, link = ROOT / "asm" / elf / target / "text.s", ROOT / "build" / elf / target / "link.map"
        if not listing_s.exists():
            continue
        if not link.exists():
            sys.exit(f"{link.relative_to(ROOT)} is missing: run tools/build.py f1 f2 first")
        if why := stale(link.parent, head):
            sys.exit(f"{link.parent.relative_to(ROOT)}: {why}: build again (tools/build.py f1 f2) before --from-disc")
        built = {m[1] for m in LINKED.finditer(link.read_text(errors="replace").split("Memory Configuration", 1)[-1])}
        pieces, calls = [], {}
        for piece in PIECE.split(listing_s.read_text())[1:]:
            name = re.match(r"nonmatching ([\w.$]+)", piece)[1]
            if f"\nglabel {name}\n" not in piece:             # data in the middle of the code
                continue
            code = INSTRUCTION.findall(piece)
            # the padding after the last instruction is not the function's
            length = next((n for n in range(len(code), 2, -1) if code[n - 1][1] != "nop" or code[n - 2][1][0] in "bj"), 2)
            pieces.append((name, int(code[0][0], 16), length, [(op, args) for _, op, args in code]))
            calls[name] = list(dict.fromkeys(args.strip() for _, op, args in code
                                             if op in ("jal", "j") and re.fullmatch(r"\w+", args.strip())))
        at = {name: address for name, address, _, _ in pieces}
        for name, address, length, code in sorted(pieces, key=lambda p: p[1]):
            kind = "C" if name in built else "padding" if padding(code) else "assembly" if never_c(name, code) else "left"
            called = dict.fromkeys(f"{a:X}" for n in calls[name] if (a := at.get(n, main.get(n))) is not None and n != name)
            out.append(Row(target, f"{address:08X}", length, name, kind, " ".join(called)))
        if target == "main":
            main = at
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--from-disc", action="store_true", required=True)
    ap.parse_args()
    for elf in GAMES.values():
        found = survey(elf)
        if not found:
            sys.exit(f"asm/{elf} is missing: run configure.py with your disc first")
        with table(elf).open("w", newline="") as f:
            csv.writer(f, delimiter="\t", lineterminator="\n").writerows([COLUMNS, *found])
        kinds = collections.Counter(r.kind for r in found)
        print(f"{table(elf).relative_to(ROOT)}: {len(found):,} functions, {kinds['left']:,} left")


if __name__ == "__main__":
    main()
