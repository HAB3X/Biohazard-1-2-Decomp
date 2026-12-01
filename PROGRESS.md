# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet (634 in File 1, 460 in File 2). DNAS, the online disc check, is
kept as original code by design.

| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 5,889 (40.6%) | 8,602 |
| File 2 | 15,450 | 3,094 (20.0%) | 12,356 |

## By part of the program

**File 1**

| Part | Contents | Functions | Matching | Left |
|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,358 | 3,342 (62.4%) | 2,016 |
| game | gameplay: enemies, items, scenarios | 4,414 | 648 (14.7%) | 3,766 |
| netwk | online lobby and networking | 2,381 | 1,013 (42.5%) | 1,368 |
| nethttp | HTTPS library | 1,549 | 680 (43.9%) | 869 |
| single | offline mode | 329 | 88 (26.7%) | 241 |
| submain | helper code | 190 | 65 (34.2%) | 125 |
| demo | title and demo screens | 172 | 34 (19.8%) | 138 |
| netaq | network extras | 68 | 19 (27.9%) | 49 |
| netdnas | DNAS | 30 | original code | — |

**File 2**

| Part | Functions | Matching | Left |
|---|---|---|---|
| main | 5,447 | 2,152 (39.5%) | 3,295 |
| game | 5,098 | 244 (4.8%) | 4,854 |
| netwk | 2,391 | 585 (24.5%) | 1,806 |
| nethttp | 1,549 | 15 (1.0%) | 1,534 |
| single | 347 | 38 (11.0%) | 309 |
| demo | 312 | 8 (2.6%) | 304 |
| submain | 191 | 39 (20.4%) | 152 |
| netaq | 72 | 13 (18.1%) | 59 |
| netdnas, insdnas | 43 | original code | — |

## By kind of code

| Kind | File 1 | File 1 left | File 2 | File 2 left |
|---|---|---|---|---|
| Capcom game code | 2,878 / 9,171 (31.4%) | 6,293 | 1,623 / 10,041 (16.2%) | 8,418 |
| CRI ADX and Sofdec | 1,849 / 2,892 (63.9%) | 1,043 | 1,167 / 2,894 (40.3%) | 1,727 |
| HTTPS library | 680 / 1,549 (43.9%) | 869 | 15 / 1,549 (1.0%) | 1,534 |
| Sony runtime libraries | 462 / 814 (56.8%) | 352 | 257 / 812 (31.7%) | 555 |
| Other | 20 / 35 | 15 | 32 / 111 | 79 |

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. File 2's HTTPS library (15 of 1,549 matching).
3. 330 File 2-only library functions, held back for now.
4. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
5. Near matches needing small fixes: 353 in File 1, 416 in File 2.
6. File 2's own online data layout (it uses File 1's for now).
