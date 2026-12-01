# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,289 (43.4%) | 8,202 |
| File 2 | 15,466 | 5,375 (34.8%) | 10,091 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 3,666 / 5,358 (68.4%) | 1,692 | 2,969 / 5,461 (54.4%) | 2,492 |
| game | gameplay: enemies, items, scenarios | 706 / 4,414 (16.0%) | 3,708 | 615 / 5,098 (12.1%) | 4,483 |
| netwk | online lobby and networking | 1,014 / 2,381 (42.6%) | 1,367 | 921 / 2,391 (38.5%) | 1,470 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 93 / 329 (28.3%) | 236 | 65 / 347 (18.7%) | 282 |
| submain | helper code | 71 / 190 (37.4%) | 119 | 51 / 191 (26.7%) | 140 |
| demo | title and demo screens | 37 / 172 (21.5%) | 135 | 51 / 312 (16.3%) | 261 |
| netaq | network extras | 19 / 68 (27.9%) | 49 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,010 / 9,171 (32.8%) | 6,161 | 2,667 / 10,045 (26.6%) | 7,378 |
| CRI ADX and Sofdec | 2,036 / 2,892 (70.4%) | 856 | 1,545 / 2,898 (53.3%) | 1,353 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 539 / 814 (66.2%) | 275 | 438 / 818 (53.5%) | 380 |
| Other | 21 / 35 (60.0%) | 14 | 42 / 111 (37.8%) | 69 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
