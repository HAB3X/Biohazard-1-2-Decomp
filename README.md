# Biohazard Outbreak & Outbreak File 2

Decompilation of Biohazard Outbreak and Biohazard Outbreak File 2 (PS2). One source tree builds both games.

No assets or game code are included. You need your own discs.

| Version | Serial | SHA-1 | Matching |
| --- | --- | --- | --- |
| Outbreak, Japan | SLPM_654.28 | `0211217647e5ad47aec97073feb8b8f9265d361b` | OK |
| Outbreak, USA 1.01 | SLUS_207.65 | `dcbbcbf936fa3acb48ce1e8861f315d702e929b3` | 96.7% |
| Outbreak, USA 2.00 | SLUS_207.65 | `db2b4916e6979b14b202dff529d4b8de85e95a90` | 96.7% |
| Outbreak, Europe | SLES_515.89 | `a4bfdcf7a8a0c453d8f40f014475618aa60f0fa4` | 97.6% |
| File 2, Japan | SLPM_656.92 | `5c82ff5cabe85ddea2a92fbd4e70cbe630dcaa9e` | OK |
| File 2, USA | SLUS_209.84 | `9fff052fd75db07fbef93425cd43e437508f06af` | 95.2% |
| File 2, Europe | SLES_533.19 | `a8b7399770877ee0e0606d5cb775ac424a2c926d` | 91.4% |

## Status

- Both Japanese versions build byte-identical. Nearly everything outside DNAS is C.
- USA and Europe are in the same tree and still being matched.
- DNAS (Sony's online check) is still part assembly and isn't counted in the USA/Europe numbers.
- About 900 functions still have no real name, and some names are guesses.

Full tables are in [PROGRESS.md](PROGRESS.md).

## Building

Linux, macOS or WSL2. Needs Python 3.12+ and MIPS binutils.

Put your disc images in `orig/SLPM_654.28/` and `orig/SLPM_656.92/`, then:

```sh
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt
python3 configure.py f1 f2
python3 configure.py --tools-only
python3 -I tools/build.py f1 f2
```

macOS needs a small VM for ee-gcc, see [docs/COMPILER.md](docs/COMPILER.md).

## Contributing

Run `python3 -I tools/firewall.py --install` first, it stops game data getting committed. Open an issue to say what you're working on. [docs/HELP_WANTED.md](docs/HELP_WANTED.md) has a list of things to do.

## Credits

- [zm2283145](https://github.com/zm2283145/Biohazard-1-2-Decomp): enemy code, most of the USA and Europe code
- rashidmoviestar: matched code
- [mh2-decomp](https://github.com/Batenkaitos-dev/mh2-decomp): shared Capcom framework code

Third party code is listed in [THIRD_PARTY.md](THIRD_PARTY.md). Everything else is CC0.

PC port: [OpenOutbreak](https://github.com/HAB3X/OpenOutbreak)
