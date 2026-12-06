# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,499 | 10,253 (70.7%) | 4,246 |
| File 2 | 15,470 | 9,562 (61.8%) | 5,908 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,800 / 5,359 (89.6%) | 559 | 4,537 / 5,461 (83.1%) | 924 |
| game | gameplay: enemies, items, scenarios | 1,246 / 4,414 (28.2%) | 3,168 | 904 / 5,098 (17.7%) | 4,194 |
| netwk | online lobby and networking | 2,047 / 2,386 (85.8%) | 339 | 1,885 / 2,395 (78.7%) | 510 |
| nethttp | HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| single | offline mode | 297 / 329 (90.3%) | 32 | 291 / 347 (83.9%) | 56 |
| submain | helper code | 162 / 190 (85.3%) | 28 | 152 / 191 (79.6%) | 39 |
| demo | title and demo screens | 130 / 172 (75.6%) | 42 | 224 / 312 (71.8%) | 88 |
| netaq | network extras | 61 / 68 (89.7%) | 7 | 57 / 72 (79.2%) | 15 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 5,418 / 9,177 (59.0%) | 3,759 | 4,860 / 10,049 (48.4%) | 5,189 |
| CRI ADX and Sofdec | 2,668 / 2,892 (92.3%) | 224 | 2,569 / 2,898 (88.6%) | 329 |
| HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| Sony runtime libraries | 625 / 814 (76.8%) | 189 | 544 / 818 (66.5%) | 274 |
| Other | 32 / 35 (91.4%) | 3 | 77 / 111 (69.4%) | 34 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
