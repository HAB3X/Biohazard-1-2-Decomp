# Biohazard Outbreak 1 & 2 decompilation

Biohazard Outbreak is Capcom's online survival horror game for the PlayStation 2. Up to four players try to get out of
Raccoon City alive. The first game came out in Japan in 2003 and File 2 followed in 2004. Fans have kept them alive
for years, and people still play them online through Obsrv, a fan-run server.

This project is a decompilation of both Japanese games: Biohazard Outbreak (`SLPM_654.28`) and Biohazard Outbreak
File 2 (`SLPM_656.92`). Decompiling means turning the game's machine code back into C source code that people can
read and change. Ours is a matching decompilation. When you compile our C, you get back the original program byte
for byte, so we can prove the code is right. Both games build from one shared source tree.

We started with the Japanese releases for two reasons. Every other release is a variation of them. And Obsrv only
speaks the Japanese online service, so they are the versions people can still play online.

> [!IMPORTANT]
> This repository holds no game code or data. You need your own discs. The build reads them on your machine. Our ground rules are in [docs/LEGAL.md](docs/LEGAL.md).

## How far along we are

A function is one small named piece of the program. Each one counts as matching once its C rebuilds the original
bytes exactly. These tables are updated every time we publish.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,646 | 156 | 14,010 (96.7%) | 480 |
| File 2 | 15,624 | 160 | 14,295 (92.4%) | 1,169 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,137 / 5,205 (98.7%) | 68 | 5,226 / 5,297 (98.7%) | 71 | 156 / 160 |
| game | gameplay: enemies, items, scenarios | 4,197 / 4,559 (92.1%) | 362 | 4,219 / 5,254 (80.3%) | 1,035 | 0 / 0 |
| netwk | online lobby and networking | 2,364 / 2,386 (99.1%) | 22 | 2,371 / 2,396 (99.0%) | 25 | 0 / 0 |
| nethttp | HTTPS library | 1,547 / 1,552 (99.7%) | 5 | 1,547 / 1,552 (99.7%) | 5 | 0 / 0 |
| single | offline mode | 324 / 329 (98.5%) | 5 | 343 / 348 (98.6%) | 5 | 0 / 0 |
| submain | helper code | 180 / 190 (94.7%) | 10 | 181 / 191 (94.8%) | 10 | 0 / 0 |
| demo | title and demo screens | 166 / 172 (96.5%) | 6 | 300 / 312 (96.2%) | 12 | 0 / 0 |
| netaq | network extras | 67 / 68 (98.5%) | 1 | 70 / 72 (97.2%) | 2 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 6 / 9 (66.7%) | 3 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 8,898 / 9,320 (95.5%) | 422 | 9,100 / 10,203 (89.2%) | 1,103 | 2 / 4 |
| CRI ADX and Sofdec | 2,860 / 2,892 (98.9%) | 32 | 2,862 / 2,895 (98.9%) | 33 | 0 / 0 |
| HTTPS library | 1,547 / 1,552 (99.7%) | 5 | 1,547 / 1,552 (99.7%) | 5 | 0 / 0 |
| Sony runtime libraries | 642 / 662 (97.0%) | 20 | 640 / 660 (97.0%) | 20 | 154 / 156 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 38 / 42 (90.5%) | 4 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 108 / 112 (96.4%) | 4 | 0 / 0 |
<!-- /progress -->

All 19 programs on the two discs (each game's main program and its overlays, the parts it loads from disc as it
needs them) already rebuild byte for byte. Some of that still comes from assembly rather than C, and that part is
what "Left" counts. It includes functions that have draft C which is close but not yet exact.

Most of what is left is Capcom's gameplay code: enemies, items, rooms and scenarios. File 2 still borrows File 1's
layout for its online data. The full list is in [PROGRESS.md](PROGRESS.md).

## What comes next

Matching every function is not the end. After that we want to give the code real names and plain descriptions,
build a native PC game from the same source, and bring in every other release of both games: the US and European
versions and the prototypes. Each will be its own byte-identical build sharing its C with the Japanese one. The goal
is a game that runs from any disc and plays online with every other version, in each player's own language. The
[roadmap](docs/ROADMAP.md) has the plan, and the PC port lives at
[OpenOutbreak](https://github.com/HAB3X/OpenOutbreak) (macOS, Windows and Linux).

## Building it yourself

You need Linux, macOS or Windows with WSL2 (Microsoft's Linux layer for Windows). You also need Python 3.12 or newer,
the MIPS binutils (the assembler and linker for the PS2's processor), and your own disc images.

1. Set up Python and install the pre-commit hook that keeps game data out of git:

   ```sh
   python3 -m venv .venv && . .venv/bin/activate
   pip install -r requirements.txt
   python3 -I tools/firewall.py --install
   ```

2. Put a Redump-verified image of each disc in place. Redump is the preservation group whose
   checksums prove a dump is clean. The file name can be anything.

   ```
   orig/SLPM_654.28/<anything>.iso     # Biohazard Outbreak
   orig/SLPM_656.92/<anything>.iso     # Biohazard Outbreak File 2
   ```

3. Extract the programs, check them against the known checksums and disassemble them:

   ```sh
   python3 configure.py f1 f2
   ```

4. Fetch the compilers. The games were built with two: Metrowerks CodeWarrior (MWCC) for Capcom's code, and Sony's
   ee-gcc for the libraries.

   ```sh
   python3 configure.py --tools-only
   ```

5. Build both games and compare them with the originals:

   ```sh
   python3 -I tools/build.py f1 f2
   ```

   Every target prints `OK` when it matches. If one doesn't, the build says which and stops.

On macOS, ee-gcc runs in a small Linux virtual machine. [docs/COMPILER.md](docs/COMPILER.md) shows how to set it up
once, and has more on both compilers.

## Finding your way around

Start at [src/](src/README.md). It holds the games' own code, sorted by subject: `game` for gameplay (`enemies`,
`items`, `rooms` and so on), `engine`, `menus`, `online` and `offline_mode`. Files ending in `_f1` or `_f2` are for
one game only, and the rest are shared. Where the games differ, the C uses `#ifdef VERSION_F2`. Every folder has a
page saying what each file does. Code nobody has placed yet sits in folders called `not_sorted_yet`.

The other folders:

- [`libraries/`](libraries/README.md) holds code from other companies that the games were built with (Sony, CRI,
  RSA, zlib). You can skip it.
- `include/` holds the headers, and [include/README.md](include/README.md) explains its subfolders.
- `config/` holds the disassembly settings, symbol lists and per-game skip lists.
- `tools/` holds the build, compare and decompiling tools.

To find a function by name or address, and see what calls it and what it calls:

```sh
python3 -I tools/where.py func_00544430
```

To browse all the game code as a clickable page, run `python3 -I tools/map.py` and open `build/map.html`. It shows
how much of each part is C and how much of that reads well. Neither command needs your disc.

If you want to see how the game works, [Follow one enemy](docs/FOLLOW_ONE_ENEMY.md) walks from a room loading to an
enemy dying. Other guides:

- [Glossary](docs/GLOSSARY.md): the words and short tags used in names
- [Decompiling](docs/DECOMPILING.md): how we work and the compilers' habits
- [Layout](docs/LAYOUT.md): what is in each program and how the source is arranged
- [Network](docs/NETWORK.md): the online protocol
- [Translation](docs/TRANSLATION.md): building the English fan patch

## Helping out

We'd love the help, and you don't need to be a decompiling expert to start. Plenty of functions still have
placeholder names like `func_00544430`, and working out what one does is a real contribution.
[docs/HELP_WANTED.md](docs/HELP_WANTED.md) lists the jobs, where the remaining functions are, and what a pull request
needs. Open an issue first to say what you're taking, so two people don't work on the same thing.

## Credits and licences

Our own code is released under CC0 1.0, which puts it in the public domain ([LICENSE](LICENSE)).

Capcom framework code that Biohazard Outbreak shares with Monster Hunter 2 comes from
[mh2-decomp](https://github.com/Batenkaitos-dev/mh2-decomp) (CC0). Code under the MIT licence keeps its notice beside
it, in the `borrowed-*.txt` files in [`LICENSES/`](LICENSES). The HTTPS libraries, zlib and the other third-party
code, with their copyright notices, are listed in [THIRD_PARTY.md](THIRD_PARTY.md).

Biohazard Outbreak belongs to Capcom. This is a fan preservation project, and it is not made or endorsed by Capcom.
