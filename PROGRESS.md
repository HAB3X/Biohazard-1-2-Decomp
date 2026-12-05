# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,499 | 10,078 (69.5%) | 4,421 |
| File 2 | 15,470 | 9,333 (60.3%) | 6,137 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,731 / 5,359 (88.3%) | 628 | 4,388 / 5,461 (80.4%) | 1,073 |
| game | gameplay: enemies, items, scenarios | 1,243 / 4,414 (28.2%) | 3,171 | 903 / 5,098 (17.7%) | 4,195 |
| netwk | online lobby and networking | 2,010 / 2,386 (84.2%) | 376 | 1,856 / 2,395 (77.5%) | 539 |
| nethttp | HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| single | offline mode | 279 / 329 (84.8%) | 50 | 280 / 347 (80.7%) | 67 |
| submain | helper code | 139 / 190 (73.2%) | 51 | 136 / 191 (71.2%) | 55 |
| demo | title and demo screens | 105 / 172 (61.0%) | 67 | 201 / 312 (64.4%) | 111 |
| netaq | network extras | 61 / 68 (89.7%) | 7 | 57 / 72 (79.2%) | 15 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 5,283 / 9,177 (57.6%) | 3,894 | 4,679 / 10,049 (46.6%) | 5,370 |
| CRI ADX and Sofdec | 2,635 / 2,892 (91.1%) | 257 | 2,542 / 2,898 (87.7%) | 356 |
| HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| Sony runtime libraries | 618 / 814 (75.9%) | 196 | 537 / 818 (65.6%) | 281 |
| Other | 32 / 35 (91.4%) | 3 | 63 / 111 (56.8%) | 48 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
