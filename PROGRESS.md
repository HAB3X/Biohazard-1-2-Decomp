# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,499 | 153 | 10,528 (73.4%) | 3,818 |
| File 2 | 15,471 | 155 | 10,176 (66.4%) | 5,140 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,925 / 5,206 (94.6%) | 281 | 4,761 / 5,306 (89.7%) | 545 | 153 / 155 |
| game | gameplay: enemies, items, scenarios | 1,246 / 4,414 (28.2%) | 3,168 | 904 / 5,098 (17.7%) | 4,194 | 0 / 0 |
| netwk | online lobby and networking | 2,126 / 2,386 (89.1%) | 260 | 2,147 / 2,395 (89.6%) | 248 | 0 / 0 |
| nethttp | HTTPS library | 1,528 / 1,552 (98.5%) | 24 | 1,528 / 1,552 (98.5%) | 24 | 0 / 0 |
| single | offline mode | 303 / 329 (92.1%) | 26 | 314 / 348 (90.2%) | 34 | 0 / 0 |
| submain | helper code | 168 / 190 (88.4%) | 22 | 165 / 191 (86.4%) | 26 | 0 / 0 |
| demo | title and demo screens | 141 / 172 (82.0%) | 31 | 252 / 312 (80.8%) | 60 | 0 / 0 |
| netaq | network extras | 64 / 68 (94.1%) | 4 | 67 / 72 (93.1%) | 5 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 27 / 29 (93.1%) | 2 | 31 / 33 (93.9%) | 2 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 5,535 / 9,177 (60.3%) | 3,642 | 5,222 / 10,050 (52.0%) | 4,828 | 0 / 0 |
| CRI ADX and Sofdec | 2,781 / 2,892 (96.2%) | 111 | 2,762 / 2,898 (95.3%) | 136 | 0 / 0 |
| HTTPS library | 1,528 / 1,552 (98.5%) | 24 | 1,528 / 1,552 (98.5%) | 24 | 0 / 0 |
| Sony runtime libraries | 625 / 661 (94.6%) | 36 | 548 / 663 (82.7%) | 115 | 153 / 155 |
| Sony DNAS | 27 / 29 (93.1%) | 2 | 38 / 42 (90.5%) | 4 | 0 / 0 |
| Other | 32 / 35 (91.4%) | 3 | 78 / 111 (70.3%) | 33 | 0 / 0 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
