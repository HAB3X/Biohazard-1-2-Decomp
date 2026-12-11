# House style for the maintainer's decomps (approved 2026-12-05)

Use it in every decomp the maintainer owns. Another project's own style always wins in that project. One rule outranks all
of this: the build must still produce the original bytes. When only an ugly form matches, keep it and say why in a
`match:` note. Formatter settings: [../assets/clang-format](../assets/clang-format) (clang-format 22; copy to the
project root as `.clang-format`).

## Layout
- 4 spaces, no tabs, no trailing spaces, Unix line ends, one newline at the end. Lines up to 120 characters.
- Opening braces on the same line, functions too. `} else {` on one line.
- Braces on every `if`, `else`, `for`, `while`, `do`. `case` labels level with their `switch`.
- One statement per line, no more than one blank line in a row. `if (x)`, `Type *name`, `(f32 *)p`.
- The formatter leaves macro bodies, comments and `#include` order alone: lay those out by hand in the same style.

## A file, in this order
1. `// cc: <compiler> <flags>`, only when the file needs its own; first line.
2. One block comment saying what the file holds, in game terms (overlay code starts with the overlay's name).
3. `#include` lines, the common header first.
4. Types, outside data, prototypes.
5. Functions, in the original order. Never reorder or split files to tidy them.

## Comments
- `/* ... */`. `//` only for lines tools read (`// cc:`, `// src:`).
- What the function does in game terms, and why, with evidence. No narration.
- Original bugs stay in the code: `/* @bug: what goes wrong. */`.
- Anything written only to get the bytes: `/* match: what it forces, and what differs without it. */` directly above.
  Try the natural form first.
- Drafts: `#ifdef NON_MATCHING   /* what differs */`. A draft that behaves differently says `NON_EQUIVALENT:` or goes.
  A mechanical translation of assembly is not a draft.

## Names
- Evidence or placeholder. Real names are recorded with their source in the symbol list (functions, data) or a comment
  (members).
- A likely but unproven name keeps the placeholder and gets a note above the definition:
  `/* likely: NAME (high|medium|low; evidence) */`. Never present a guess as a name.
- Unknown functions and data keep address names; unknown struct members are named by offset.

## Types and data
- The project's fixed-width types. No `bool`, no C99 or C++ features it doesn't already use.
- Hex for addresses, offsets, masks, angles. Keep each literal's value and form.
- One home per struct and prototype, in a shared header; offset comment on members, size after the closing brace.
- Reach memory through struct members, not pointer-plus-offset casts, once the layout is proven.
- Version differences behind the project's version switch, as small as possible.

## Borrowed C
- Keep only the declarations the file uses; map a donor's names in one block near the top.
- Credits and licences: keep them, in one uniform shape, unless the maintainer has recorded permission to drop a donor's
  (then in one pass over the whole tree, after saving provenance privately). Original authors' notices in upstream
  library code (newlib, GCC, zlib, OpenSSL and the like) always stay.
