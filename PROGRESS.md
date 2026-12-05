# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,498 | 9,857 (68.0%) | 4,641 |
| File 2 | 15,470 | 8,939 (57.8%) | 6,531 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,600 / 5,358 (85.9%) | 758 | 4,288 / 5,461 (78.5%) | 1,173 |
| game | gameplay: enemies, items, scenarios | 1,243 / 4,414 (28.2%) | 3,171 | 903 / 5,098 (17.7%) | 4,195 |
| netwk | online lobby and networking | 1,933 / 2,386 (81.0%) | 453 | 1,649 / 2,395 (68.9%) | 746 |
| nethttp | HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| single | offline mode | 266 / 329 (80.9%) | 63 | 249 / 347 (71.8%) | 98 |
| submain | helper code | 139 / 190 (73.2%) | 51 | 126 / 191 (66.0%) | 65 |
| demo | title and demo screens | 105 / 172 (61.0%) | 67 | 156 / 312 (50.0%) | 156 |
| netaq | network extras | 61 / 68 (89.7%) | 7 | 56 / 72 (77.8%) | 16 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 5,063 / 9,176 (55.2%) | 4,113 | 4,293 / 10,049 (42.7%) | 5,756 |
| CRI ADX and Sofdec | 2,635 / 2,892 (91.1%) | 257 | 2,537 / 2,898 (87.5%) | 361 |
| HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| Sony runtime libraries | 618 / 814 (75.9%) | 196 | 535 / 818 (65.4%) | 283 |
| Other | 31 / 35 (88.6%) | 4 | 62 / 111 (55.9%) | 49 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
