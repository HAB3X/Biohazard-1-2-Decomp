# What is left to do

**1,597 functions are unfinished: 443 in File 1 and 1,154 in File 2.** 401 of them have C to start from: a draft, or the other game's version. A function both games use counts once for each.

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
| GAME.BIN (`game`) | 357 of 4,558 | 1,054 of 5,253 |
| the main executable (`main`) | 43 of 5,174 | 45 of 5,267 |
| NETWK.BIN (`netwk`) | 21 of 2,385 | 24 of 2,395 |
| DEMO.BIN (`demo`) | 5 of 171 | 11 of 311 |
| SINGLE.BIN (`single`) | 4 of 328 | 4 of 347 |
| SUBMAIN.BIN (`submain`) | 9 of 189 | 9 of 190 |
| NETAQ.BIN (`netaq`) | 0 of 67 | 1 of 71 |
| NETHTTP.BIN (`nethttp`) | 4 of 1,551 | 4 of 1,551 |
| NETDNAS.BIN (`netdnas`) | 0 of 28 | 0 of 32 |
| the disc check installer (File 2) (`insdnas`) | - | 2 of 8 |

## By folder

| Subject | Left in File 1 | Left in File 2 | With C to start from | Finished C | Readable |
|---|---|---|---|---|---|
| Game: camera | [2](unfinished/file1.md#game-camera) | [1](unfinished/file2.md#game-camera) | 3 | 13 | 62% |
| Game: combat | [6](unfinished/file1.md#game-combat) | [10](unfinished/file2.md#game-combat) | 9 | 25 | 72% |
| Game: effects | [6](unfinished/file1.md#game-effects) | [12](unfinished/file2.md#game-effects) | 4 | 115 | 24% |
| Game: enemies | [89](unfinished/file1.md#game-enemies) | [208](unfinished/file2.md#game-enemies) | 33 | 2,280 | 47% |
| Game: game flow | [16](unfinished/file1.md#game-game-flow) | [28](unfinished/file2.md#game-game-flow) | 14 | 214 | 37% |
| Game: items | [13](unfinished/file1.md#game-items) | [21](unfinished/file2.md#game-items) | 7 | 243 | 50% |
| Game: not sorted yet | [73](unfinished/file1.md#game-not-sorted-yet) | [156](unfinished/file2.md#game-not-sorted-yet) | 47 | 782 | 34% |
| Game: other characters | [1](unfinished/file1.md#game-other-characters) | [14](unfinished/file2.md#game-other-characters) | 4 | 233 | 36% |
| Game: partner ai | [4](unfinished/file1.md#game-partner-ai) | [4](unfinished/file2.md#game-partner-ai) | 8 | 302 | 62% |
| Game: player | [88](unfinished/file1.md#game-player) | [396](unfinished/file2.md#game-player) | 58 | 1,400 | 34% |
| Game: rooms | [19](unfinished/file1.md#game-rooms) | [48](unfinished/file2.md#game-rooms) | 30 | 277 | 27% |
| Game: scripts | [11](unfinished/file1.md#game-scripts) | [67](unfinished/file2.md#game-scripts) | 10 | 511 | 39% |
| Game: sound | 0 | [15](unfinished/file2.md#game-sound) | 0 | 42 | 57% |
| Game: talk | [2](unfinished/file1.md#game-talk) | [10](unfinished/file2.md#game-talk) | 4 | 148 | 48% |
| Game: weapons | 0 | [3](unfinished/file2.md#game-weapons) | 0 | 20 | 10% |
| Engine: drawing | [8](unfinished/file1.md#engine-drawing) | [7](unfinished/file2.md#engine-drawing) | 11 | 176 | 71% |
| Engine: files and disc | [1](unfinished/file1.md#engine-files-and-disc) | [1](unfinished/file2.md#engine-files-and-disc) | 2 | 85 | 82% |
| Engine: maths | 0 | [1](unfinished/file2.md#engine-maths) | 0 | 114 | 69% |
| Engine: memory cards | 0 | [1](unfinished/file2.md#engine-memory-cards) | 0 | 85 | 93% |
| Engine: models and animation | [5](unfinished/file1.md#engine-models-and-animation) | [6](unfinished/file2.md#engine-models-and-animation) | 11 | 283 | 72% |
| Engine: movies | [1](unfinished/file1.md#engine-movies) | [1](unfinished/file2.md#engine-movies) | 2 | 51 | 25% |
| Engine: not sorted yet | 0 | [4](unfinished/file2.md#engine-not-sorted-yet) | 1 | 196 | 41% |
| Engine: pictures and textures | [1](unfinished/file1.md#engine-pictures-and-textures) | [1](unfinished/file2.md#engine-pictures-and-textures) | 2 | 79 | 97% |
| Engine: sound | [2](unfinished/file1.md#engine-sound) | [2](unfinished/file2.md#engine-sound) | 3 | 112 | 73% |
| Engine: starting up | [3](unfinished/file1.md#engine-starting-up) | [1](unfinished/file2.md#engine-starting-up) | 4 | 328 | 51% |
| Engine: text | [1](unfinished/file1.md#engine-text) | [1](unfinished/file2.md#engine-text) | 2 | 117 | 53% |
| Menus: character select | [2](unfinished/file1.md#menus-character-select) | 0 | 1 | 25 | 16% |
| Menus: collection | [2](unfinished/file1.md#menus-collection) | [7](unfinished/file2.md#menus-collection) | 6 | 271 | 31% |
| Menus: in game | 0 | [4](unfinished/file2.md#menus-in-game) | 0 | 5 | 0% |
| Menus: inventory map and files | [29](unfinished/file1.md#menus-inventory-map-and-files) | [49](unfinished/file2.md#menus-inventory-map-and-files) | 25 | 219 | 32% |
| Menus: title screen | [3](unfinished/file1.md#menus-title-screen) | [4](unfinished/file2.md#menus-title-screen) | 4 | 185 | 45% |
| Online: connection | [1](unfinished/file1.md#online-connection) | [1](unfinished/file2.md#online-connection) | 1 | 311 | 95% |
| Online: disc check | 0 | [1](unfinished/file2.md#online-disc-check) | 1 | 8 | 0% |
| Online: game session | 0 | [1](unfinished/file2.md#online-game-session) | 1 | 81 | 33% |
| Online: game session, keeping players in step | [2](unfinished/file1.md#online-game-session-keeping-players-in-step) | [12](unfinished/file2.md#online-game-session-keeping-players-in-step) | 2 | 53 | 28% |
| Online: lobby, chat | [1](unfinished/file1.md#online-lobby-chat) | [1](unfinished/file2.md#online-lobby-chat) | 2 | 24 | 46% |
| Online: lobby, keyboard | [2](unfinished/file1.md#online-lobby-keyboard) | [2](unfinished/file2.md#online-lobby-keyboard) | 2 | 119 | 95% |
| Online: lobby, menus | [3](unfinished/file1.md#online-lobby-menus) | [4](unfinished/file2.md#online-lobby-menus) | 5 | 442 | 43% |
| Online: lobby, network settings | [1](unfinished/file1.md#online-lobby-network-settings) | [1](unfinished/file2.md#online-lobby-network-settings) | 0 | 231 | 56% |
| Online: lobby, rooms and floors | [2](unfinished/file1.md#online-lobby-rooms-and-floors) | [4](unfinished/file2.md#online-lobby-rooms-and-floors) | 6 | 313 | 21% |
| Online: lobby, web pages | [2](unfinished/file1.md#online-lobby-web-pages) | [2](unfinished/file2.md#online-lobby-web-pages) | 0 | 608 | 92% |
| Online: secure web | [1](unfinished/file1.md#online-secure-web) | [1](unfinished/file2.md#online-secure-web) | 2 | 31 | 65% |

Another 81 are in library code by Sony, CRI and others, at the end of each game's page: [File 1](unfinished/file1.md), [File 2](unfinished/file2.md). They matter less. Nobody needs them
to understand the game.

A shared function that both games build counts once under *Finished C*.

Over the whole game: 6,047 of the games' own 12,154 finished functions are readable (49.8%).

To search this list on your own computer, without a disc: `python3 -I tools/todo.py enemies`.

Made by `tools/todo.py`.
