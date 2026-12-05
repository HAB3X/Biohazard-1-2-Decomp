# Biohazard 1 & 2 Decomp

A matching decompilation of **Biohazard Outbreak** and **Biohazard Outbreak File 2** for the PlayStation 2. The
source rebuilds both Japanese executables byte for byte, from one shared source tree.

* Games: Biohazard Outbreak (SLPM-65428), Biohazard Outbreak File 2 (SLPM-65692)
* Progress: File 1 50.9%, File 2 41.2% of functions ([PROGRESS.md](PROGRESS.md))
* PC port: [Biohazard Outbreak PC](https://github.com/HAB3X/Biohazard-Outbreak-PC) (macOS, Windows, Linux)
* License: CC0 1.0 ([LICENSE](LICENSE)); see [Credits and licences](#credits-and-licences)

> [!IMPORTANT]
> No game code or data is included. You need your own discs; the build disassembles them locally.
> See [docs/LEGAL.md](docs/LEGAL.md).

## Current status

<!-- progress -->
| Game | Functions | Matching | Left |
|---|---|---|---|
| File 1 | 14,491 | 7,372 (50.9%) | 7,119 |
| File 2 | 15,466 | 6,379 (41.2%) | 9,087 |

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,309 / 5,358 (80.4%) | 1,049 | 3,721 / 5,461 (68.1%) | 1,740 |
| game | gameplay: enemies, items, scenarios | 1,058 / 4,414 (24.0%) | 3,356 | 791 / 5,098 (15.5%) | 4,307 |
| netwk | online lobby and networking | 1,018 / 2,381 (42.8%) | 1,363 | 924 / 2,391 (38.6%) | 1,467 |
| nethttp | HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| single | offline mode | 128 / 329 (38.9%) | 201 | 109 / 347 (31.4%) | 238 |
| submain | helper code | 88 / 190 (46.3%) | 102 | 68 / 191 (35.6%) | 123 |
| demo | title and demo screens | 68 / 172 (39.5%) | 104 | 63 / 312 (20.2%) | 249 |
| netaq | network extras | 20 / 68 (29.4%) | 48 | 20 / 72 (27.8%) | 52 |
| DNAS | online disc check | original code | — | original code | — |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left |
|---|---|---|---|---|
| Capcom game code | 3,553 / 9,171 (38.7%) | 5,618 | 3,031 / 10,045 (30.2%) | 7,014 |
| CRI ADX and Sofdec | 2,502 / 2,892 (86.5%) | 390 | 2,099 / 2,898 (72.4%) | 799 |
| HTTPS library | 683 / 1,549 (44.1%) | 866 | 683 / 1,551 (44.0%) | 868 |
| Sony runtime libraries | 603 / 814 (74.1%) | 211 | 511 / 818 (62.5%) | 307 |
| Other | 31 / 35 (88.6%) | 4 | 55 / 111 (49.5%) | 56 |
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
