# Decompiling

Set up and build first: [README](../README.md#start-here). Every line of the build must say `OK`.

The Japanese function lists are finished, so `tools/todo.py` prints 0. What is left:

- functions of the USA and Europe discs, below
- DNAS: `NETDNAS` and File 2's `INSDNAS`. The code is obfuscated and mostly not split into functions, so the lists do
  not show it.
- functions that match only through a trick. Look for `match:` comments and [KNOWN_GAPS.md](KNOWN_GAPS.md).

Open an issue that names the function before you start.

## USA and Europe

| Disc | Folder in `orig/` |
|---|---|
| File 1, USA 1.01 | `SLUS_207.65_v1.01` |
| File 1, USA 2.00 | `SLUS_207.65_v2.00` |
| File 1, Europe | `SLES_515.89` |
| File 2, USA | `SLUS_209.84` |
| File 2, Europe | `SLES_533.19` |

Put the disc's program files there; `config/bytematch.json` lists them with their SHA-1. You need both Japanese discs
too, because the tools compare against the Japanese build.

```sh
python -I tools/bytematch.py build                       # Japanese build with its records
python -I tools/bytematch.py stage
python -I tools/us_gameplay.py SLUS_209.84               # GAME.BIN
python -I tools/region_objects.py SLUS_209.84            # the other programs
python -I tools/region_only.py SLUS_209.84 --diff        # functions only that disc has
python -I tools/region_progress.py --stage-us            # or --stage-pal; needs every disc of the region
```

The last command writes `config/progress/<disc>.functions.csv`. Its rows with the status `original` are the functions
without a match outside `GAME.BIN`. The functions that match in `GAME.BIN` are in `config/progress/<disc>.csv`.
[BYTEMATCH.md](BYTEMATCH.md) says what counts as a match.

- A function that also exists in Japan: edit the shared C and put the difference under `#ifdef VERSION_F1_US`,
  `VERSION_F1_PAL`, `VERSION_F2_US` or `VERSION_F2_PAL` ([VERSIONS.md](VERSIONS.md)). The Japanese programs must still
  say `OK`.
- A function with no Japanese counterpart: put it in [regional/](../regional/README.md) and add its row to
  `config/regional/<disc>.csv`:

  ```
  netwk,0x5866D0,cnLBS_Get_PlazaCount,regional/online/lobby_backend.c
  ```

  `region_only.py <disc> --diff` prints the instructions that differ.

## Japanese functions

Compare one function without a full build:

```sh
python -I tools/try.py f1.game src/game/enemies/giant_moth/moth_f1.c Moth_DieInAir -v
```

`OK` is a match, `XX` is not, `draft` is code under `#ifdef NON_MATCHING`. `-v` prints both sides and marks different
words with `<`. `--cc` and `--flags` try another compiler. Addresses are masked, so only the full build proves a match.

If the function doesn't match, check argument and local types, then declaration order, loop shape and conditions.
[MATCHING_HABITS.md](MATCHING_HABITS.md) lists compiler habits by symptom.

Unfinished C goes under a guard, and the build uses the original:

```c
#ifdef NON_MATCHING /* 9 words differ: the original keeps t in a saved register */
```

## Finding existing C

- `python -I tools/draft.py f1.game Moth_DieInAir` prints an m2c draft. Clone
  [m2c](https://github.com/matt-kempster/m2c) next to this project.
- `python -I tools/xmatch.py game --list` pairs File 2 functions with identical File 1 ones.
- `python -I tools/donors.py --function NAME` ranks similar functions in this project and in other Capcom decomps:
  mh2-decomp (CC0), mh1-xbox (MIT), dmc3-decomp (CC0), god-hand-decomp (MIT) and recvx-decomp (MIT). Clone them next to
  this project. Name the donor and its licence on a `src:` line.
- `python -I tools/capcom_debug.py` proposes names and structs from Capcom prototypes with debug data.
- `python -I tools/struct_import.py --struct NAME` proposes members from the Monster Hunter structs. Needs clang.

## Names and declarations

Names go in the symbol list, `config/<ELF>/*symbol_addrs.txt`, with evidence or the word `guess`:

```
// src: BEHAVIOUR script op 0x00 and the unused ops (table gScriptOpHandlers): only returns 0
Scr_Nop = 0x0065AE90; // type:func
Moth_GlideToSentPose = 0x005CA710; // type:func guess
```

If you can't tell what a function does, keep `func_XXXXXXXX`. Declarations go in a header, not in the .c file. Add
members to the shared struct instead of reading by offset. [STYLE.md](STYLE.md) has the rest.

## Before you commit

```sh
python -I tools/build.py f1 f2                # 19 lines, all OK
python3 -I tools/ratchet.py --add FUNCTION    # only if a new function uses unnamed fields or data
python3 -I tools/signs.py                     # only if you added, moved or renamed files
python3 -I tools/checks.py
```

## Other cases

- A file with its own compiler starts with `// cc: mwcps2-3.0b52-030722 -O3`. `try.py` and the build both read it.
- A shared function that one game replaces: add it to that game's `config/<ELF>/<program>.shared_skip.txt` with the
  reason after `#`, then run `python3 -I tools/skipped.py --mark`.
- Hardware access uses `HW_REG32` and `HW_REG64` (`include/ps2mem.h`), interrupt handler endings `SYNC_EI()`
  (`include/system.h`) and quadword clears `U128_ZERO`, so the C also builds on PC.
- Data with a value (`u8 D_006FC630[16] = {...};`) is linked at the address in its symbol list. Zero-initialised data
  (`.bss`, `.sbss`) can't be linked; the build stops and says so.
- `tools/mwo_sections.py` names a switch table after its function, and the build links it at the original address.
- decomp.me works with the PS2 platform and the compiler in `config/versions.json`.
- Small helpers are in [tools/dev/](../tools/dev/README.md).
