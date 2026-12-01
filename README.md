# Biohazard 1 & 2 Decomp

A matching decompilation of **Biohazard Outbreak** and **Biohazard Outbreak File 2** for the PlayStation 2. The
source rebuilds both Japanese executables byte for byte, from one shared source tree.

* Games: Biohazard Outbreak (SLPM-65428), Biohazard Outbreak File 2 (SLPM-65692)
* Progress: File 1 42.4%, File 2 31.7% of functions ([PROGRESS.md](PROGRESS.md))
* PC port: [Biohazard Outbreak PC](https://github.com/HAB3X/Biohazard-Outbreak-PC) (macOS, Windows, Linux)
* License: CC0 1.0 ([LICENSE](LICENSE)); see [Credits and licences](#credits-and-licences)

> [!IMPORTANT]
> No game code or data is included. You need your own discs; the build disassembles them locally.
> See [docs/LEGAL.md](docs/LEGAL.md).

## Current status

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 6,149 (42.4%) | 8,342 |
| File 2 | 15,452 | 4,899 (31.7%) | 10,553 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 3,541 / 5,358 (66.1%) | 1,817 | 2,570 / 5,447 (47.2%) | 2,877 |
| game | gameplay: enemies, items, scenarios | 696 / 4,414 (15.8%) | 3,718 | 608 / 5,098 (11.9%) | 4,490 |
| netwk | online lobby and networking | 1,013 / 2,381 (42.5%) | 1,368 | 853 / 2,391 (35.7%) | 1,538 |
| nethttp | HTTPS library | 681 / 1,549 (44.0%) | 868 | 681 / 1,551 (43.9%) | 870 |
| single | offline mode | 92 / 329 (28.0%) | 237 | 65 / 347 (18.7%) | 282 |
| submain | helper code | 71 / 190 (37.4%) | 119 | 51 / 191 (26.7%) | 140 |
| demo | title and demo screens | 36 / 172 (20.9%) | 136 | 51 / 312 (16.3%) | 261 |
| netaq | network extras | 19 / 68 (27.9%) | 49 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 2,962 / 9,171 (32.3%) | 6,209 | 2,486 / 10,041 (24.8%) | 7,555 |
| CRI ADX and Sofdec | 2,006 / 2,892 (69.4%) | 886 | 1,360 / 2,894 (47.0%) | 1,534 |
| HTTPS library | 681 / 1,549 (44.0%) | 868 | 681 / 1,551 (43.9%) | 870 |
| Sony runtime libraries | 479 / 814 (58.8%) | 335 | 334 / 812 (41.1%) | 478 |
| Other | 21 / 35 (60.0%) | 14 | 38 / 111 (34.2%) | 73 |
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
