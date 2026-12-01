# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,149 (42.4%) | 8,342 |
| File 2 | 15,452 | 4,899 (31.7%) | 10,553 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 3,541 / 5,358 (66.1%) | 1,817 | 2,570 / 5,447 (47.2%) | 2,877 |
| game | gameplay: enemies, items, scenarios | 696 / 4,414 (15.8%) | 3,718 | 608 / 5,098 (11.9%) | 4,490 |
| netwk | online lobby and networking | 1,013 / 2,381 (42.5%) | 1,368 | 853 / 2,391 (35.7%) | 1,538 |
| nethttp | HTTPS library | 681 / 1,549 (44.0%) | 868 | 681 / 1,551 (43.9%) | 870 |
| single | offline mode | 92 / 329 (28.0%) | 237 | 65 / 347 (18.7%) | 282 |
| submain | helper code | 71 / 190 (37.4%) | 119 | 51 / 191 (26.7%) | 140 |
| demo | title and demo screens | 36 / 172 (20.9%) | 136 | 51 / 312 (16.3%) | 261 |
| netaq | network extras | 19 / 68 (27.9%) | 49 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 2,962 / 9,171 (32.3%) | 6,209 | 2,486 / 10,041 (24.8%) | 7,555 |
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
