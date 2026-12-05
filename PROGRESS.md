# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 8,921 (61.6%) | 5,570 |
| File 2 | 15,466 | 7,709 (49.8%) | 7,757 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,401 / 5,358 (82.1%) | 957 | 3,939 / 5,461 (72.1%) | 1,522 |
| game | gameplay: enemies, items, scenarios | 1,239 / 4,414 (28.1%) | 3,175 | 901 / 5,098 (17.7%) | 4,197 |
| netwk | online lobby and networking | 1,499 / 2,381 (63.0%) | 882 | 1,161 / 2,391 (48.6%) | 1,230 |
| nethttp | HTTPS library | 1,243 / 1,549 (80.2%) | 306 | 1,243 / 1,551 (80.1%) | 308 |
| single | offline mode | 264 / 329 (80.2%) | 65 | 233 / 347 (67.1%) | 114 |
| submain | helper code | 128 / 190 (67.4%) | 62 | 106 / 191 (55.5%) | 85 |
| demo | title and demo screens | 101 / 172 (58.7%) | 71 | 88 / 312 (28.2%) | 224 |
| netaq | network extras | 46 / 68 (67.6%) | 22 | 36 / 72 (50.0%) | 36 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 4,499 / 9,171 (49.1%) | 4,672 | 3,614 / 10,045 (36.0%) | 6,431 |
| CRI ADX and Sofdec | 2,538 / 2,892 (87.8%) | 354 | 2,274 / 2,898 (78.5%) | 624 |
| HTTPS library | 1,243 / 1,549 (80.2%) | 306 | 1,243 / 1,551 (80.1%) | 308 |
| Sony runtime libraries | 610 / 814 (74.9%) | 204 | 518 / 818 (63.3%) | 300 |
| Other | 31 / 35 (88.6%) | 4 | 58 / 111 (52.3%) | 53 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
