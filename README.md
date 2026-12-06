# Biohazard 1 & 2 Decomp

A matching decompilation of **Biohazard Outbreak** and **Biohazard Outbreak File 2** for the PlayStation 2. The
source rebuilds both Japanese executables byte for byte, from one shared source tree.

* Games: Biohazard Outbreak (SLPM-65428), Biohazard Outbreak File 2 (SLPM-65692)
* Progress: File 1 72.2%, File 2 65.3% of functions ([PROGRESS.md](PROGRESS.md))
* PC port: [Biohazard Outbreak PC](https://github.com/HAB3X/Biohazard-Outbreak-PC) (macOS, Windows, Linux)
* License: CC0 1.0 ([LICENSE](LICENSE)); see [Credits and licences](#credits-and-licences)

> [!IMPORTANT]
> No game code or data is included. You need your own discs; the build disassembles them locally.
> See [docs/LEGAL.md](docs/LEGAL.md).

## Current status

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,500 | 153 | 10,365 (72.2%) | 3,982 |
| File 2 | 15,472 | 155 | 10,002 (65.3%) | 5,315 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,829 / 5,206 (92.8%) | 377 | 4,670 / 5,306 (88.0%) | 636 | 153 / 155 |
| game | gameplay: enemies, items, scenarios | 1,246 / 4,414 (28.2%) | 3,168 | 904 / 5,098 (17.7%) | 4,194 | 0 / 0 |
| netwk | online lobby and networking | 2,085 / 2,386 (87.4%) | 301 | 2,100 / 2,395 (87.7%) | 295 | 0 / 0 |
| nethttp | HTTPS library | 1,528 / 1,552 (98.5%) | 24 | 1,528 / 1,552 (98.5%) | 24 | 0 / 0 |
| single | offline mode | 302 / 329 (91.8%) | 27 | 307 / 348 (88.2%) | 41 | 0 / 0 |
| submain | helper code | 167 / 190 (87.9%) | 23 | 164 / 191 (85.9%) | 27 | 0 / 0 |
| demo | title and demo screens | 132 / 172 (76.7%) | 40 | 248 / 312 (79.5%) | 64 | 0 / 0 |
| netaq | network extras | 62 / 68 (91.2%) | 6 | 65 / 72 (90.3%) | 7 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 14 / 30 (46.7%) | 16 | 14 / 34 (41.2%) | 20 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 2 / 9 (22.2%) | 7 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 5,474 / 9,177 (59.6%) | 3,703 | 5,154 / 10,050 (51.3%) | 4,896 | 0 / 0 |
| CRI ADX and Sofdec | 2,692 / 2,892 (93.1%) | 200 | 2,678 / 2,898 (92.4%) | 220 | 0 / 0 |
| HTTPS library | 1,528 / 1,552 (98.5%) | 24 | 1,528 / 1,552 (98.5%) | 24 | 0 / 0 |
| Sony runtime libraries | 625 / 661 (94.6%) | 36 | 548 / 663 (82.7%) | 115 | 153 / 155 |
| Sony DNAS | 14 / 30 (46.7%) | 16 | 16 / 43 (37.2%) | 27 | 0 / 0 |
| Other | 32 / 35 (91.4%) | 3 | 78 / 111 (70.3%) | 33 | 0 / 0 |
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
