# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 7,618 (52.6%) | 6,873 |
| File 2 | 15,466 | 6,537 (42.3%) | 8,929 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,358 / 5,358 (81.3%) | 1,000 | 3,754 / 5,461 (68.7%) | 1,707 |
| game | gameplay: enemies, items, scenarios | 1,231 / 4,414 (27.9%) | 3,183 | 898 / 5,098 (17.6%) | 4,200 |
| netwk | online lobby and networking | 1,018 / 2,381 (42.8%) | 1,363 | 924 / 2,391 (38.6%) | 1,467 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 137 / 329 (41.6%) | 192 | 118 / 347 (34.0%) | 229 |
| submain | helper code | 95 / 190 (50.0%) | 95 | 75 / 191 (39.3%) | 116 |
| demo | title and demo screens | 76 / 172 (44.2%) | 96 | 65 / 312 (20.8%) | 247 |
| netaq | network extras | 20 / 68 (29.4%) | 48 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,799 / 9,171 (41.4%) | 5,372 | 3,188 / 10,045 (31.7%) | 6,857 |
| CRI ADX and Sofdec | 2,502 / 2,892 (86.5%) | 390 | 2,099 / 2,898 (72.4%) | 799 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 603 / 814 (74.1%) | 211 | 511 / 818 (62.5%) | 307 |
| Other | 31 / 35 (88.6%) | 4 | 56 / 111 (50.5%) | 55 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
