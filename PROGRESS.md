# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,645 | 154 | 12,499 (86.3%) | 1,992 |
| File 2 | 15,588 | 155 | 11,820 (76.6%) | 3,613 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,978 / 5,206 (95.6%) | 228 | 4,935 / 5,306 (93.0%) | 371 | 154 / 155 |
| game | gameplay: enemies, items, scenarios | 3,113 / 4,559 (68.3%) | 1,446 | 2,303 / 5,215 (44.2%) | 2,912 | 0 / 0 |
| netwk | online lobby and networking | 2,147 / 2,386 (90.0%) | 239 | 2,185 / 2,395 (91.2%) | 210 | 0 / 0 |
| nethttp | HTTPS library | 1,532 / 1,552 (98.7%) | 20 | 1,532 / 1,552 (98.7%) | 20 | 0 / 0 |
| single | offline mode | 316 / 329 (96.0%) | 13 | 326 / 348 (93.7%) | 22 | 0 / 0 |
| submain | helper code | 173 / 190 (91.1%) | 17 | 171 / 191 (89.5%) | 20 | 0 / 0 |
| demo | title and demo screens | 147 / 172 (85.5%) | 25 | 262 / 312 (84.0%) | 50 | 0 / 0 |
| netaq | network extras | 65 / 68 (95.6%) | 3 | 67 / 72 (93.1%) | 5 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 7,460 / 9,322 (80.0%) | 1,862 | 6,760 / 10,167 (66.5%) | 3,407 | 0 / 0 |
| CRI ADX and Sofdec | 2,819 / 2,892 (97.5%) | 73 | 2,800 / 2,898 (96.6%) | 98 | 0 / 0 |
| HTTPS library | 1,532 / 1,552 (98.7%) | 20 | 1,532 / 1,552 (98.7%) | 20 | 0 / 0 |
| Sony runtime libraries | 628 / 661 (95.0%) | 33 | 602 / 663 (90.8%) | 61 | 154 / 155 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 32 / 35 (91.4%) | 3 | 87 / 111 (78.4%) | 24 | 0 / 0 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
