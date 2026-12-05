# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 8,385 (57.9%) | 6,106 |
| File 2 | 15,466 | 7,059 (45.6%) | 8,407 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,361 / 5,358 (81.4%) | 997 | 3,789 / 5,461 (69.4%) | 1,672 |
| game | gameplay: enemies, items, scenarios | 1,239 / 4,414 (28.1%) | 3,175 | 901 / 5,098 (17.7%) | 4,197 |
| netwk | online lobby and networking | 1,342 / 2,381 (56.4%) | 1,039 | 1,016 / 2,391 (42.5%) | 1,375 |
| nethttp | HTTPS library | 1,044 / 1,549 (67.4%) | 505 | 1,045 / 1,551 (67.4%) | 506 |
| single | offline mode | 144 / 329 (43.8%) | 185 | 121 / 347 (34.9%) | 226 |
| submain | helper code | 120 / 190 (63.2%) | 70 | 86 / 191 (45.0%) | 105 |
| demo | title and demo screens | 89 / 172 (51.7%) | 83 | 65 / 312 (20.8%) | 247 |
| netaq | network extras | 46 / 68 (67.6%) | 22 | 36 / 72 (50.0%) | 36 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 4,202 / 9,171 (45.8%) | 4,969 | 3,314 / 10,045 (33.0%) | 6,731 |
| CRI ADX and Sofdec | 2,505 / 2,892 (86.6%) | 387 | 2,133 / 2,898 (73.6%) | 765 |
| HTTPS library | 1,044 / 1,549 (67.4%) | 505 | 1,045 / 1,551 (67.4%) | 506 |
| Sony runtime libraries | 603 / 814 (74.1%) | 211 | 511 / 818 (62.5%) | 307 |
| Other | 31 / 35 (88.6%) | 4 | 56 / 111 (50.5%) | 55 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
