# What is left to do

**224 functions are unfinished: 218 in File 1 and 6 in File 2.** 104 of them have C to start from: a draft, or the other game's version. A function both games use counts once for each.

**The game's own code is open to everyone.** Pick anything below, open an issue that names it so that nobody does it
twice, and follow [Decompiling a function](DECOMPILING.md).

- **New to this?** Take a function of 40 instructions or fewer whose neighbours are done.
- **Stuck for a start?** Take one with a draft. It is often only a few instructions off.
- **Rather read than match?** Finished code needs people too: the *readable* column says how much of it a person
  can follow ([what it measures](CHECKS.md#the-readable-score)).

## By program

Functions left, of those `config/<ELF>/functions.tsv` lists for the program that can be C. For NETDNAS and the installer it lists far fewer than the build compiles (`tools/build.py` prints those).

| Program | Left in File 1 | Left in File 2 |
|---|---|---|
| GAME.BIN (`game`) | 213 of 4,559 | 1 of 5,261 |
| the main executable (`main`) | 5 of 5,171 | 5 of 5,264 |
| NETWK.BIN (`netwk`) | 0 of 2,385 | 0 of 2,395 |
| DEMO.BIN (`demo`) | 0 of 171 | 0 of 311 |
| SINGLE.BIN (`single`) | 0 of 328 | 0 of 347 |
| SUBMAIN.BIN (`submain`) | 0 of 189 | 0 of 190 |
| NETAQ.BIN (`netaq`) | 0 of 67 | 0 of 71 |
| NETHTTP.BIN (`nethttp`) | 0 of 1,551 | 0 of 1,551 |
| NETDNAS.BIN (`netdnas`) | 0 of 28 | 0 of 32 |
| the disc check installer (File 2) (`insdnas`) | - | 0 of 8 |

## By folder

| Subject | Left in File 1 | Left in File 2 | With C to start from | Finished C | Readable |
|---|---|---|---|---|---|
| Game: camera | [2](unfinished/file1.md#game-camera) | 0 | 2 | 17 | 47% |
| Game: combat | [2](unfinished/file1.md#game-combat) | 0 | 2 | 39 | 56% |
| Game: effects | [4](unfinished/file1.md#game-effects) | 0 | 1 | 164 | 22% |
| Game: enemies | [36](unfinished/file1.md#game-enemies) | [1](unfinished/file2.md#game-enemies) | 15 | 2,809 | 46% |
| Game: game flow | [10](unfinished/file1.md#game-game-flow) | 0 | 4 | 245 | 41% |
| Game: items | [10](unfinished/file1.md#game-items) | 0 | 4 | 269 | 52% |
| Game: not sorted yet | [57](unfinished/file1.md#game-not-sorted-yet) | 0 | 27 | 805 | 36% |
| Game: other characters | [1](unfinished/file1.md#game-other-characters) | 0 | 1 | 256 | 37% |
| Game: player | [48](unfinished/file1.md#game-player) | 0 | 17 | 1,645 | 37% |
| Game: rooms | [12](unfinished/file1.md#game-rooms) | 0 | 9 | 454 | 32% |
| Game: scripts | [9](unfinished/file1.md#game-scripts) | 0 | 1 | 524 | 42% |
| Game: talk | [2](unfinished/file1.md#game-talk) | 0 | 2 | 159 | 47% |
| Menus: inventory map and files | [19](unfinished/file1.md#menus-inventory-map-and-files) | 0 | 10 | 270 | 38% |
| Online: game session, keeping players in step | [1](unfinished/file1.md#online-game-session-keeping-players-in-step) | 0 | 1 | 55 | 29% |

Another 10 are in library code by Sony, CRI and others, at the end of each game's page: [File 1](unfinished/file1.md), [File 2](unfinished/file2.md). They matter less. Nobody needs them
to understand the game.

A shared function that both games build counts once under *Finished C*.

Over the whole game: 6,876 of the games' own 13,444 finished functions are readable (51.1%).

To search this list on your own computer, without a disc: `python3 -I tools/todo.py enemies`.

Made by `tools/todo.py`.
