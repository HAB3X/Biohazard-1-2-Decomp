#!/usr/bin/env python3
"""Run every check a change has to pass that needs no disc. The pre-commit hook and GitHub run this.

    python3 -I tools/checks.py

docs/CHECKS.md says what each one is for. tools/build.py is the other half: it needs your disc.
"""
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# The labels over every function's comment (docs/CHECKS.md, "Labels"). Switch this on in the commit that runs
# tools/game_lines.py --mark and tools/name_lines.py --mark on the whole tree: before that they would all fail.
CHECK_LABELS = True
CHECKS = (("firewall.py",), ("ratchet.py",), ("names.py", "--check"), ("bugs.py", "--check"),
          ("versions.py", "--check"), ("skipped.py", "--check"), ("todo.py", "--check"), ("drafts.py",),
          ("enums.py", "--check"), ("naming.py", "--check"),
          *((("game_lines.py", "--check"), ("name_lines.py", "--check")) if CHECK_LABELS else ()))


# The checks only read the tree, so they run side by side (CHECKS_JOBS at a time, 1 = one after another); each one's
# output is printed whole, in the order above, once it is done.
JOBS = max(1, int(os.environ.get("CHECKS_JOBS", "4")))


def run_one(check):
    name, *args = check
    started = time.monotonic()
    r = subprocess.run([sys.executable, "-I", str(ROOT / "tools" / name), *args], cwd=ROOT, capture_output=True,
                       text=True)
    return name, r.returncode, r.stdout + r.stderr, time.monotonic() - started


def main():
    failed = []
    with ThreadPoolExecutor(JOBS) as pool:
        for name, code, said, took in pool.map(run_one, CHECKS):
            sys.stdout.write(said if said.endswith("\n") or not said else said + "\n")
            if code:
                failed.append(name)
                print(f"checks: {name} refused ({took:.0f} s)", flush=True)
    if failed:
        sys.exit(f"checks: refused by {', '.join(failed)}")


if __name__ == "__main__":
    main()
