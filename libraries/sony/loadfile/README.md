# Loadfile

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **loadfile**

**This folder:** Loading modules.

## How it works

- Two functions that set up the processor's memory map (TLB), the table of which addresses lead to real memory.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [func_0010EDE8.c](func_0010EDE8.c) | Both games | `SetTLBEntry` |
| [func_0010EE78.c](func_0010EE78.c) | Both games | `InitTLB` |

Made by `tools/signs.py`.
