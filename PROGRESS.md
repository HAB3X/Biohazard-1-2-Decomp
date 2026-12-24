# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,646 | 156 | 14,059 (97.0%) | 431 |
| File 2 | 15,624 | 160 | 14,352 (92.8%) | 1,112 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,159 / 5,205 (99.1%) | 46 | 5,250 / 5,297 (99.1%) | 47 | 156 / 160 |
| game | gameplay: enemies, items, scenarios | 4,197 / 4,559 (92.1%) | 362 | 4,219 / 5,254 (80.3%) | 1,035 | 0 / 0 |
| netwk | online lobby and networking | 2,381 / 2,386 (99.8%) | 5 | 2,390 / 2,396 (99.7%) | 6 | 0 / 0 |
| nethttp | HTTPS library | 1,549 / 1,552 (99.8%) | 3 | 1,549 / 1,552 (99.8%) | 3 | 0 / 0 |
| single | offline mode | 326 / 329 (99.1%) | 3 | 345 / 348 (99.1%) | 3 | 0 / 0 |
| submain | helper code | 183 / 190 (96.3%) | 7 | 183 / 191 (95.8%) | 8 | 0 / 0 |
| demo | title and demo screens | 169 / 172 (98.3%) | 3 | 305 / 312 (97.8%) | 7 | 0 / 0 |
| netaq | network extras | 67 / 68 (98.5%) | 1 | 71 / 72 (98.6%) | 1 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 8 / 9 (88.9%) | 1 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 8,935 / 9,320 (95.9%) | 385 | 9,140 / 10,203 (89.6%) | 1,063 | 2 / 4 |
| CRI ADX and Sofdec | 2,869 / 2,892 (99.2%) | 23 | 2,871 / 2,895 (99.2%) | 24 | 0 / 0 |
| HTTPS library | 1,549 / 1,552 (99.8%) | 3 | 1,549 / 1,552 (99.8%) | 3 | 0 / 0 |
| Sony runtime libraries | 643 / 662 (97.1%) | 19 | 641 / 660 (97.1%) | 19 | 154 / 156 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 40 / 42 (95.2%) | 2 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 111 / 112 (99.1%) | 1 | 0 / 0 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
