# Biohazard 1 & 2 Decomp

A matching decompilation of **Biohazard Outbreak** and **Biohazard Outbreak File 2** for the PlayStation 2. The
source rebuilds both Japanese executables byte for byte, from one shared source tree.

* Games: Biohazard Outbreak (SLPM-65428), Biohazard Outbreak File 2 (SLPM-65692)
* Progress: File 1 96.5%, File 2 92.1% of functions ([PROGRESS.md](PROGRESS.md))
* PC port: [OpenOutbreak](https://github.com/HAB3X/OpenOutbreak) (macOS, Windows, Linux)
* License: CC0 1.0 ([LICENSE](LICENSE)); see [Credits and licences](#credits-and-licences)

> [!IMPORTANT]
> No game code or data is included. You need your own discs; the build disassembles them locally.
> See [docs/LEGAL.md](docs/LEGAL.md).

## Every version is coming

The Japanese games come first, because every other release is a variation of them. After that we will decompile
every release of both games (US, Europe and the prototypes), each as its own byte-identical build that shares its C
with the Japanese one. The aim is a version that runs from any disc and plays online with every other version, in
each player's own language. The plan is Phase 8 of the [roadmap](docs/ROADMAP.md).

## Help wanted

About a tenth of File 1 and a seventh of File 2 is left, and it is the hard part. [docs/HELP_WANTED.md](docs/HELP_WANTED.md) says exactly what is left, where, and how to take a function.

## Current status

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,646 | 156 | 13,978 (96.5%) | 512 |
| File 2 | 15,624 | 160 | 14,235 (92.1%) | 1,229 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,118 / 5,205 (98.3%) | 87 | 5,207 / 5,297 (98.3%) | 90 | 156 / 160 |
| game | gameplay: enemies, items, scenarios | 4,186 / 4,559 (91.8%) | 373 | 4,181 / 5,254 (79.6%) | 1,073 | 0 / 0 |
| netwk | online lobby and networking | 2,362 / 2,386 (99.0%) | 24 | 2,369 / 2,396 (98.9%) | 27 | 0 / 0 |
| nethttp | HTTPS library | 1,547 / 1,552 (99.7%) | 5 | 1,547 / 1,552 (99.7%) | 5 | 0 / 0 |
| single | offline mode | 324 / 329 (98.5%) | 5 | 342 / 348 (98.3%) | 6 | 0 / 0 |
| submain | helper code | 180 / 190 (94.7%) | 10 | 181 / 191 (94.8%) | 10 | 0 / 0 |
| demo | title and demo screens | 166 / 172 (96.5%) | 6 | 300 / 312 (96.2%) | 12 | 0 / 0 |
| netaq | network extras | 67 / 68 (98.5%) | 1 | 70 / 72 (97.2%) | 2 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 6 / 9 (66.7%) | 3 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 8,879 / 9,320 (95.3%) | 441 | 9,053 / 10,203 (88.7%) | 1,150 | 2 / 4 |
| CRI ADX and Sofdec | 2,849 / 2,892 (98.5%) | 43 | 2,851 / 2,895 (98.5%) | 44 | 0 / 0 |
| HTTPS library | 1,547 / 1,552 (99.7%) | 5 | 1,547 / 1,552 (99.7%) | 5 | 0 / 0 |
| Sony runtime libraries | 640 / 662 (96.7%) | 22 | 638 / 660 (96.7%) | 22 | 154 / 156 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 38 / 42 (90.5%) | 4 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 108 / 112 (96.4%) | 4 | 0 / 0 |
<!-- /progress -->

**Done**
- All 19 executables and overlays rebuild byte for byte.
- One source tree for both games: shared code is written once and built for each.
- Sony runtime libraries, CRI ADX/Sofdec and the HTTPS library: most of File 1's functions matching.
- Online lobby and networking: about 40% of File 1's functions matching.
- File 2 shares the HTTPS library with File 1: 680 functions in each.

**Left**
- Capcom's game code (gameplay, enemies, items, rooms): most of what's left (see "By kind of code").
- File 2's own online data layout.
- Near matches and draft C that need small fixes to match exactly.

"Left" includes functions with draft C that isn't byte-exact yet.

## Building

Linux, macOS or WSL2 on Windows, with Python 3.12+ and MIPS binutils.

```sh
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt
python3 -I tools/firewall.py --install     # pre-commit hook that keeps game data out of git
```

Put your Redump-verified images in place:

```
orig/SLPM_654.28/<anything>.iso     # Biohazard Outbreak
orig/SLPM_656.92/<anything>.iso     # Biohazard Outbreak File 2
```

Then:

```sh
python configure.py f1 f2            # extract, verify, disassemble
python configure.py --tools-only     # Metrowerks and ee-gcc compilers (decomp.me builds)
python -I tools/build.py f1 f2       # rebuild all 19 binaries and compare byte for byte
```

Every target must print `OK` before a commit. The library code builds with Sony's ee-gcc, which runs directly on
Linux and in a small Linux VM on macOS ([docs/COMPILER.md](docs/COMPILER.md)).

## Where to look

| Folder | Contents |
|---|---|
| [`src/`](src/README.md) | the games' own code, one tree for both games, sorted by subject |
| [`libraries/`](libraries/README.md) | other companies' code the games were built with (Sony, CRI, RSA, zlib...); you can skip it |
| `include/` | headers; [include/README.md](include/README.md) explains the subfolders |
| `config/` | splat configs, symbol lists, per-game skip lists |
| `tools/` | build, compare and decompiling tools |

**Start at [src/](src/README.md).** It has `game` for the gameplay (`enemies`, `items`, `rooms` and so on), `engine`, `menus`,
`online` and `offline_mode`. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both.
Every folder has a page that says what each file does. Where the games differ, the C uses `#ifdef VERSION_F2`.

To find a function, by name or address, and see what is next to it, what calls it and what it calls:

```sh
python3 -I tools/where.py func_00544430
```

To see the whole game code as a page you can click through, run this and open `build/map.html`. It shows, for each part,
how much is C and how much of that a person can read. Neither command needs your disc:

```sh
python -I tools/map.py
```

New to how the game works? [Follow one enemy](docs/FOLLOW_ONE_ENEMY.md) goes from the room loading to the enemy dying.

Code whose place nobody has worked out yet is in folders called `not_sorted_yet`.


## Documentation

* [Glossary](docs/GLOSSARY.md): what the words and short tags in names mean
* [Decompiling](docs/DECOMPILING.md): workflow and compiler habits
* [Layout](docs/LAYOUT.md): what's in the binaries and how the source is arranged
* [Compilers](docs/COMPILER.md): which compilers built the games and how to run them
* [Network](docs/NETWORK.md): the online protocol
* [Translation](docs/TRANSLATION.md): the English fan patch
* [Roadmap](docs/ROADMAP.md)

## Credits and licences

Capcom framework code shared with Monster Hunter 2 comes from
[mh2-decomp](https://github.com/Batenkaitos-dev/mh2-decomp) (CC0). Code under the MIT licence keeps its notice beside
it (the `borrowed-*.txt` files in [`LICENSES/`](LICENSES)).
