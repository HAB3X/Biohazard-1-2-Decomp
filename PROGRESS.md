# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,500 | 153 | 10,365 (72.2%) | 3,982 |
| File 2 | 15,472 | 155 | 10,000 (65.3%) | 5,317 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,829 / 5,206 (92.8%) | 377 | 4,668 / 5,306 (88.0%) | 638 | 153 / 155 |
| game | gameplay: enemies, items, scenarios | 1,246 / 4,414 (28.2%) | 3,168 | 904 / 5,098 (17.7%) | 4,194 | 0 / 0 |
| netwk | online lobby and networking | 2,085 / 2,386 (87.4%) | 301 | 2,100 / 2,395 (87.7%) | 295 | 0 / 0 |
| nethttp | HTTPS library | 1,528 / 1,552 (98.5%) | 24 | 1,528 / 1,552 (98.5%) | 24 | 0 / 0 |
| single | offline mode | 302 / 329 (91.8%) | 27 | 307 / 348 (88.2%) | 41 | 0 / 0 |
| submain | helper code | 167 / 190 (87.9%) | 23 | 164 / 191 (85.9%) | 27 | 0 / 0 |
| demo | title and demo screens | 132 / 172 (76.7%) | 40 | 248 / 312 (79.5%) | 64 | 0 / 0 |
| netaq | network extras | 62 / 68 (91.2%) | 6 | 65 / 72 (90.3%) | 7 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 14 / 30 (46.7%) | 16 | 14 / 34 (41.2%) | 20 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 2 / 9 (22.2%) | 7 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 5,474 / 9,177 (59.6%) | 3,703 | 5,154 / 10,050 (51.3%) | 4,896 | 0 / 0 |
| CRI ADX and Sofdec | 2,692 / 2,892 (93.1%) | 200 | 2,678 / 2,898 (92.4%) | 220 | 0 / 0 |
| HTTPS library | 1,528 / 1,552 (98.5%) | 24 | 1,528 / 1,552 (98.5%) | 24 | 0 / 0 |
| Sony runtime libraries | 625 / 661 (94.6%) | 36 | 548 / 663 (82.7%) | 115 | 153 / 155 |
| Sony DNAS | 14 / 30 (46.7%) | 16 | 16 / 43 (37.2%) | 27 | 0 / 0 |
| Other | 32 / 35 (91.4%) | 3 | 76 / 111 (68.5%) | 35 | 0 / 0 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
