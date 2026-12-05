# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 8,612 (59.4%) | 5,879 |
| File 2 | 15,466 | 7,370 (47.7%) | 8,096 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,401 / 5,358 (82.1%) | 957 | 3,939 / 5,461 (72.1%) | 1,522 |
| game | gameplay: enemies, items, scenarios | 1,239 / 4,414 (28.1%) | 3,175 | 901 / 5,098 (17.7%) | 4,197 |
| netwk | online lobby and networking | 1,342 / 2,381 (56.4%) | 1,039 | 1,016 / 2,391 (42.5%) | 1,375 |
| nethttp | HTTPS library | 1,122 / 1,549 (72.4%) | 427 | 1,121 / 1,551 (72.3%) | 430 |
| single | offline mode | 251 / 329 (76.3%) | 78 | 201 / 347 (57.9%) | 146 |
| submain | helper code | 122 / 190 (64.2%) | 68 | 86 / 191 (45.0%) | 105 |
| demo | title and demo screens | 89 / 172 (51.7%) | 83 | 68 / 312 (21.8%) | 244 |
| netaq | network extras | 46 / 68 (67.6%) | 22 | 36 / 72 (50.0%) | 36 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 4,311 / 9,171 (47.0%) | 4,860 | 3,397 / 10,045 (33.8%) | 6,648 |
| CRI ADX and Sofdec | 2,538 / 2,892 (87.8%) | 354 | 2,274 / 2,898 (78.5%) | 624 |
| HTTPS library | 1,122 / 1,549 (72.4%) | 427 | 1,121 / 1,551 (72.3%) | 430 |
| Sony runtime libraries | 610 / 814 (74.9%) | 204 | 518 / 818 (63.3%) | 300 |
| Other | 31 / 35 (88.6%) | 4 | 58 / 111 (52.3%) | 53 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
