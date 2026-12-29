# Style

The build must still give the original bytes. If only an awkward form matches, keep it and say why in a `match:`
comment.

## Layout

`python3 -I tools/format.py --check` lists files that clang-format 22 would change, `tools/format.py` formats them.
Library code and assembly are left alone. Settings are in [`.clang-format`](../.clang-format).

- 4 spaces, no tabs, no trailing spaces, Unix line ends, 120 characters at most.
- Opening braces on the same line, functions too. `} else {` on one line.
- Braces on every `if`, `else`, `for`, `while` and `do`. `case` level with its `switch`.
- One statement per line, one blank line at most.

After changing `.clang-format`, prove that no object changed: build, copy `build/` elsewhere, format, build again, and
run `python3 -I tools/format.py --compare OLD build`. It must print `0 differ`.

## Files

- One enemy, screen or system per file, functions in address order, named for its contents: `moth_f1.c`, `title.c`.
  `python3 -I tools/where.py 0x5C99C0` shows a function's neighbours and file.
- Split a big part where the game splits it and name each file for what it holds. The checks refuse numbered files.
- Code without a known place is in `not_sorted_yet`. After moving files, run `python3 -I tools/signs.py`.

Order inside a file:

1. `// cc: <compiler> <flags>`, only if the file needs its own
2. the line `tools/signs.py` writes
3. a comment that says what the file holds
4. `#include` lines, `common.h` first
5. types and data
6. functions

## Comments

- `/* ... */`. `//` is only for lines the tools read (`// cc:`, `// src:`).
- Above a function: what it does in the game, then the labels `Games:` and `Versions:`
  ([CHECKS.md](CHECKS.md#labels-over-a-functions-comment)).
- Don't narrate the code.
- `@bug:` marks a bug of the original game. Leave the bug in.
- `match:` marks anything written only for the bytes. Say what it forces and what differs without it.
- Unfinished C goes under `#ifdef NON_MATCHING /* what differs */`. An `#endif` closes it.

## Names

- Functions are `System_Verb`, 40 letters at most: `Moth_LeaveWall`, `SaveScreen_Run`, `Coll_ResolveHits`. A File 2 twin
  may end in `F2`.
- No address in a real name, and no `_candidate` or `_maybe`. If you can't tell what a function does, keep
  `func_XXXXXXXX`.
- These keep their form: names from Capcom's symbol tables and texts, library names, names from another decomp (each
  with its `// src:` line), address names, code in `libraries/`, and `static inline` helpers.
- Every function name has a `// src:` line with evidence, or `guess`, in the symbol list
  ([CHECKS.md](CHECKS.md#how-sure-is-a-name)).
- Name data and struct members only with evidence. Unknown data keeps its address, unknown members their offset
  (`unkB34`).

## Types and data

- The project's fixed-width types. No `bool`, no C99 or C++ features the code doesn't already use.
- Decimal for counts, sizes, frames, distances and health. Hex for addresses, offsets, masks, flags and angles.
- Each struct and prototype has one home, in a shared header. Offsets go in comments on the members, the size after the
  brace.
- Read memory through struct members. Don't add `FIELD(p, type, offset)` or private copies of a struct; add the member
  to the shared one.
- Put differences between games or releases under `#ifdef`, around whole statements or functions.

## Code from other projects

- Keep only the declarations the file uses.
- Keep licences and copyright notices.
