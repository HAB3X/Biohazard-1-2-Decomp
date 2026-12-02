# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 7,009 (48.4%) | 7,482 |
| File 2 | 15,466 | 6,059 (39.2%) | 9,407 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,205 / 5,358 (78.5%) | 1,153 | 3,593 / 5,461 (65.8%) | 1,868 |
| game | gameplay: enemies, items, scenarios | 848 / 4,414 (19.2%) | 3,566 | 663 / 5,098 (13.0%) | 4,435 |
| netwk | online lobby and networking | 1,017 / 2,381 (42.7%) | 1,364 | 924 / 2,391 (38.6%) | 1,467 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 105 / 329 (31.9%) | 224 | 68 / 347 (19.6%) | 279 |
| submain | helper code | 83 / 190 (43.7%) | 107 | 56 / 191 (29.3%) | 135 |
| demo | title and demo screens | 48 / 172 (27.9%) | 124 | 52 / 312 (16.7%) | 260 |
| netaq | network extras | 20 / 68 (29.4%) | 48 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,245 / 9,171 (35.4%) | 5,926 | 2,762 / 10,045 (27.5%) | 7,283 |
| CRI ADX and Sofdec | 2,467 / 2,892 (85.3%) | 425 | 2,068 / 2,898 (71.4%) | 830 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 583 / 814 (71.6%) | 231 | 494 / 818 (60.4%) | 324 |
| Other | 31 / 35 (88.6%) | 4 | 52 / 111 (46.8%) | 59 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
