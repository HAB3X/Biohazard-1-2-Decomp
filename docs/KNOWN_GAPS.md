# Known gaps

A known gap is a function whose original C we do not know, although we know why the plain C comes out differently.

Since 29 December 2026 none of them is left open: all ten rows rebuild the game's bytes (a function that both games
have counts once for each game). They do it with forms that nothing in the game shows, each marked with a `match:`
note, so the causes below still stand. `memmove` is the weakest: its body is the game's own assembly pasted into C.
Do not spend time on these unless the thing named under "What would close it" turns up; it would replace the forced
form with the real one. Each cause was found in one session and checked again on 24 December 2026 in another, which
first tried to match every function without reading the earlier proofs and then tried to break the proofs. That check
closed two former gaps (see the end of this page).

| Function | Games | Library | Kind of gap | What gives the bytes now |
|---|---|---|---|---|
| `memcpy` | both | newlib (C library) | built by a compiler build we do not have | two named registers and two empty `asm` lines |
| `memmove` | both | newlib (C library) | the same | the game's own assembly inside the C function |
| `mwPlyFxGetLumiPrm` | both | CRI Sofdec | the compiler's result depends on leftover memory | a `do { } while (0)` round one comparison |
| `Sofdec_latch_first_picture_offset` | both | CRI Sofdec | the same | `volatile` reads and stores |
| `_SearchEntry` (File 1), `func_001840A8` (File 2) | one each | Sony libmc2 | needs a loop statement that nothing shows | a loop that runs once |

## memcpy and memmove: a compiler build we do not have

**What it is.** The C library's two copy routines, with the PlayStation 2's 128-bit loads and stores added to
newlib's source: 32 bytes a pass while both addresses are 16-byte aligned, then 8 bytes, then single bytes. They
are in `libraries/open_source/newlib/memcpy.c` and `newlib_2.c`. The proof below is about newlib's plain text.

**The proof.** Newlib's own text (with its `int len = len0;`) compiles to the game's instructions in the game's
order with the SN Systems ee-gcc 2.95.2 and 2.95.3 builds, except for 11 words of `memcpy`, and every one of those
is a register choice: the game keeps the destination in `t0`, the two 128-bit values in `v1` and `v0`, the loop's
flag in `a0`, and copies the constant -1 from `v0` where our builds load it again. No build gives those registers:

| Compiler build | memcpy, words different | memmove |
|---|---|---|
| SN ee-gcc 2.95.2 (273a, 274), 2.95.3 (107, 114, 136) | 11 | 46 |
| Sony ee-gcc 2.96 | 20 | 61 |
| Sony ee-gcc 2.9-991111 (and -01, a) | 29 | 57 |

Flags do not help (51 flag sets at four optimisation levels on each build family), and neither do 11 ways of
writing the loops. A second sign points the same way. The PlayStation 2's processor mishandles loops of
six instructions or fewer, so each compiler pads them, each in its own way. The game leaves the byte loop's delay
slot empty and fills the 8-byte loop's. Sony's 2.9 builds leave both empty; 2.96 fills both and puts a `nop`
before the branch; the SN builds do not pad at all. None of 248 flag sets per build gives the game's pair. The
library's `memset` shows the 2.9 and 2.95 habit for the constant -1, so Sony built this C library with a compiler
of its own between 2.9 and 2.96, most likely its 2.95 line. We have no copy.

**How to test it again.** Compile a file holding newlib's `memcpy` (with `u_long128` copies in the first loop)
with each folder of `tools/compilers`, and compare the words with `asm/SLPM_654.28/main/text.s`. The Linux builds
run through `tools/try.py f1.main FILE.c --cc ee-gcc2.96`; the Windows builds run as
`tools/compilers/wibo tools/compilers/ee-gcc2.95.2-273a/bin/ee-gcc.exe -S -O2 -G0 FILE.c`.

**What would close it.** Sony's own ee-gcc 2.95 build (the one its SDK's `libc.a` was made with).

## mwPlyFxGetLumiPrm and Sofdec_latch_first_picture_offset: leftover memory in the compiler

**What it is.** Two small functions of CRI's movie player (`libraries/cri/sofdec/mwsfsfx_scan3.c` and
`libraries/cri/sofdec/sfmpv_scan5.c`). Written plainly, both are 2 words from the game (by aligned count): the same
instructions, with one load placed before or after its neighbours.

**The proof.** The C is right, and the compiler is the right one. After it has given out registers, ee-gcc 2.96
builds each load from the stack again and forgets to set one field of it (the "alias set", which says what a load
may overlap). Early in a file the field holds 0. Later, once the compiler has freed and reused memory, it holds
whatever was there before. With 0 the loads and the stores wait for each other and we get our order; with
anything else they do not, and the game's order comes out. So the same text compiles two ways, depending on where
it stands in a long file:

- the plain form of `mwPlyFxGetLumiPrm` repeated 300 times in one file gives the game's 28 words in 68 of the copies;
- `Sofdec_latch_first_picture_offset` gives the game's 66 words in 28 of 300.

Nothing in the C can choose the field's value. CRI compiled these functions inside long files with large headers.
Putting our pieces of those files back together does not bring the order back (tried for both files; `sfmpv.c`
joined from its 16 pieces, 113 functions, still gives our order), and 19 flag sets (debug formats, warnings,
profiling) change nothing. Padding a file until the match appears would be a trick, not evidence.

**How to test it again.** Write the plain form 300 times into one file under different names, compile it once with
`ee-gcc2.96 -O2 -G0`, and compare each copy with the game's function. Some copies are exact and most are not.
The compiler's own dump (`-dR`, the file ending `.sched2`) prints the field for each load.

**What would close it.** CRI's exact source file and headers, or a rule that accepts the plain form as proven.
Before working on any other CRI function whose loads and stores come out in another order, run the same test:
if some copies match, the C is right and the function is this gap.

## _SearchEntry (File 1) and func_001840A8 (File 2): a loop that nothing shows

**What it is.** The memory card library's search for a name in a directory, one cluster at a time. File 1's copy
was built with ee-gcc 2.96 and File 2's with ee-gcc 2.9. Written
plainly, they (`libraries/sony/not_identified/func_002B8260_f1.c` and `_f2.c`) are 14 and 11 words from the game.

**The proof.** The function ends with two returns after its cluster loop: 0x81019002 (reached by the loop's
`break`), then 0x81010002 (reached from inside the loop). Written plainly, the first return is followed by more
code, and the compiler then moves every early return out of the loop to that spot. The game's early returns are
still inside the loop. Both compilers leave them there only when the first return stands inside a loop statement
of its own: any loop does it (`do { } while (0)`, `for (;;)`, `while (1)`), and with it both games' copies come
out word for word. Ten plain ways of writing the two returns (a result variable, the chain's end as a `break`,
as the loop's own test, as a `do while` test, both returns inside the loop) are 14 to 58 words off in File 1 and
11 to 43 in File 2, and optimisation levels and pass switches change nothing.

So the original had a loop there. A loop that only wraps a return is what a macro would leave, but nothing shows
Sony's macro: the same library's other functions return the same error codes with plain returns and match as
plain C. A `do { } while (0)` that is not a known macro is a trick, so the two functions carry a `match:` note that says
so.

**How to test it again.** Take the loop that runs once out of either file and run `python3 -I tools/try.py f1.main
libraries/sony/not_identified/func_002B8260_f1.c _SearchEntry` (or `f2.main`, `func_002B8260_f2.c` and
`func_001840A8`): it shows how far the plain form is. File 1 needs the loop round the whole search, File 2 only round
`return 0x81019002;`.

**What would close it.** Sony's source or headers for libmc2 showing the macro, another game's copy of the library
with debug information, or a rule that accepts a form two compilers agree on.

## Closed gaps, and what closed them

Two functions stood on this page's first list and are finished now. Both proofs were sound about the cause and
wrong about the cure, and the way out is worth knowing.

- `parsei` (Sony's HTTP library, both games). The cause was proven: the compiler gives saved registers to the
  busiest variable first, and the plain text made `q` busier than `p`. The earlier check concluded that only a
  hidden loop could make `p` busier. A second pointer does it too: the eight digits of `nc` are read through a
  local of their own, which shortens `p`'s life. **If two variables come out in each other's registers with ee-gcc
  2.9, try giving part of one variable's work to another local.**
- `build_extra_item_lists` (File 2). The game keeps one store in a block at the function's end. That was known to
  come from a loop round the store, and was taken to be a loop of one pass, which nothing in the game suggests. Any
  count gives the same code: the compiler lifts a store that does not change out of the loop and drops the empty
  loop. So the original was an ordinary counted loop whose pointer never moved (the game has another,
  `DrawCb_Reset`). **When MWCC leaves a lone statement in a block at the end of a function, look for a loop whose
  body is the same on every pass.**
