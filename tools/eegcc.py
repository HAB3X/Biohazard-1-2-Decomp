#!/usr/bin/env python3
"""Run Sony's ee-gcc (decomp.me's builds) for the libraries' C: Sony's SDK, CRI's middleware, libhttps.

A compiler id is a folder of tools/compilers/ (`ee-gcc2.96`, `ee-gcc2.9-991111`, `ee-gcc2.9-991111-01`), with
`+as210` to assemble with ee-gcc 2.96's ee-as 2.10 instead of the compiler's own assembler (Sony's later SDK
objects were: it fills branch and return delay slots). Fetch them with `python configure.py --compilers`.

They are 32-bit x86 Linux programs. On Linux they run directly (install the i386 C library: `libc6:i386`).
On macOS they run in a Lima VM that mounts this folder at the same path and runs i386 programs through
qemu-user: `limactl` with the VM named by $EEGCC_VM (default `bh-linux`), started if it is stopped.
docs/COMPILER.md has the set-up.

    python -I tools/eegcc.py ee-gcc2.96 "-O2 -G0" src.c out.o
"""
import os
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CDIR = ROOT / "tools/compilers"


def is_eegcc(cc):
    return cc.startswith("ee-gcc")


def command(cc, flags, src, out, defines=()):
    """the shell command, run from ROOT, that compiles src (relative to ROOT) to out"""
    base, _, asm = cc.partition("+")
    exe = CDIR / base / "bin/ee-gcc"
    if not exe.exists():
        sys.exit(f"compiler {base} missing: python configure.py --compilers")
    pre = [f"-B{CDIR / 'ee-gcc2.96/ee/bin'}/"] if asm == "as210" else []
    if asm not in ("", "as210"):
        sys.exit(f"unknown assembler {asm!r} in compiler id {cc}")
    args = [exe, *pre, "-c", *flags.split(), *defines, "-ffunction-sections", "-Iinclude", "-o", out, src]
    return " ".join(shlex.quote(str(a)) for a in args)


def run_batch(jobs):
    """Compile [(cc, flags, src, out, defines)] in parallel. Returns {out: error text} for those that failed."""
    if not jobs:
        return {}
    lines = []
    for cc, flags, src, out, defines in jobs:
        Path(out).unlink(missing_ok=True)
        lines.append(f"cd {shlex.quote(str(ROOT))} && {command(cc, flags, src, out, defines)} "
                     f"> {shlex.quote(str(out))}.log 2>&1")
    script = Path(jobs[0][3]).parent / "eegcc_jobs.txt"
    script.write_text("\0".join(lines))
    run = ["sh", "-c", f"xargs -0 -P{int(os.environ.get('BUILD_JOBS', '3'))} -n1 sh -c < {shlex.quote(str(script))}"]
    if sys.platform == "darwin":
        vm = os.environ.get("EEGCC_VM", "bh-linux")
        if not shutil.which("limactl"):
            sys.exit("ee-gcc runs in a Lima VM on macOS: install Lima (docs/COMPILER.md)")
        st = subprocess.run(["limactl", "list", "--format", "{{.Status}}", vm], capture_output=True, text=True)
        if st.stdout.strip() != "Running":
            subprocess.run(["limactl", "start", vm], check=True, capture_output=True)
        run = ["limactl", "shell", vm, "--"] + run
    subprocess.run(run)
    failed = {}
    for _, _, _, out, _ in jobs:
        log = Path(f"{out}.log")
        if not Path(out).exists():
            failed[out] = log.read_text(errors="replace") if log.exists() else "no output"
        else:
            fix_symtab_info(Path(out))
        log.unlink(missing_ok=True)
    script.unlink(missing_ok=True)
    return failed


def fix_symtab_info(path):
    """ee-gcc's gas puts its `gcc2_compiled.` LOCAL symbols after .symtab's sh_info (the first global),
    which current ld rejects: recount it. (From dmc3-decomp's tools/build.py, CC0.)"""
    d = bytearray(path.read_bytes())
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", d, 0x2E)
    for i in range(shnum):
        o = shoff + i * shentsize
        if struct.unpack_from("<I", d, o + 4)[0] != 2:  # SHT_SYMTAB
            continue
        off, size = struct.unpack_from("<II", d, o + 16)
        binds = [d[off + k * 16 + 12] >> 4 for k in range(size // 16)]
        first_global = next((k for k, b in enumerate(binds) if b != 0), len(binds))
        if all(b == 0 for b in binds[:first_global]) and all(b != 0 for b in binds[first_global:]):
            struct.pack_into("<I", d, o + 28, first_global)
            path.write_bytes(d)
        return


if __name__ == "__main__":
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    bad = run_batch([(sys.argv[1], sys.argv[2], sys.argv[3], str(Path(sys.argv[4]).resolve()), ())])
    for out, err in bad.items():
        sys.exit(err)
