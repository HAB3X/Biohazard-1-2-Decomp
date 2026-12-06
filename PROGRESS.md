# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,500 | 154 | 11,011 (76.8%) | 3,335 |
| File 2 | 15,471 | 155 | 10,513 (68.6%) | 4,803 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,965 / 5,206 (95.4%) | 241 | 4,920 / 5,306 (92.7%) | 386 | 154 / 155 |
| game | gameplay: enemies, items, scenarios | 1,655 / 4,414 (37.5%) | 2,759 | 1,033 / 5,098 (20.3%) | 4,065 | 0 / 0 |
| netwk | online lobby and networking | 2,140 / 2,386 (89.7%) | 246 | 2,177 / 2,395 (90.9%) | 218 | 0 / 0 |
| nethttp | HTTPS library | 1,530 / 1,552 (98.6%) | 22 | 1,530 / 1,552 (98.6%) | 22 | 0 / 0 |
| single | offline mode | 311 / 329 (94.5%) | 18 | 321 / 348 (92.2%) | 27 | 0 / 0 |
| submain | helper code | 171 / 190 (90.0%) | 19 | 169 / 191 (88.5%) | 22 | 0 / 0 |
| demo | title and demo screens | 147 / 172 (85.5%) | 25 | 257 / 312 (82.4%) | 55 | 0 / 0 |
| netaq | network extras | 64 / 68 (94.1%) | 4 | 67 / 72 (93.1%) | 5 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 5,983 / 9,177 (65.2%) | 3,194 | 5,465 / 10,050 (54.4%) | 4,585 | 0 / 0 |
| CRI ADX and Sofdec | 2,810 / 2,892 (97.2%) | 82 | 2,791 / 2,898 (96.3%) | 107 | 0 / 0 |
| HTTPS library | 1,530 / 1,552 (98.6%) | 22 | 1,530 / 1,552 (98.6%) | 22 | 0 / 0 |
| Sony runtime libraries | 628 / 661 (95.0%) | 33 | 602 / 663 (90.8%) | 61 | 154 / 155 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 32 / 35 (91.4%) | 3 | 86 / 111 (77.5%) | 25 | 0 / 0 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
