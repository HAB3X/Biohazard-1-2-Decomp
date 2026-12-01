# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,241 (43.1%) | 8,250 |
| File 2 | 15,452 | 5,023 (32.5%) | 10,429 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 3,619 / 5,358 (67.5%) | 1,739 | 2,674 / 5,447 (49.1%) | 2,773 |
| game | gameplay: enemies, items, scenarios | 706 / 4,414 (16.0%) | 3,708 | 613 / 5,098 (12.0%) | 4,485 |
| netwk | online lobby and networking | 1,013 / 2,381 (42.5%) | 1,368 | 866 / 2,391 (36.2%) | 1,525 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 93 / 329 (28.3%) | 236 | 65 / 347 (18.7%) | 282 |
| submain | helper code | 71 / 190 (37.4%) | 119 | 51 / 191 (26.7%) | 140 |
| demo | title and demo screens | 37 / 172 (21.5%) | 135 | 51 / 312 (16.3%) | 261 |
| netaq | network extras | 19 / 68 (27.9%) | 49 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 2,991 / 9,171 (32.6%) | 6,180 | 2,524 / 10,041 (25.1%) | 7,517 |
| CRI ADX and Sofdec | 2,034 / 2,892 (70.3%) | 858 | 1,391 / 2,894 (48.1%) | 1,503 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 512 / 814 (62.9%) | 302 | 387 / 812 (47.7%) | 425 |
| Other | 21 / 35 (60.0%) | 14 | 38 / 111 (34.2%) | 73 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
