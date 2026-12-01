# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,177 (42.6%) | 8,314 |
| File 2 | 15,452 | 4,919 (31.8%) | 10,533 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 3,557 / 5,358 (66.4%) | 1,801 | 2,585 / 5,447 (47.5%) | 2,862 |
| game | gameplay: enemies, items, scenarios | 706 / 4,414 (16.0%) | 3,708 | 613 / 5,098 (12.0%) | 4,485 |
| netwk | online lobby and networking | 1,013 / 2,381 (42.5%) | 1,368 | 853 / 2,391 (35.7%) | 1,538 |
| nethttp | HTTPS library | 681 / 1,549 (44.0%) | 868 | 681 / 1,551 (43.9%) | 870 |
| single | offline mode | 93 / 329 (28.3%) | 236 | 65 / 347 (18.7%) | 282 |
| submain | helper code | 71 / 190 (37.4%) | 119 | 51 / 191 (26.7%) | 140 |
| demo | title and demo screens | 37 / 172 (21.5%) | 135 | 51 / 312 (16.3%) | 261 |
| netaq | network extras | 19 / 68 (27.9%) | 49 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 2,990 / 9,171 (32.6%) | 6,181 | 2,506 / 10,041 (25.0%) | 7,535 |
| CRI ADX and Sofdec | 2,006 / 2,892 (69.4%) | 886 | 1,360 / 2,894 (47.0%) | 1,534 |
| HTTPS library | 681 / 1,549 (44.0%) | 868 | 681 / 1,551 (43.9%) | 870 |
| Sony runtime libraries | 479 / 814 (58.8%) | 335 | 334 / 812 (41.1%) | 478 |
| Other | 21 / 35 (60.0%) | 14 | 38 / 111 (34.2%) | 73 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
