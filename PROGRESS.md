# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,430 (44.4%) | 8,061 |
| File 2 | 15,466 | 5,490 (35.5%) | 9,976 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 3,741 / 5,358 (69.8%) | 1,617 | 3,059 / 5,461 (56.0%) | 2,402 |
| game | gameplay: enemies, items, scenarios | 756 / 4,414 (17.1%) | 3,658 | 634 / 5,098 (12.4%) | 4,464 |
| netwk | online lobby and networking | 1,017 / 2,381 (42.7%) | 1,364 | 924 / 2,391 (38.6%) | 1,467 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 95 / 329 (28.9%) | 234 | 65 / 347 (18.7%) | 282 |
| submain | helper code | 76 / 190 (40.0%) | 114 | 54 / 191 (28.3%) | 137 |
| demo | title and demo screens | 42 / 172 (24.4%) | 130 | 51 / 312 (16.3%) | 261 |
| netaq | network extras | 20 / 68 (29.4%) | 48 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,092 / 9,171 (33.7%) | 6,079 | 2,706 / 10,045 (26.9%) | 7,339 |
| CRI ADX and Sofdec | 2,044 / 2,892 (70.7%) | 848 | 1,558 / 2,898 (53.8%) | 1,340 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 582 / 814 (71.5%) | 232 | 493 / 818 (60.3%) | 325 |
| Other | 29 / 35 (82.9%) | 6 | 50 / 111 (45.0%) | 61 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
