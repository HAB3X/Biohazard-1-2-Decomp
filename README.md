# Biohazard 1 & 2 Decomp

A matching decompilation of **Biohazard Outbreak** and **Biohazard Outbreak File 2** for the PlayStation 2. The
source rebuilds both Japanese executables byte for byte, from one shared source tree.

* Games: Biohazard Outbreak (SLPM-65428), Biohazard Outbreak File 2 (SLPM-65692)
* Progress: File 1 86.6%, File 2 77.3% of functions ([PROGRESS.md](PROGRESS.md))
* PC port: [Biohazard Outbreak PC](https://github.com/HAB3X/Biohazard-Outbreak-PC) (macOS, Windows, Linux)
* License: CC0 1.0 ([LICENSE](LICENSE)); see [Credits and licences](#credits-and-licences)

> [!IMPORTANT]
> No game code or data is included. You need your own discs; the build disassembles them locally.
> See [docs/LEGAL.md](docs/LEGAL.md).

## Current status

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,645 | 154 | 12,542 (86.6%) | 1,949 |
| File 2 | 15,588 | 155 | 11,934 (77.3%) | 3,499 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,979 / 5,206 (95.6%) | 227 | 4,936 / 5,306 (93.0%) | 370 | 154 / 155 |
| game | gameplay: enemies, items, scenarios | 3,154 / 4,559 (69.2%) | 1,405 | 2,415 / 5,215 (46.3%) | 2,800 | 0 / 0 |
| netwk | online lobby and networking | 2,148 / 2,386 (90.0%) | 238 | 2,186 / 2,395 (91.3%) | 209 | 0 / 0 |
| nethttp | HTTPS library | 1,532 / 1,552 (98.7%) | 20 | 1,532 / 1,552 (98.7%) | 20 | 0 / 0 |
| single | offline mode | 316 / 329 (96.0%) | 13 | 326 / 348 (93.7%) | 22 | 0 / 0 |
| submain | helper code | 173 / 190 (91.1%) | 17 | 171 / 191 (89.5%) | 20 | 0 / 0 |
| demo | title and demo screens | 147 / 172 (85.5%) | 25 | 262 / 312 (84.0%) | 50 | 0 / 0 |
| netaq | network extras | 65 / 68 (95.6%) | 3 | 67 / 72 (93.1%) | 5 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 7,502 / 9,322 (80.5%) | 1,820 | 6,873 / 10,167 (67.6%) | 3,294 | 0 / 0 |
| CRI ADX and Sofdec | 2,819 / 2,892 (97.5%) | 73 | 2,800 / 2,898 (96.6%) | 98 | 0 / 0 |
| HTTPS library | 1,532 / 1,552 (98.7%) | 20 | 1,532 / 1,552 (98.7%) | 20 | 0 / 0 |
| Sony runtime libraries | 628 / 661 (95.0%) | 33 | 602 / 663 (90.8%) | 61 | 154 / 155 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 33 / 35 (94.3%) | 2 | 88 / 111 (79.3%) | 23 | 0 / 0 |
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
python configure.py --compilers      # Metrowerks and ee-gcc compilers (decomp.me builds)
python -I tools/build.py f1 f2       # rebuild all 19 binaries and compare byte for byte
```

Every target must print `OK` before a commit. The library code builds with Sony's ee-gcc, which runs directly on
Linux and in a small Linux VM on macOS ([docs/COMPILER.md](docs/COMPILER.md)).

## Repository layout

| Folder | Contents |
|---|---|
| `src/shared/<target>/` | C both games build |
| `src/SLPM_654.28/<target>/` | C only File 1 has |
| `src/SLPM_656.92/<target>/` | C only File 2 has |
| `include/` | headers |
| `config/` | splat configs, symbol lists, per-game skip lists |
| `tools/` | build, compare and decompiling tools |

Where the games differ, the C uses `#ifdef VERSION_F2`. Details: [docs/LAYOUT.md](docs/LAYOUT.md).

## Documentation

* [Decompiling](docs/DECOMPILING.md): workflow and compiler habits
* [Layout](docs/LAYOUT.md): what's in the binaries and how the source is arranged
* [Compilers](docs/COMPILER.md): which compilers built the games and how to run them
* [Network](docs/NETWORK.md): the online protocol
* [Translation](docs/TRANSLATION.md): the English fan patch
* [Roadmap](docs/ROADMAP.md)

## Credits and licences

Capcom framework code shared with Monster Hunter 2 comes from
[mh2-decomp](https://github.com/Batenkaitos-dev/mh2-decomp) (CC0). Code under the MIT licence keeps its notice beside
it (`include/mh1/LICENSE` and the `LICENSE` files under `src/*/lib/`).
