# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,938 (47.9%) | 7,553 |
| File 2 | 15,466 | 6,039 (39.0%) | 9,427 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,185 / 5,358 (78.1%) | 1,173 | 3,582 / 5,461 (65.6%) | 1,879 |
| game | gameplay: enemies, items, scenarios | 804 / 4,414 (18.2%) | 3,610 | 655 / 5,098 (12.8%) | 4,443 |
| netwk | online lobby and networking | 1,017 / 2,381 (42.7%) | 1,364 | 924 / 2,391 (38.6%) | 1,467 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 100 / 329 (30.4%) | 229 | 67 / 347 (19.3%) | 280 |
| submain | helper code | 81 / 190 (42.6%) | 109 | 56 / 191 (29.3%) | 135 |
| demo | title and demo screens | 48 / 172 (27.9%) | 124 | 52 / 312 (16.7%) | 260 |
| netaq | network extras | 20 / 68 (29.4%) | 48 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,175 / 9,171 (34.6%) | 5,996 | 2,743 / 10,045 (27.3%) | 7,302 |
| CRI ADX and Sofdec | 2,467 / 2,892 (85.3%) | 425 | 2,068 / 2,898 (71.4%) | 830 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 583 / 814 (71.6%) | 231 | 494 / 818 (60.4%) | 324 |
| Other | 30 / 35 (85.7%) | 5 | 51 / 111 (45.9%) | 60 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
