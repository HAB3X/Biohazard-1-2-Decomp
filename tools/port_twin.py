#!/usr/bin/env python3
"""Try the other game's finished C on each unfinished function, and say how close it comes.

    python -I tools/port_twin.py                    # main and the overlays; report to --out
    python -I tools/port_twin.py --with-game        # game's functions too (report only: game is not matched now)
    python -I tools/port_twin.py --function NAME    # one function

A function's twin is the other game's function with the same code:
- the same name, finished in the other game's C (a shared file this game's skip list keeps out, or the other game's
  own file), or
- under another name: the other game's finished function tools/donors.py ranks first with a shape of at least
  --shape (the same instructions in nearly the same order).
The twin's file is compiled as it is, with this game's VERSION_ define and the file's compiler (tools/try.py does
it), the twin renamed to this game's name by a -D flag, and
compared with the game's instructions as try.py compares: addresses masked. Each result is one of: matches (try.py
says OK: land it, then the full build decides), N words off, does not compile (the compiler's first line), or
absent (an #if leaves the twin out of this game). Nothing in the tree changes.

Needs the disc's split (configure.py) and the compilers.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import build  # noqa: E402
import csource  # noqa: E402
import donors  # noqa: E402
import todo  # noqa: E402

RESULT = re.compile(r"^\s+(OK|XX|draft|\?)\s+(\w+)?:?\s*(.*)$", re.M)
DIFFER = re.compile(r"(\d+) vs (\d+) instructions, (\d+) differ")


def try_twin(game, program, name, path, twin):
    """(result, words off or None) of the twin's C in `path` compiled as `name` for game.program."""
    source = ROOT / path
    command = [sys.executable, "-I", str(ROOT / "tools" / "try.py"), f"{game}.{program}", str(source), name]
    if twin != name:          # the file's own compiler and flags, and the twin renamed by a define: no copy in the tree
        _, flags = build.compiler_for(source, game)
        command += ["--flags", f"{flags} -D{twin}={name}"]
    run = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, timeout=600)
    return read_result(run.stdout + run.stderr, name)


def read_result(said, name):
    """(result, words off or None) from what tools/try.py printed about `name`."""
    for status, found, rest in RESULT.findall(said):
        if found != name and status != "?":
            continue
        if status == "OK" or status == "draft" and "the same" in rest:
            return "matches", 0
        if m := DIFFER.search(rest):
            return f"{m[3]} words off ({m[1]} vs {m[2]} instructions)", int(m[3])
        if "does not compile" in rest:
            break
        if status == "?":
            return f"absent: {rest.strip()[:120]}", None
    lines = said.strip().splitlines()
    at = next((i for i, line in enumerate(lines) if "rror" in line), None)
    # MWCC puts a caret line after "Error:" and the message on the next line
    error = " ".join(line.strip("# \t") for line in lines[at:at + 2] if line.strip("#^ \t")) if at is not None \
        else lines[-1] if lines else ""
    return f"does not compile: {' '.join(error.split())[:160]}", None


def candidates(found, left, finished, shape, function, with_game):
    """[(game, program, name, instructions, twin's game, twin's name, twin's file, how found)]"""
    out = []
    files = csource.project_files()
    sources = {g: todo.Source(g, files) for g in donors.GAMES}
    for game in donors.GAMES:
        other = "f2" if game == "f1" else "f1"
        twins, done = donors.twin_index(found, finished, game)
        for x in left:
            if x.game != game or (function and x.name != function) or (not with_game and x.program == "game"):
                continue
            f = found[game].get(x.program, {}).get(x.name)
            size = len(f.words) if f else x.size
            same = sources[other].finished.get(x.program, {}).get(x.name)
            if same:
                why = todo.skips(donors.GAMES[game], x.program).get(x.name)
                out.append((game, x.program, x.name, size, other, x.name, same.file.path,
                            f"same name (skip list: {why})" if why else "same name"))
                continue
            if f is None:
                continue
            best = next(iter(twins.rank(f, blind=True)), None)
            if best and best[1] in done and best[2]["shape"] >= shape:
                twin = twins.donors[best[1]]
                program = best[1].split(":")[1]
                fn = sources[other].finished[program][twin.name]
                out.append((game, x.program, x.name, size, other, twin.name, fn.file.path, f"shape {best[2]['shape']:.2f}"))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--function", help="only this unfinished function")
    ap.add_argument("--with-game", action="store_true", help="also game's functions (report only)")
    ap.add_argument("--shape", type=float, default=0.8, help="least shape for a twin under another name (0.8)")
    ap.add_argument("--out", type=Path, default=ROOT / "build" / "port_twin.md",
                    help="the report (default: build/port_twin.md)")
    a = ap.parse_args()
    found = donors.outbreak()
    left, finished = donors.state()
    tried = []
    for game, program, name, size, other, twin, path, how in candidates(found, left, finished, a.shape, a.function,
                                                                        a.with_game):
        result, off = try_twin(game, program, name, path, twin)
        tried.append((off if off is not None else 10 ** 6, game, program, name, size, other, twin, path, how, result))
        print(f"{game} {program} {name}: {result}", file=sys.stderr if not a.function else sys.stdout)
    tried.sort(key=lambda t: (t[0], t[1], t[2], t[3]))
    lines = ["# Twins tried", "", "Each unfinished function with a finished twin in the other game, its twin's C compiled "
             "for this game (tools/port_twin.py), closest first. *matches* means try.py says OK: the full build decides.",
             "", "| Game | Program | Function | Instructions | Twin (other game) | Found by | File | Result |",
             "|---|---|---|---|---|---|---|---|"]
    lines += [f"| {game} | {program} | `{name}` | {size} | `{twin}` | {how} | {path} | {result.replace('|', '/')} |"
              for _, game, program, name, size, other, twin, path, how, result in tried]
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text("\n".join(lines) + "\n")
    outright = sum(t[0] == 0 for t in tried)
    print(f"{a.out}: {len(tried)} twins tried, {outright} match outright, "
          f"{sum(0 < t[0] <= 10 for t in tried)} within 10 words, {sum(t[0] == 10 ** 6 for t in tried)} no comparison")


if __name__ == "__main__":
    main()
