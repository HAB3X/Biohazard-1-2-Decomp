# Libmc

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libmc**

**This folder:** Memory cards.

## How it works

- Memory cards: opening, reading, writing and deleting files and folders on the card. The game's save code (src/engine/memory_cards) uses it.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [func_001972D8.c](func_001972D8.c) | Both games | `sceScfGetAspect` |
| [func_001974E0.c](func_001974E0.c) | Both games | `tobcd`, `frombcd` |
| [func_001977B8.c](func_001977B8.c) | Both games | `AdjustTime` |
| [func_00197218.c](func_00197218.c) | Both games | `IsT10K` |
| [func_00197318.c](func_00197318.c) | Both games | `sceScfGetSpdif` |
| [func_00197530.c](func_00197530.c) | Both games | `convertfrombcd` |
| [func_00197530_1.c](func_00197530_1.c) | Both games | `converttobcd` |
| [func_00197850.c](func_00197850.c) | Both games | `sceScfGetLocalTimefromRTC` |

Made by `tools/signs.py`.
