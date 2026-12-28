# Biohazard Outbreak 1 & 2 decompilation

Biohazard Outbreak is Capcom's online survival horror game for the PlayStation 2. Up to four players try to get out of
Raccoon City alive. The first game came out in Japan in 2003 and File 2 followed in 2004. Fans have kept them alive
for years, and people still play them online through Obsrv, a fan-run server.

This project is a decompilation of both Japanese games: Biohazard Outbreak (`SLPM_654.28`) and Biohazard Outbreak
File 2 (`SLPM_656.92`). Decompiling is turning the game's machine code back into C source code that people can
read and change. Ours is a matching decompilation. When you compile our C, you get back the original program byte
for byte, so we can prove the code is right. Both games build from one shared source tree.

We started with the Japanese releases for two reasons. Every other release is a variation of them. And Obsrv only
speaks the Japanese online service, so they are the versions people can still play online.

> [!IMPORTANT]
> This repository holds no game code or data. You need your own discs. The build reads them on your machine. Our ground rules are in [docs/LEGAL.md](docs/LEGAL.md).

## Versions

Biohazard Outbreak came out in Japan, the USA and Europe (PAL). File 1 in the USA came on two disc revisions, 1.01 and
2.00. That is seven releases. We keep **one source tree and one build** for all of them, and one switch names the
release to build ([docs/VERSIONS.md](docs/VERSIONS.md)).

| Release | Japan | USA | PAL |
| --- | --- | --- | --- |
| Biohazard / Resident Evil Outbreak | 1.04 (`SLPM_654.28`) | 1.01 and 2.00 (`SLUS_207.65`) | 1.01 |
| Biohazard / Resident Evil Outbreak File #2 | 1.03 (`SLPM_656.92`) | 1.05 (`SLUS_209.84`) | 1.02 |

- **Japan:** both games rebuild byte for byte from this tree. The progress tables below count these.
- **USA and PAL:** much of the code for them comes from
  [zm2283145's fork](https://github.com/zm2283145/Biohazard-1-2-Decomp). We now check it against our own copies of all
  five discs. They are not finished: before the newest regional code went in, 82% to 89% of each disc's functions
  matched, leaving out Sony's disc check. We are counting again with that code in and will put the new numbers here.

## How far along we are

A function is one small named piece of the program. Each one counts as matching once its C rebuilds the original
bytes exactly. These tables are updated every time we publish.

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

The few still "left" are not waiting for anyone: each program has one piece of blank filler, and the rest are Sony routines
written in assembly that our counting does not recognise as such. About 25 library functions per game count as matching
although their source is the original assembly pasted into a C file. What does remain is most of Sony's online disc check
(NETDNAS and the File 2 installer): this table lists only a small part of it, and several hundred of its functions still
build from the game's own assembly.

All 19 programs on the two discs (each game's main program and its overlays, the parts it loads from disc as it
needs them) already rebuild byte for byte. Some of that still comes from assembly rather than C, and that part is
what "Left" counts. It includes functions that have draft C which is close but not yet exact.

Almost everything left is Capcom's gameplay code: enemies, items, rooms and scenarios. The engine, menus, online
code and the other companies' libraries are nearly all C now. A few library functions cannot be matched with the
compilers we have; each is listed with its proof in [docs/KNOWN_GAPS.md](docs/KNOWN_GAPS.md). The full list of
what is left is in [PROGRESS.md](PROGRESS.md).

## What we are doing now

Matching C is not the same as readable C. Much of it came out of the decompiler with names like `func_003512D0`,
bare numbers where a field name should be, and few comments. So before the last gameplay functions, we are going
through every function, about 20,000 of them, to:

- give it and its data real names, worked out from what the code does
- open it with a plain sentence on what it does and why, with step comments for the longer ones
- say which game (File 1, File 2 or both) and which release it is in
- mark the original game's own bugs where we find them

Every change still rebuilds both games byte for byte. Reviewers who have not seen the change then read each function
cold and score it; a function is done when they find nothing wrong.

As of 25 December 2026, every function has had its first pass, and every function in both games has been read by a
reviewer who does not read code. Each reviewer scored the comments and listed every line that was not true to the
code; a fixer then worked through each list. That pass corrected about 680 comments that said something the code
does not do, gave times in seconds at the game's real speed of 30 frames a second, added where each name came from
and when each function runs, and marked more of the original game's own bugs in
[docs/ORIGINAL_BUGS.md](docs/ORIGINAL_BUGS.md). About 320 better names are listed for a later pass. Fresh
reviewers are now reading all of it once more, and what they find false or missing is being fixed.

## What comes next

After that: checking the US and European releases against their discs (their code is already in the tree, see
[Versions](#versions)), then the prototypes. Each release is its own byte-identical build sharing its C with the
Japanese one. The goal is a game
that runs from any disc and plays online with every other version, in each player's own language. The
[roadmap](docs/ROADMAP.md) has the plan. The PC port, [OpenOutbreak](https://github.com/HAB3X/OpenOutbreak) (macOS,
Windows and Linux), builds from the same work.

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
