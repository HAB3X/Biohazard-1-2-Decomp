# Biohazard 1 & 2 Decomp

Progress report for the decompilation of **Biohazard Outbreak File 1** (SLPM-65428) and **File 2** (SLPM-65692), the
Japanese PlayStation 2 releases, as of 1 December 2026.

A decompilation rewrites the game as readable C, one function at a time. A function counts as **done** when its C
rebuilds the original machine code byte for byte. Both games are built from one shared source tree: code the two
games have in common is written once and built for each.

It uses C from the [Monster Hunter 2 decomp](https://github.com/Batenkaitos-dev/mh2-decomp). The source is in this
repository; the README explains how to build it.

## Summary

| Game | Functions | Done at start | Done now | % done | Left |
|---|---|---|---|---|---|
| File 1 | 14,491 | about 1,411 | 5,889 | 40.6% | 8,602 |
| File 2 | 15,450 | 0 | 3,094 | 20.0% | 12,356 |

File 1 has about four times the finished functions it started with. File 2 had no decomp at all.
"Left" includes functions that already have draft C which isn't byte-exact yet (634 in File 1, 460 in File 2).

## By part of the program

**File 1**

| Part | What it is | Functions | Start | Now | % done | Left |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,358 | ~655 | 3,342 | 62.4% | 2,016 |
| game | gameplay: enemies, items, scenarios | 4,414 | ~609 | 648 | 14.7% | 3,766 |
| netwk | online lobby and networking | 2,381 | 0 | 1,013 | 42.5% | 1,368 |
| nethttp | web and HTTPS library | 1,549 | 0 | 680 | 43.9% | 869 |
| single | offline mode | 329 | ~71 | 88 | 26.7% | 241 |
| submain | helper code | 190 | ~59 | 65 | 34.2% | 125 |
| demo | title and demo screens | 172 | ~17 | 34 | 19.8% | 138 |
| netaq | network extras | 68 | 0 | 19 | 27.9% | 49 |
| netdnas | DNAS disc check (kept as original code) | 30 | — | — | — | — |

**File 2**

| Part | Functions | Start | Now | % done | Left |
|---|---|---|---|---|---|
| main | 5,447 | 0 | 2,152 | 39.5% | 3,295 |
| game | 5,098 | 0 | 244 | 4.8% | 4,854 |
| netwk | 2,391 | 0 | 585 | 24.5% | 1,806 |
| nethttp | 1,549 | 0 | 15 | 1.0% | 1,534 |
| single | 347 | 0 | 38 | 11.0% | 309 |
| demo | 312 | 0 | 8 | 2.6% | 304 |
| submain | 191 | 0 | 39 | 20.4% | 152 |
| netaq | 72 | 0 | 13 | 18.1% | 59 |
| netdnas, insdnas | 43 | — | — | — | kept as original code |

## By kind of code

**File 1**

| Kind | Functions | Done | % done | Left |
|---|---|---|---|---|
| Capcom's game code | 9,171 | 2,878 | 31.4% | 6,293 |
| CRI sound and video (ADX, Sofdec) | 2,892 | 1,849 | 63.9% | 1,043 |
| Web and HTTPS library | 1,549 | 680 | 43.9% | 869 |
| Sony's runtime libraries | 814 | 462 | 56.8% | 352 |
| Other | 35 | 20 | 57.1% | 15 |
| DNAS (kept as original) | 30 | — | — | — |

**File 2**

| Kind | Functions | Done | % done | Left |
|---|---|---|---|---|
| Capcom's game code | 10,041 | 1,623 | 16.2% | 8,418 |
| CRI sound and video (ADX, Sofdec) | 2,894 | 1,167 | 40.3% | 1,727 |
| Web and HTTPS library | 1,549 | 15 | 1.0% | 1,534 |
| Sony's runtime libraries | 812 | 257 | 31.7% | 555 |
| Other | 111 | 32 | 28.8% | 79 |
| DNAS (kept as original) | 43 | — | — | — |

## Where the new code came from

- **Shared code for both games.** File 1's C is built for File 2 wherever the two games have the same function, which
  is most of File 2's progress.
- **Monster Hunter 1 and 2.** Capcom built Outbreak's online and lobby code on the same base as Monster Hunter, so C
  from those decomps rebuilds hundreds of Outbreak's functions exactly. Monster Hunter's own symbol table gave many
  functions their real names.
- **Standard PS2 libraries.** Sony's runtime libraries, CRI's sound and video library and the HTTPS library are
  shared by many PS2 games, so C from other games' decomps rebuilds them exactly: about 3,000 functions per game.

## What's left

1. **Capcom's game code**: 6,293 functions in File 1 and 8,418 in File 2. Gameplay, enemies, items, rooms and
   scenarios exist only in Outbreak, so they have to be decompiled by hand. This is most of the remaining work.
2. **File 2's web library**: File 1's HTTPS library code doesn't build for File 2 yet (15 of 1,549).
3. **330 File 2-only library functions** set aside during the merge, to be brought back.
4. **163 new library matches** found by the last scan (72 for File 1, 91 for File 2), not yet ported.
5. **Near matches**: 353 functions in File 1 and 416 in File 2 almost match code in other decomps and need small fixes
   by hand.
6. **File 2's own online data layout**: File 2 borrows File 1's for now.

## The PC port

The decomp sits alongside a playable PC port of both games for macOS, Windows and Linux:
[Biohazard Outbreak PC, release 0.2.0](https://github.com/HAB3X/Biohazard-Outbreak-PC/releases/tag/v0.2.0).
The port already uses decompiled C for 17 functions in File 1 and 11 in File 2, and it will use more as the decomp
grows.
