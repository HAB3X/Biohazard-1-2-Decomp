# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,499 | 9,972 (68.8%) | 4,527 |
| File 2 | 15,470 | 9,233 (59.7%) | 6,237 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,684 / 5,359 (87.4%) | 675 | 4,347 / 5,461 (79.6%) | 1,114 |
| game | gameplay: enemies, items, scenarios | 1,243 / 4,414 (28.2%) | 3,171 | 903 / 5,098 (17.7%) | 4,195 |
| netwk | online lobby and networking | 1,964 / 2,386 (82.3%) | 422 | 1,834 / 2,395 (76.6%) | 561 |
| nethttp | HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| single | offline mode | 266 / 329 (80.9%) | 63 | 257 / 347 (74.1%) | 90 |
| submain | helper code | 139 / 190 (73.2%) | 51 | 134 / 191 (70.2%) | 57 |
| demo | title and demo screens | 105 / 172 (61.0%) | 67 | 190 / 312 (60.9%) | 122 |
| netaq | network extras | 61 / 68 (89.7%) | 7 | 56 / 72 (77.8%) | 16 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 5,177 / 9,177 (56.4%) | 4,000 | 4,579 / 10,049 (45.6%) | 5,470 |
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
