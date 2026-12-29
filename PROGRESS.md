# Progress

Japanese versions. A function matches when its C builds the original bytes.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,647 | 156 | 14,472 (99.9%) | 19 |
| File 2 | 15,632 | 160 | 15,451 (99.9%) | 21 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,194 / 5,205 (99.8%) | 11 | 5,285 / 5,297 (99.8%) | 12 | 156 / 160 |
| game | gameplay: enemies, items, scenarios | 4,559 / 4,560 (100.0%) | 1 | 5,261 / 5,262 (100.0%) | 1 | 0 / 0 |
| netwk | online lobby and networking | 2,385 / 2,386 (100.0%) | 1 | 2,395 / 2,396 (100.0%) | 1 | 0 / 0 |
| nethttp | HTTPS library | 1,551 / 1,552 (99.9%) | 1 | 1,551 / 1,552 (99.9%) | 1 | 0 / 0 |
| single | offline mode | 328 / 329 (99.7%) | 1 | 347 / 348 (99.7%) | 1 | 0 / 0 |
| submain | helper code | 189 / 190 (99.5%) | 1 | 190 / 191 (99.5%) | 1 | 0 / 0 |
| demo | title and demo screens | 171 / 172 (99.4%) | 1 | 311 / 312 (99.7%) | 1 | 0 / 0 |
| netaq | network extras | 67 / 68 (98.5%) | 1 | 71 / 72 (98.6%) | 1 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 8 / 9 (88.9%) | 1 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 9,315 / 9,321 (99.9%) | 6 | 10,205 / 10,211 (99.9%) | 6 | 2 / 4 |
| CRI ADX and Sofdec | 2,890 / 2,892 (99.9%) | 2 | 2,892 / 2,895 (99.9%) | 3 | 0 / 0 |
| HTTPS library | 1,551 / 1,552 (99.9%) | 1 | 1,551 / 1,552 (99.9%) | 1 | 0 / 0 |
| Sony runtime libraries | 653 / 662 (98.6%) | 9 | 651 / 660 (98.6%) | 9 | 154 / 156 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 40 / 42 (95.2%) | 2 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 112 / 112 (100.0%) | 0 | 0 / 0 |
<!-- /progress -->

## USA and Europe

Functions matching, without DNAS. These discs have no function list, so the totals are estimates.

| Version | Matching | Total | |
| --- | --- | --- | --- |
| Outbreak, USA 1.01 | 14,099 | 14,575 | 96.7% |
| Outbreak, USA 2.00 | 14,099 | 14,585 | 96.7% |
| Outbreak, Europe | 9,646 | 9,880 | 97.6% |
| File 2, USA | 14,877 | 15,626 | 95.2% |
| File 2, Europe | 13,947 | 15,255 | 91.4% |

## Left

- DNAS: about a third of `NETDNAS` and most of `INSDNAS`, not in the tables above
- A few library functions, see [docs/KNOWN_GAPS.md](docs/KNOWN_GAPS.md)
- About 25 library functions per game are pasted assembly
