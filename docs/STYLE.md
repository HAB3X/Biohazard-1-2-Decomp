# Code style

One rule outranks the rest: the build must still produce the original bytes. When only an awkward form matches, keep it
and say why in a `match:` comment.

The formatter settings are in [`.clang-format`](../.clang-format) (clang-format 22). Older files don't all follow this
style yet. `python3 -I tools/format.py --check` lists the files it would change, and `python3 -I tools/format.py` lays
them out. It leaves library code and assembly alone.

Formatting changes no compiled byte. That was proven on 15 December 2026 for all 492 files it changed then: every one
of the 12,310 objects compared the same, and all 19 programs built OK. To prove it again, for example after changing
`.clang-format`:

1. Build once: `python -I tools/build.py f1 f2`, then copy `build/` to a folder outside the project.
2. Run `python3 -I tools/format.py`, then build again.
3. Run `python3 -I tools/format.py --compare <the copy> build`. It prints `0 differ` when no object changed.

Format the whole tree in one commit, and only when no other branch is open, or every branch will conflict.

## Layout

- 4 spaces, no tabs, no trailing spaces, Unix line ends. Lines up to 120 characters.
- Opening braces on the same line, functions too. `} else {` on one line.
- Braces on every `if`, `else`, `for`, `while` and `do`. `case` labels level with their `switch`.
- One statement per line, and no more than one blank line in a row.

## One part of the game, one file

A file holds one enemy, one screen or one system, in the game's address order, and is named for it: `moth_f1.c`,
`title.c`. Functions not decompiled yet are marked where they belong. A new function goes next to its neighbours:
`python tools/where.py 0x5C99C0` shows them and their file.

A part too big for one file is split where the game itself splits it, and each file is named for what it holds:
`zombie_attacks.c`, not `zombie_2.c`. Numbered files are left over from an earlier stage, and the checks refuse new ones.
Code whose part nobody knows yet is in `not_sorted_yet`. If you work out where some of it belongs, move it there and run
`python -I tools/signs.py`.

## Inside a file, in this order

1. `// cc: <compiler> <flags>` on the first line, only when the file needs its own.
2. The sign that `tools/signs.py` writes: which game and which folder.
3. One block comment saying what the file holds, in game terms.
4. `#include` lines, the common header first.
5. Types, outside data, prototypes.
6. Functions, in the original order.

## Comments

- `/* ... */`. Use `//` only for lines the tools read (`// cc:`, `// src:`).
- Say what the function does in game terms, and why. Don't narrate the code.
- The comment above a function ends with two lines: `Games: Both games.` (or `File 1 only.`, `File 2 only.`), which
  `tools/game_lines.py` writes and checks, then `Versions: Japanese.`, which you write on to say what differs between
  versions. Older comments end with the games line alone (`Both games.`); both pass the check. When the name has a
  short form, a tag or a Japanese word, a tool writes a first line that spells it out (`sk_pltchange: soft keyboard, change palette.`). See [CHECKS.md](CHECKS.md#labels-over-a-functions-comment).
- Leave the original game's bugs in: `/* @bug: what goes wrong. */`.
- Anything written only to get the bytes: `/* match: what it forces, and what differs without it. */` directly above.
  Try the natural form first.
- Drafts go under `#ifdef NON_MATCHING   /* what differs */`. A mechanical translation of the assembly is not a draft.

## Names

- Functions are `System_Verb`: a capitalised word for the part of the game, an underscore, then capitalised words that
  say what it does, 40 letters at most: `Moth_LeaveWall`, `SaveScreen_Run`, `Coll_ResolveHits`. A File 2 twin may end in
  `F2` (`Card_SetUpScreenF2`). Never an address and never `_candidate`, `_maybe` or similar in the name. If you can't
  tell what it does, keep `Moth_FlyAndPerch`.
- Names that are someone else's keep their form, even when they read worse: a Capcom symbol table's name (`quorem`,
  `MWSST_GetTime`), a name the game's own text prints, a library's name and another decomp's name. Their `// src:` line
  in the symbol list says whose they are, and that line is what makes them an exception. Keep our plain explanation in
  the function's comment. So do address names (`func_005D2AF0`), names in libraries/, and `static inline` helpers that
  wrap one expression (`IdF32`).
- `tools/naming.py --check` refuses a new name that breaks this. The older names that break it are listed in
  `config/naming_allowed.txt`; the list can only shrink. `tools/naming.py --exceptions` lists the names kept in another
  form, each with its `// src:` line.
- Every function name says in the symbol list how sure it is: a `// src:` line above it with the evidence, or `guess`
  at the end of its line. [CHECKS.md](CHECKS.md#how-sure-is-a-name) explains the levels.
- Data and struct members are named only with evidence: they spread everywhere, so a wrong one costs more. Record the
  source in the symbol list (data) or a comment (members).
- Unknown data keeps its address name; unknown struct members are named by offset.

## Types and data

- Use the project's fixed-width types. No `bool`, and no C99 or C++ features the code doesn't already use.
- Decimal for what you count or measure: loop limits, array indexes and sizes, frames, distances, health. Hex for
  addresses, offsets, masks, flag bits and angles. One range uses one style: `for (i = 83; i < 88; i++)`.
- One home for each struct and prototype, in a shared header. Offsets as comments on members, size after the brace.
- Reach memory through struct members. `FIELD(p, type, offset)` and similar macros mark places where the type is not
  known or is wrong. They are there to be removed: add the member to the struct instead, and don't write new ones.
- No private copy of a struct with only the members one file needs. Add the member to the shared struct.
- Put differences between the games behind `#ifdef VERSION_F2`, as small as possible.

## Borrowed C

- Keep only the declarations the file uses, and map the other project's names in one block near the top.
- Keep licences and copyright notices.
