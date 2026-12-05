# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 9,197 (63.5%) | 5,294 |
| File 2 | 15,466 | 7,857 (50.8%) | 7,609 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,408 / 5,358 (82.3%) | 950 | 3,945 / 5,461 (72.2%) | 1,516 |
| game | gameplay: enemies, items, scenarios | 1,239 / 4,414 (28.1%) | 3,175 | 901 / 5,098 (17.7%) | 4,197 |
| netwk | online lobby and networking | 1,700 / 2,381 (71.4%) | 681 | 1,236 / 2,391 (51.7%) | 1,155 |
| nethttp | HTTPS library | 1,310 / 1,549 (84.6%) | 239 | 1,310 / 1,551 (84.5%) | 241 |
| single | offline mode | 264 / 329 (80.2%) | 65 | 233 / 347 (67.1%) | 114 |
| submain | helper code | 128 / 190 (67.4%) | 62 | 106 / 191 (55.5%) | 85 |
| demo | title and demo screens | 101 / 172 (58.7%) | 71 | 88 / 312 (28.2%) | 224 |
| netaq | network extras | 47 / 68 (69.1%) | 21 | 36 / 72 (50.0%) | 36 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 4,708 / 9,171 (51.3%) | 4,463 | 3,695 / 10,045 (36.8%) | 6,350 |
| CRI ADX and Sofdec | 2,538 / 2,892 (87.8%) | 354 | 2,274 / 2,898 (78.5%) | 624 |
| HTTPS library | 1,310 / 1,549 (84.6%) | 239 | 1,310 / 1,551 (84.5%) | 241 |
| Sony runtime libraries | 610 / 814 (74.9%) | 204 | 518 / 818 (63.3%) | 300 |
| Other | 31 / 35 (88.6%) | 4 | 58 / 111 (52.3%) | 53 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
