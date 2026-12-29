# Known gaps

These functions rebuild the game's bytes only through a form that nothing in the game supports. Each has a `match:`
note. The cause is known, so skip them unless you have what the last column names.

| Function | Games | File | Forced form | What would close it |
|---|---|---|---|---|
| `memcpy` | both | `libraries/open_source/newlib/memcpy.c` | two named registers, two empty `asm` lines | Sony's ee-gcc 2.95 build |
| `memmove` | both | `libraries/open_source/newlib/newlib_2.c` | pasted assembly | the same |
| `mwPlyFxGetLumiPrm` | both | `libraries/cri/sofdec/mwsfsfx_scan3.c` | `do { } while (0)` around a comparison | CRI's source file and headers |
| `Sofdec_latch_first_picture_offset` | both | `libraries/cri/sofdec/sfmpv_scan5.c` | `volatile` reads and stores | the same |
| `_SearchEntry` | File 1 | `libraries/sony/not_identified/func_002B8260_f1.c` | a loop that runs once | Sony's libmc2 source, or a copy with debug data |
| `_SearchEntry` (`func_001840A8`) | File 2 | `libraries/sony/not_identified/func_002B8260_f2.c` | the same | the same |

## memcpy and memmove

Newlib's text with 128-bit copies in the first loop gives the game's instructions in order, but other registers:

| Compiler | `memcpy`, words different | `memmove`, words different |
|---|---|---|
| SN ee-gcc 2.95.2 (273a, 274), 2.95.3 (107, 114, 136) | 11 | 46 |
| Sony ee-gcc 2.96 | 20 | 61 |
| Sony ee-gcc 2.9-991111 (and -01, a) | 29 | 57 |

The game keeps the destination in `t0`, the 128-bit values in `v1` and `v0` and the loop flag in `a0`, and copies the
constant -1 from `v0`. 51 flag sets at four optimisation levels and 11 ways of writing the loops don't give that.

Each compiler also pads short loops its own way for the EE's loop bug. The game leaves the byte loop's delay slot empty
and fills the 8-byte loop's. 2.9 leaves both empty, 2.96 fills both, the SN builds don't pad. So Sony built its C
library with a compiler between 2.9 and 2.96.

To test: `python -I tools/try.py f1.main FILE.c --cc ee-gcc2.96`. The SN builds are Windows programs:
`tools/compilers/wibo tools/compilers/ee-gcc2.95.2-273a/bin/ee-gcc.exe -S -O2 -G0 FILE.c`.

## mwPlyFxGetLumiPrm and Sofdec_latch_first_picture_offset

The plain C is 2 words off: one load is in another place. After register allocation, ee-gcc 2.96 rebuilds loads from
the stack and doesn't set their alias set. Early in a file the field is 0, and later it holds leftover memory. So the
result depends on where the function is in the file:

- `mwPlyFxGetLumiPrm` repeated 300 times in one file matches in 68 copies.
- `Sofdec_latch_first_picture_offset` matches in 28 of 300.

Joining the pieces of `sfmpv.c` and trying 19 flag sets didn't change it.

Run the same test on any CRI function whose loads and stores are in another order: write it 300 times under different
names, compile once with `ee-gcc2.96 -O2 -G0` and compare each copy. If some match, the C is right. The compiler's
`-dR` dump (`.sched2`) prints the alias set of each load.

## _SearchEntry

The function ends with `return 0x81019002`, reached by `break`, then `return 0x81010002`, reached from inside the loop.
In plain C the compiler moves the early returns out of the loop: 14 words off in File 1 (ee-gcc 2.96), 11 in File 2
(ee-gcc 2.9). With a loop statement around the first return both versions match, and any loop does it. Ten plain ways of
writing the returns don't. It looks like a macro, but the library's other functions show none.

To test, take the loop out and run:

```sh
python -I tools/try.py f1.main libraries/sony/not_identified/func_002B8260_f1.c _SearchEntry
```

File 1 needs the loop around the whole search, File 2 only around `return 0x81019002;`.
