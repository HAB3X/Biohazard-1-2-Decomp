# Biohazard 1 & 2 Decomp

A matching decompilation of **Biohazard Outbreak** and **Biohazard Outbreak File 2** for the PlayStation 2. The
source rebuilds both Japanese executables byte for byte, from one shared source tree.

* Games: Biohazard Outbreak (SLPM-65428), Biohazard Outbreak File 2 (SLPM-65692)
* Progress: File 1 65.5%, File 2 52.9% of functions ([PROGRESS.md](PROGRESS.md))
* PC port: [Biohazard Outbreak PC](https://github.com/HAB3X/Biohazard-Outbreak-PC) (macOS, Windows, Linux)
* License: CC0 1.0 ([LICENSE](LICENSE)); see [Credits and licences](#credits-and-licences)

> [!IMPORTANT]
> No game code or data is included. You need your own discs; the build disassembles them locally.
> See [docs/LEGAL.md](docs/LEGAL.md).

## Current status

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,498 | 9,489 (65.5%) | 5,009 |
| File 2 | 15,470 | 8,183 (52.9%) | 7,287 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,408 / 5,358 (82.3%) | 950 | 3,945 / 5,461 (72.2%) | 1,516 |
| game | gameplay: enemies, items, scenarios | 1,239 / 4,414 (28.1%) | 3,175 | 901 / 5,098 (17.7%) | 4,197 |
| netwk | online lobby and networking | 1,830 / 2,386 (76.7%) | 556 | 1,313 / 2,395 (54.8%) | 1,082 |
| nethttp | HTTPS library | 1,454 / 1,551 (93.7%) | 97 | 1,454 / 1,551 (93.7%) | 97 |
| single | offline mode | 266 / 329 (80.9%) | 63 | 249 / 347 (71.8%) | 98 |
| submain | helper code | 139 / 190 (73.2%) | 51 | 126 / 191 (66.0%) | 65 |
| demo | title and demo screens | 105 / 172 (61.0%) | 67 | 156 / 312 (50.0%) | 156 |
| netaq | network extras | 48 / 68 (70.6%) | 20 | 37 / 72 (51.4%) | 35 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 4,856 / 9,176 (52.9%) | 4,320 | 3,877 / 10,049 (38.6%) | 6,172 |
| CRI ADX and Sofdec | 2,538 / 2,892 (87.8%) | 354 | 2,274 / 2,898 (78.5%) | 624 |
| HTTPS library | 1,454 / 1,551 (93.7%) | 97 | 1,454 / 1,551 (93.7%) | 97 |
| Sony runtime libraries | 610 / 814 (74.9%) | 204 | 518 / 818 (63.3%) | 300 |
| Other | 31 / 35 (88.6%) | 4 | 58 / 111 (52.3%) | 53 |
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
