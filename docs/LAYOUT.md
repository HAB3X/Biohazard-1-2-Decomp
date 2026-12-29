# Layout

## Programs

Each Japanese game is a main executable and Metrowerks `MWo3` overlays. An overlay is a 0x40-byte header, `.text` and
`.data`, loaded at a fixed address.

| Program | File 1 | Load | File 2 | Load | Contents |
|---|---|---|---|---|---|
| main | `SLPM_654.28` | 0x100000 | `SLPM_656.92` | 0x100000 | engine, Sony and CRI libraries |
| submain | `PROG/SUBMAIN.BIN` | 0x340000 | `BIN/0.DAT` | 0x343000 | helpers of the game |
| demo | `PROG/DEMO.BIN` | 0x540000 | `BIN/1.DAT` | 0x543000 | title screen |
| game | `PROG/GAME.BIN` | 0x540000 | `BIN/2.DAT` | 0x543000 | gameplay |
| netwk | `PROG/NETWK.BIN` | 0x540000 | `BIN/3.DAT` | 0x543000 | online lobby |
| netdnas | `PROG/NETDNAS.BIN` | 0x6C0000 | `BIN/4.DAT` | 0x6AF000 | DNAS |
| nethttp | `PROG/NETHTTP.BIN` | 0x6C0000 | `BIN/5.DAT` | 0x6AF000 | HTTPS library |
| insdnas | | | `BIN/6.DAT` | 0x6AF000 | DNAS installer |
| single | `PROG/SINGLE.BIN` | 0x820000 | `BIN/8.DAT` | 0x7D2000 | offline mode, partner AI |
| netaq | `PROG/NETAQ.BIN` | 0x820000 | `BIN/9.DAT` | 0x7D2000 | online game session |

`config/<ELF>/functions.tsv` lists the functions of each program. DNAS functions that nobody has split out are missing
from it.

## Main executable

| | File 1 | File 2 |
|---|---|---|
| Entry | 0x100008 | 0x100008 |
| `$gp` | 0x241C70 | 0x2510F0 |
| EE code | 0x100000 - 0x1D9B00 | 0x100000 - 0x1DDB80 |
| VU programs, EE kernel patch code, data | 0x1D9B00 - 0x23BA00 | 0x1DDB80 - 0x24AC00 |
| `.bss` | 0x23BA00 + 0xF8C00 | 0x24AC00 + 0xF7100 |

- Sony SDK 2.8 (File 2's memory card library is 3.0.2)
- CRI: SFD 1.862, MPV 1.862, M2V and MPS 1.860, SFX 1.30, SFH 1.15, CFT 1.33
- IOP modules: Sony's network stack, HDD and PFS, USB keyboard, `DNAS280.IMG`, NTGUI2

## Source

| Folder | Contents |
|---|---|
| `src/` | the games' own code ([src/README.md](../src/README.md)) |
| `libraries/<company>/<library>/` | other companies' code |
| `regional/` | code only the USA and Europe discs have |
| `include/` | headers |
| `config/` | splat configs, symbol lists, skip lists |

- `_f1` and `_f2` at the end of a file name: File 1 only, File 2 only. No ending: both games. The installer's files have
  no ending but are File 2's.
- The folder decides which program a file is built into: `SRC_PROGRAMS` and `LIBRARY_PROGRAMS` in `tools/folders.py`.
- A library copy built into another program is in a `copy_in_<program>/` folder.
- `config/<ELF>/game.parts.tsv` assigns each stretch of `GAME.BIN` to a part.

## Names

- A function or variable both games have carries one name. Without a real name it is `func_` or `D_` with the File 1
  address, in File 2 too. `config/SLPM_656.92/*shared.symbol_addrs.txt` maps those names to File 2 addresses.
- File 2's own symbols use File 2 addresses, with the prefix `f2_` when File 1 uses the same name for something else.
- A shared name with no File 2 entry stays undefined in File 2, and the link names the function that needs it.
- Each game links the shared functions its program has, minus those in `config/<ELF>/<program>.shared_skip.txt`.
- `tools/build.py` passes `-DVERSION_F1` or `-DVERSION_F2`. [VERSIONS.md](VERSIONS.md) has the regional names.
