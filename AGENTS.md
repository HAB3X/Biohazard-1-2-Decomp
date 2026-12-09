# Rules for anyone working here, human or AI

This is a matching decompilation of Biohazard Outbreak and File 2 (PS2). Read [docs/AI_POLICY.md](docs/AI_POLICY.md) first.

- **Read before you write.** [docs/DECOMPILING.md](docs/DECOMPILING.md) is the loop; [docs/HELP_WANTED.md](docs/HELP_WANTED.md)
  says what is left. Skills for AI are in `.claude/skills/`: `decomp-standard` (matching, naming, house style, review),
  `perfect-code` (general code discipline and AI failure modes), `plain-language` (comments, commits, docs).
- **Understand every line.** Do not submit code you cannot explain.
- **Write like a person would.** Readable names and structure, one house style (`.claude/skills/decomp-standard/references/style.md`,
  formatter settings in `.claude/skills/decomp-standard/assets/clang-format`). Comments say why. No invented names: keep
  `func_XXXXXXXX` until there is evidence.
- **Never claim a match you have not built.** `python -I tools/build.py f1 f2` must print OK for every target. Code that is
  correct but not byte-exact goes under `#ifdef NON_MATCHING` with a note of what differs. No code written only to trick
  the compiler.
- **No game data.** No disc images, executables, extracted files, disassembly or prebuilt binaries; `tools/firewall.py`
  checks the obvious cases. Users bring their own discs ([docs/LEGAL.md](docs/LEGAL.md)).
- **Do not push to `main`.** Work on a branch. When you complete something, **ask the maintainer to merge it into `main`**
  and say what changed and how you checked it.
