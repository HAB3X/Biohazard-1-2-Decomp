# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,646 | 156 | 14,022 (96.8%) | 468 |
| File 2 | 15,624 | 160 | 14,311 (92.5%) | 1,153 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,140 / 5,205 (98.8%) | 65 | 5,230 / 5,297 (98.7%) | 67 | 156 / 160 |
| game | gameplay: enemies, items, scenarios | 4,197 / 4,559 (92.1%) | 362 | 4,219 / 5,254 (80.3%) | 1,035 | 0 / 0 |
| netwk | online lobby and networking | 2,371 / 2,386 (99.4%) | 15 | 2,380 / 2,396 (99.3%) | 16 | 0 / 0 |
| nethttp | HTTPS library | 1,547 / 1,552 (99.7%) | 5 | 1,547 / 1,552 (99.7%) | 5 | 0 / 0 |
| single | offline mode | 325 / 329 (98.8%) | 4 | 344 / 348 (98.9%) | 4 | 0 / 0 |
| submain | helper code | 181 / 190 (95.3%) | 9 | 182 / 191 (95.3%) | 9 | 0 / 0 |
| demo | title and demo screens | 166 / 172 (96.5%) | 6 | 301 / 312 (96.5%) | 11 | 0 / 0 |
| netaq | network extras | 67 / 68 (98.5%) | 1 | 70 / 72 (97.2%) | 2 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 6 / 9 (66.7%) | 3 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 8,909 / 9,320 (95.6%) | 411 | 9,115 / 10,203 (89.3%) | 1,088 | 2 / 4 |
| CRI ADX and Sofdec | 2,860 / 2,892 (98.9%) | 32 | 2,862 / 2,895 (98.9%) | 33 | 0 / 0 |
| HTTPS library | 1,547 / 1,552 (99.7%) | 5 | 1,547 / 1,552 (99.7%) | 5 | 0 / 0 |
| Sony runtime libraries | 643 / 662 (97.1%) | 19 | 641 / 660 (97.1%) | 19 | 154 / 156 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 38 / 42 (90.5%) | 4 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 108 / 112 (96.4%) | 4 | 0 / 0 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
