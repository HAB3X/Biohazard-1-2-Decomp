# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,149 (42.4%) | 8,342 |
| File 2 | 15,452 | 4,067 (26.3%) | 11,385 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 3,541 / 5,358 (66.1%) | 1,817 | 2,442 / 5,447 (44.8%) | 3,005 |
| game | gameplay: enemies, items, scenarios | 696 / 4,414 (15.8%) | 3,718 | 257 / 5,098 (5.0%) | 4,841 |
| netwk | online lobby and networking | 1,013 / 2,381 (42.5%) | 1,368 | 585 / 2,391 (24.5%) | 1,806 |
| nethttp | HTTPS library | 681 / 1,549 (44.0%) | 868 | 681 / 1,551 (43.9%) | 870 |
| single | offline mode | 92 / 329 (28.0%) | 237 | 40 / 347 (11.5%) | 307 |
| submain | helper code | 71 / 190 (37.4%) | 119 | 41 / 191 (21.5%) | 150 |
| demo | title and demo screens | 36 / 172 (20.9%) | 136 | 8 / 312 (2.6%) | 304 |
| netaq | network extras | 19 / 68 (27.9%) | 49 | 13 / 72 (18.1%) | 59 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 2,962 / 9,171 (32.3%) | 6,209 | 1,654 / 10,041 (16.5%) | 8,387 |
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
