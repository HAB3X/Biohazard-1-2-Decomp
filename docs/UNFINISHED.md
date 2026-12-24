# What is left to do

**1,333 functions are unfinished: 326 in File 1 and 1,007 in File 2.** 273 of them have C to start from: a draft, or the other game's version. A function both games use counts once for each.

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
| GAME.BIN (`game`) | 308 of 4,558 | 986 of 5,253 |
| the main executable (`main`) | 8 of 5,171 | 7 of 5,264 |
| NETWK.BIN (`netwk`) | 0 of 2,385 | 0 of 2,395 |
| DEMO.BIN (`demo`) | 2 of 171 | 5 of 311 |
| SINGLE.BIN (`single`) | 2 of 328 | 2 of 347 |
| SUBMAIN.BIN (`submain`) | 5 of 189 | 6 of 190 |
| NETAQ.BIN (`netaq`) | 0 of 67 | 0 of 71 |
| NETHTTP.BIN (`nethttp`) | 1 of 1,551 | 1 of 1,551 |
| NETDNAS.BIN (`netdnas`) | 0 of 28 | 0 of 32 |
| the disc check installer (File 2) (`insdnas`) | - | 0 of 8 |

## By folder

| Subject | Left in File 1 | Left in File 2 | With C to start from | Finished C | Readable |
|---|---|---|---|---|---|
| Game: camera | [2](unfinished/file1.md#game-camera) | [1](unfinished/file2.md#game-camera) | 3 | 13 | 62% |
| Game: combat | [4](unfinished/file1.md#game-combat) | [9](unfinished/file2.md#game-combat) | 7 | 29 | 66% |
| Game: effects | [6](unfinished/file1.md#game-effects) | [12](unfinished/file2.md#game-effects) | 4 | 115 | 24% |
| Game: enemies | [65](unfinished/file1.md#game-enemies) | [181](unfinished/file2.md#game-enemies) | 34 | 2,300 | 47% |
| Game: game flow | [14](unfinished/file1.md#game-game-flow) | [28](unfinished/file2.md#game-game-flow) | 14 | 222 | 40% |
| Game: items | [12](unfinished/file1.md#game-items) | [21](unfinished/file2.md#game-items) | 7 | 244 | 53% |
| Game: not sorted yet | [63](unfinished/file1.md#game-not-sorted-yet) | [155](unfinished/file2.md#game-not-sorted-yet) | 44 | 785 | 35% |
| Game: other characters | [1](unfinished/file1.md#game-other-characters) | [14](unfinished/file2.md#game-other-characters) | 4 | 233 | 36% |
| Game: partner ai | [2](unfinished/file1.md#game-partner-ai) | [2](unfinished/file2.md#game-partner-ai) | 4 | 304 | 63% |
| Game: player | [88](unfinished/file1.md#game-player) | [374](unfinished/file2.md#game-player) | 54 | 1,448 | 34% |
| Game: rooms | [17](unfinished/file1.md#game-rooms) | [46](unfinished/file2.md#game-rooms) | 26 | 280 | 28% |
| Game: scripts | [11](unfinished/file1.md#game-scripts) | [60](unfinished/file2.md#game-scripts) | 10 | 512 | 42% |
| Game: sound | 0 | [15](unfinished/file2.md#game-sound) | 0 | 42 | 60% |
| Game: talk | [2](unfinished/file1.md#game-talk) | [10](unfinished/file2.md#game-talk) | 4 | 148 | 48% |
| Game: weapons | 0 | [2](unfinished/file2.md#game-weapons) | 0 | 22 | 14% |
| Engine: drawing | [3](unfinished/file1.md#engine-drawing) | [3](unfinished/file2.md#engine-drawing) | 6 | 182 | 70% |
| Engine: models and animation | [1](unfinished/file1.md#engine-models-and-animation) | [1](unfinished/file2.md#engine-models-and-animation) | 2 | 289 | 71% |
| Engine: movies | [1](unfinished/file1.md#engine-movies) | [1](unfinished/file2.md#engine-movies) | 2 | 51 | 35% |
| Engine: not sorted yet | 0 | [2](unfinished/file2.md#engine-not-sorted-yet) | 2 | 196 | 41% |
| Engine: starting up | [1](unfinished/file1.md#engine-starting-up) | 0 | 1 | 331 | 54% |
| Menus: character select | [1](unfinished/file1.md#menus-character-select) | [1](unfinished/file2.md#menus-character-select) | 2 | 26 | 15% |
| Menus: collection | [1](unfinished/file1.md#menus-collection) | [5](unfinished/file2.md#menus-collection) | 6 | 276 | 32% |
| Menus: in game | 0 | [4](unfinished/file2.md#menus-in-game) | 0 | 5 | 0% |
| Menus: inventory map and files | [22](unfinished/file1.md#menus-inventory-map-and-files) | [42](unfinished/file2.md#menus-inventory-map-and-files) | 23 | 226 | 37% |
| Menus: title screen | [1](unfinished/file1.md#menus-title-screen) | 0 | 1 | 188 | 48% |
| Online: game session, keeping players in step | [1](unfinished/file1.md#online-game-session-keeping-players-in-step) | [12](unfinished/file2.md#online-game-session-keeping-players-in-step) | 2 | 55 | 27% |

Another 13 are in library code by Sony, CRI and others, at the end of each game's page: [File 1](unfinished/file1.md), [File 2](unfinished/file2.md). They matter less. Nobody needs them
to understand the game.

A shared function that both games build counts once under *Finished C*.

Over the whole game: 6,273 of the games' own 12,303 finished functions are readable (51.0%).

To search this list on your own computer, without a disc: `python3 -I tools/todo.py enemies`.

Made by `tools/todo.py`.
