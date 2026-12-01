# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,475 (44.7%) | 8,016 |
| File 2 | 15,466 | 5,513 (35.6%) | 9,953 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 3,757 / 5,358 (70.1%) | 1,601 | 3,069 / 5,461 (56.2%) | 2,392 |
| game | gameplay: enemies, items, scenarios | 781 / 4,414 (17.7%) | 3,633 | 646 / 5,098 (12.7%) | 4,452 |
| netwk | online lobby and networking | 1,017 / 2,381 (42.7%) | 1,364 | 924 / 2,391 (38.6%) | 1,467 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 95 / 329 (28.9%) | 234 | 65 / 347 (18.7%) | 282 |
| submain | helper code | 80 / 190 (42.1%) | 110 | 55 / 191 (28.8%) | 136 |
| demo | title and demo screens | 42 / 172 (24.4%) | 130 | 51 / 312 (16.3%) | 261 |
| netaq | network extras | 20 / 68 (29.4%) | 48 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,136 / 9,171 (34.2%) | 6,035 | 2,728 / 10,045 (27.2%) | 7,317 |
| CRI ADX and Sofdec | 2,044 / 2,892 (70.7%) | 848 | 1,558 / 2,898 (53.8%) | 1,340 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 582 / 814 (71.5%) | 232 | 493 / 818 (60.3%) | 325 |
| Other | 30 / 35 (85.7%) | 5 | 51 / 111 (45.9%) | 60 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
