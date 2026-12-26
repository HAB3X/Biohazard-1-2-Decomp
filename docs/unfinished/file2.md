# File 2: functions that are left

6 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `Enemy_RaiseInterest` | `game` 006137F0 | 211 | [draft](../../src/game/enemies/targeting/targeting.c#L365) | Makes an enemy want a player or partner more: the nearer the target, the bigger the step |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `mwPlyFxGetLumiPrm` | `main` 00161BA0 | 28 | [draft](../../libraries/cri/sofdec/mwsfsfx_scan3.c#L52) | Gives how a movie is made see-through by brightness: the two brightness limits (0 to 255), and whether it is the "dark is solid" way (1) or not (0) |
| `memcpy` | `main` 00107AB8 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `memmove` | `main` 00107B68 | 65 | [draft](../../libraries/open_source/newlib/newlib_2.c#L40) | Copies bytes from one place to another, safely even when the two areas overlap (the C library's memmove) |
| `Sofdec_latch_first_picture_offset` | `main` 0016EEF0 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L367) | Records, once, how far the first picture to be shown lies from the track's start |
| `func_001840A8` | `main` 001840A8 | 157 | [draft](../../libraries/sony/not_identified/func_002B8260_f2.c#L36) | Looks for a name in one folder of a memory card, reading the folder a block (1,024 bytes, two entries) at a time |

Made by `tools/todo.py`.
