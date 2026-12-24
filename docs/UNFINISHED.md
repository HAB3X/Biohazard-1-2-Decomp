# What is left to do

**831 functions are unfinished: 310 in File 1 and 521 in File 2.** 213 of them have C to start from: a draft, or the other game's version. A function both games use counts once for each.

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
| GAME.BIN (`game`) | 305 of 4,558 | 516 of 5,252 |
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
| Game: camera | [2](unfinished/file1.md#game-camera) | [1](unfinished/file2.md#game-camera) | 3 | 14 | 57% |
| Game: combat | [4](unfinished/file1.md#game-combat) | [6](unfinished/file2.md#game-combat) | 5 | 30 | 63% |
| Game: effects | [6](unfinished/file1.md#game-effects) | [7](unfinished/file2.md#game-effects) | 4 | 141 | 22% |
| Game: enemies | [65](unfinished/file1.md#game-enemies) | [120](unfinished/file2.md#game-enemies) | 28 | 2,560 | 43% |
| Game: game flow | [12](unfinished/file1.md#game-game-flow) | [19](unfinished/file2.md#game-game-flow) | 11 | 229 | 39% |
| Game: items | [12](unfinished/file1.md#game-items) | [13](unfinished/file2.md#game-items) | 7 | 254 | 52% |
| Game: not sorted yet | [63](unfinished/file1.md#game-not-sorted-yet) | [73](unfinished/file2.md#game-not-sorted-yet) | 42 | 791 | 35% |
| Game: other characters | [1](unfinished/file1.md#game-other-characters) | [9](unfinished/file2.md#game-other-characters) | 4 | 242 | 35% |
| Game: player | [87](unfinished/file1.md#game-player) | [152](unfinished/file2.md#game-player) | 43 | 1,532 | 34% |
| Game: rooms | [17](unfinished/file1.md#game-rooms) | [40](unfinished/file2.md#game-rooms) | 23 | 362 | 25% |
| Game: scripts | [11](unfinished/file1.md#game-scripts) | [29](unfinished/file2.md#game-scripts) | 8 | 513 | 42% |
| Game: sound | 0 | [4](unfinished/file2.md#game-sound) | 0 | 44 | 59% |
| Game: talk | [2](unfinished/file1.md#game-talk) | [7](unfinished/file2.md#game-talk) | 3 | 150 | 47% |
| Game: weapons | 0 | [3](unfinished/file2.md#game-weapons) | 0 | 23 | 13% |
| Menus: in game | 0 | [2](unfinished/file2.md#menus-in-game) | 0 | 5 | 0% |
| Menus: inventory map and files | [22](unfinished/file1.md#menus-inventory-map-and-files) | [28](unfinished/file2.md#menus-inventory-map-and-files) | 22 | 237 | 35% |
| Online: game session, keeping players in step | [1](unfinished/file1.md#online-game-session-keeping-players-in-step) | [3](unfinished/file2.md#online-game-session-keeping-players-in-step) | 2 | 55 | 27% |

Another 10 are in library code by Sony, CRI and others, at the end of each game's page: [File 1](unfinished/file1.md), [File 2](unfinished/file2.md). They matter less. Nobody needs them
to understand the game.

A shared function that both games build counts once under *Finished C*.

Over the whole game: 6,356 of the games' own 12,826 finished functions are readable (49.6%).

To search this list on your own computer, without a disc: `python3 -I tools/todo.py enemies`.

Made by `tools/todo.py`.
