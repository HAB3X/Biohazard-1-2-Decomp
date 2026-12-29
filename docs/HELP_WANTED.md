# Help wanted

The Japanese versions match. What's left:

1. **Names.** Plenty of `func_XXXXXXXX`, `D_XXXXXXXX` and `unkXX` left. No decompiling needed. Say how you know in the PR.
2. **USA and Europe.** 91% to 98% matched, numbers in [PROGRESS.md](../PROGRESS.md). You need the disc for the version you work on.
3. **DNAS.** About a third of `NETDNAS` and most of File 2's `INSDNAS` is still assembly.
4. **Fake matches.** Code that only matches with an odd trick has a `match:` comment. Find the real version.
5. **Wrong comments.** If a comment doesn't agree with the code, fix it or open an issue.

[DECOMPILING.md](DECOMPILING.md) covers the tools.

## Pull requests

- The build prints OK for both games
- `python3 -I tools/checks.py` passes
- No game data, disassembly or binaries
- Code from other projects keeps its licence and credit

Open an issue first so two people don't do the same thing.
