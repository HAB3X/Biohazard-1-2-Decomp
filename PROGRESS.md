# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, the online disc check, is
kept as original code by design.

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 7,757 (53.5%) | 6,734 |
| File 2 | 15,466 | 6,578 (42.5%) | 8,888 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,358 / 5,358 (81.3%) | 1,000 | 3,754 / 5,461 (68.7%) | 1,707 |
| game | gameplay: enemies, items, scenarios | 1,231 / 4,414 (27.9%) | 3,183 | 898 / 5,098 (17.6%) | 4,200 |
| netwk | online lobby and networking | 1,107 / 2,381 (46.5%) | 1,274 | 946 / 2,391 (39.6%) | 1,445 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 144 / 329 (43.8%) | 185 | 121 / 347 (34.9%) | 226 |
| submain | helper code | 120 / 190 (63.2%) | 70 | 86 / 191 (45.0%) | 105 |
| demo | title and demo screens | 89 / 172 (51.7%) | 83 | 65 / 312 (20.8%) | 247 |
| netaq | network extras | 25 / 68 (36.8%) | 43 | 25 / 72 (34.7%) | 47 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,938 / 9,171 (42.9%) | 5,233 | 3,229 / 10,045 (32.1%) | 6,816 |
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
