# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,499 | 10,234 (70.6%) | 4,265 |
| File 2 | 15,470 | 9,499 (61.4%) | 5,971 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,793 / 5,359 (89.4%) | 566 | 4,494 / 5,461 (82.3%) | 967 |
| game | gameplay: enemies, items, scenarios | 1,243 / 4,414 (28.2%) | 3,171 | 903 / 5,098 (17.7%) | 4,195 |
| netwk | online lobby and networking | 2,047 / 2,386 (85.8%) | 339 | 1,885 / 2,395 (78.7%) | 510 |
| nethttp | HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| single | offline mode | 297 / 329 (90.3%) | 32 | 291 / 347 (83.9%) | 56 |
| submain | helper code | 155 / 190 (81.6%) | 35 | 145 / 191 (75.9%) | 46 |
| demo | title and demo screens | 128 / 172 (74.4%) | 44 | 212 / 312 (67.9%) | 100 |
| netaq | network extras | 61 / 68 (89.7%) | 7 | 57 / 72 (79.2%) | 15 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 5,403 / 9,177 (58.9%) | 3,774 | 4,806 / 10,049 (47.8%) | 5,243 |
| CRI ADX and Sofdec | 2,664 / 2,892 (92.1%) | 228 | 2,565 / 2,898 (88.5%) | 333 |
| HTTPS library | 1,510 / 1,551 (97.4%) | 41 | 1,510 / 1,551 (97.4%) | 41 |
| Sony runtime libraries | 625 / 814 (76.8%) | 189 | 544 / 818 (66.5%) | 274 |
| Other | 32 / 35 (91.4%) | 3 | 72 / 111 (64.9%) | 39 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
