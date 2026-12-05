# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,498 | 9,489 (65.5%) | 5,009 |
| File 2 | 15,470 | 8,183 (52.9%) | 7,287 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,408 / 5,358 (82.3%) | 950 | 3,945 / 5,461 (72.2%) | 1,516 |
| game | gameplay: enemies, items, scenarios | 1,239 / 4,414 (28.1%) | 3,175 | 901 / 5,098 (17.7%) | 4,197 |
| netwk | online lobby and networking | 1,830 / 2,386 (76.7%) | 556 | 1,313 / 2,395 (54.8%) | 1,082 |
| nethttp | HTTPS library | 1,454 / 1,551 (93.7%) | 97 | 1,454 / 1,551 (93.7%) | 97 |
| single | offline mode | 266 / 329 (80.9%) | 63 | 249 / 347 (71.8%) | 98 |
| submain | helper code | 139 / 190 (73.2%) | 51 | 126 / 191 (66.0%) | 65 |
| demo | title and demo screens | 105 / 172 (61.0%) | 67 | 156 / 312 (50.0%) | 156 |
| netaq | network extras | 48 / 68 (70.6%) | 20 | 37 / 72 (51.4%) | 35 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 4,856 / 9,176 (52.9%) | 4,320 | 3,877 / 10,049 (38.6%) | 6,172 |
| CRI ADX and Sofdec | 2,538 / 2,892 (87.8%) | 354 | 2,274 / 2,898 (78.5%) | 624 |
| HTTPS library | 1,454 / 1,551 (93.7%) | 97 | 1,454 / 1,551 (93.7%) | 97 |
| Sony runtime libraries | 610 / 814 (74.9%) | 204 | 518 / 818 (63.3%) | 300 |
| Other | 31 / 35 (88.6%) | 4 | 58 / 111 (52.3%) | 53 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
