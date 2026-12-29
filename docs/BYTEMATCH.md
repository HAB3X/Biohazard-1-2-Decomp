# Progress reports

| Title | Release | ByteMatch | Files |
| --- | --- | --- | ---: |
| Biohazard Outbreak | Japan 1.04 | [SLPM_654.28](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_654.28) | 9 |
| Resident Evil Outbreak | USA 1.01 | [SLUS_207.65_v1.01](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_207.65_v1.01) | 10 |
| Resident Evil Outbreak | USA 2.00 | [SLUS_207.65_v2.00](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_207.65_v2.00) | 10 |
| Resident Evil Outbreak | Europe / Australia 1.01 | [SLES_515.89](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLES_515.89) | 5 |
| Biohazard Outbreak File #2 | Japan 1.03 | [SLPM_656.92](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_656.92) | 10 |
| Resident Evil Outbreak File #2 | USA 1.05 | [SLUS_209.84](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_209.84) | 10 |
| Resident Evil Outbreak File #2 | Europe 1.02 | [SLES_533.19](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLES_533.19) | 15 |

`config/bytematch.json` lists every file with its SHA-1, and the code and data sizes of the USA and Europe programs.
File 2 Europe has five language overlays.

## What counts

- Japan: the whole file must rebuild byte for byte. Only C that was linked counts, not assembly, drafts, skipped shared
  functions or gaps.
- USA and Europe: a C section counts when its bytes match at its address on the disc. The link fills gaps from the disc,
  and they don't count. DNAS is left out of the totals in PROGRESS.md.
- Code: bytes of all code ranges. In the main executable, code ends at the first VU program.
- Fully linked code: source files whose known functions all match.
- Data: C `.rodata`, `.data` and `.sdata` linked at the original address. `.bss`, headers and alignment don't count.
- Functions: ByteMatch also counts functions reused from the HTTPS library in DNAS. PROGRESS.md does not, and counts
  original assembly apart.

The USA and Europe discs have no function list, so their totals are estimates: `tools/region_functions.py` finds
starts by following the code. An address known only from a reference gives no credit.

The filters (game code, Sony SDK, middleware) go by path and symbol names and overlap.

## Japan

```sh
python configure.py f1 f2 --compilers
python -I tools/bytematch.py build      # builds, compares, writes build/bytematch/
python -I tools/bytematch.py stage      # copies the records to config/progress/
python -I tools/bytematch.py ci         # makes the reports again from config/progress/
python -I tests/test_bytematch.py
```

The records hold names, addresses, sizes, paths and hashes, no game code. A changed input makes them stale; build again.

On Windows, `bash tools/verify_retail.sh` in WSL builds in a new Linux folder and copies the results back to
`build/bytematch/`. Then run `stage` and `ci`. With `--all-regions` it does the USA and Europe discs too, `--us` only
the USA.

## USA and Europe

Build and stage Japan first and keep its `build/`. Put each disc's files in `orig/<version>/`.

```sh
python -I tools/us_gameplay.py --all-regions                   # GAME.BIN
python -I tools/region_objects.py                              # the other programs
python -I tools/region_only.py                                 # regional/
python -I tools/region_progress.py --stage-us --stage-pal
python -I tools/region_progress.py                             # the reports, without discs
python -I tools/region_progress.py --verify                    # the same, and checks the discs
```

The first three build tools also take release names, for example `SLUS_209.84`. Without arguments `us_gameplay.py`
does the three USA releases, the others all five. Results are in `build/us/`, `build/pal/`, `build/regions/` and
`build/regional/`. Staging needs every disc of its region, and has to be done again when a shared source changes.

How a function is placed:

- Switch destinations, relocations and read-only constants are checked against the disc.
- A body without relocations that occurs once needs one direct caller. A repeated body, or one with relocations, needs
  two.
- A member with one caller counts only if the record's base and a second member each have at least two other callers and
  the offsets agree.
- File 1 Europe has File 2's layout for some actors: the enemy's scene flag is at 0xBC1, not 0xBA9. The tools try both
  layouts per file and keep the later one only when it adds a match and changes no other.
- File 1 Europe's player record is 0x10F0 bytes. The character ID and status move by 0x18, the item in hand by 0x10.

`tools/ci/bytematch.yml` is a GitHub workflow that makes the seven reports on a push to `main`. It has to be copied to
`.github/workflows/` to run.
