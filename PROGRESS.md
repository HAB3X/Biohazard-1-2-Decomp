# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 7,372 (50.9%) | 7,119 |
| File 2 | 15,466 | 6,379 (41.2%) | 9,087 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,309 / 5,358 (80.4%) | 1,049 | 3,721 / 5,461 (68.1%) | 1,740 |
| game | gameplay: enemies, items, scenarios | 1,058 / 4,414 (24.0%) | 3,356 | 791 / 5,098 (15.5%) | 4,307 |
| netwk | online lobby and networking | 1,018 / 2,381 (42.8%) | 1,363 | 924 / 2,391 (38.6%) | 1,467 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 128 / 329 (38.9%) | 201 | 109 / 347 (31.4%) | 238 |
| submain | helper code | 88 / 190 (46.3%) | 102 | 68 / 191 (35.6%) | 123 |
| demo | title and demo screens | 68 / 172 (39.5%) | 104 | 63 / 312 (20.2%) | 249 |
| netaq | network extras | 20 / 68 (29.4%) | 48 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,553 / 9,171 (38.7%) | 5,618 | 3,031 / 10,045 (30.2%) | 7,014 |
| CRI ADX and Sofdec | 2,502 / 2,892 (86.5%) | 390 | 2,099 / 2,898 (72.4%) | 799 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 603 / 814 (74.1%) | 211 | 511 / 818 (62.5%) | 307 |
| Other | 31 / 35 (88.6%) | 4 | 55 / 111 (49.5%) | 56 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
