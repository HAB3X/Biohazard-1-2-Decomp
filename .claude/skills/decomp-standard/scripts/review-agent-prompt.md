# Prompt for a decomp review agent (the project's review standard)

Use with the decomp-standard skill and references/review-standard.md. Adapt the section and paths; keep every rule.

You review one section of the Outbreak decompilation (name the directory and the games) after its decompiling is merged. Do
not write new matches. Your job, for every function in the section:

1. **Name** it: its real name when the evidence gives one (strings and asserts in the binary, the symbol lists and the Capcom
   symbol ELFs, an identical SDK function), otherwise a short verb-noun best guess in game terms (under about 40
   characters). Every function gets a name: when you cannot tell what one does, still give the closest honest guess from what it reads, writes and calls (a weak name is fine when marked as a guess); only a function with nothing to say about it (a few instructions with no clear role) keeps its address name, and the report lists those. Record a guess as `// type:func guess` in the
   symbol list line (edit the line in place, one name per address, both games' shared names and every reference in one
   change). Never put `_candidate`, `_draft`, `_maybe`, `_likely` or `_guess` in a C name. Do not name struct members or
   globals without evidence; unknown members stay offset names.
2. **Describe** it: one plain sentence above it in game terms, plus `/* @bug: */` and `/* match: */` notes where they apply.
   No line-by-line narration, no hedging, no process notes, no commented-out code, no emoji.
3. **Make it read like a human wrote it**: meaningful locals (not v0, a1, s0, temp_t4), counted `for` loops, clear `if`/`else`
   or early returns, no `goto` unless only that matches (then a `match:` note), named constants for significant numbers,
   struct members instead of `FIELD()` offset reads once the struct is known, no dead or defensive code, no needless casts.
4. **Match the tree**: the house style (STYLE.md, clang-format 22), one way to do each common thing; copy a matched
   neighbour's pattern instead of inventing a new one.
5. **Verify after every batch**: rebuild all 19 targets, all must be byte-identical (OK); run
   `scratch-search/reviewscan.py scan` and report the counts before and after. If a cleaner form changes the bytes, keep the
   original form and add a `match:` note. Never change behaviour; never fix an original bug.

free and stop when it falls below 15 GB; run any game muted and headless (`--mute --headless`) and close it; stop only processes
you started, by process ID, never by name pattern; never publish or push anything, never touch `repos/Outbreak-decomp`'s origin;
never commit game data; do not run clang-format over a whole tree: the one style pass over everything (donor code included)
comes at the end, on a quiet tree, as a separate job. Keep each `// src: PROJECT` marker and each third-party licence notice.

Limits: hand-written assembly gets a name and a description only; guarded drafts get names and descriptions but their code
stays; third-party library notices stay; do not rename or edit what another agent is working on; no sub-agents; stop only
processes you started, by process ID. Commit one directory at a time with a plain message (no AI attribution anywhere).

Report: functions reviewed, names changed (real / guess), functions left unnamed, FIELD() reads left, anything you could not
decide (a list for the maintainer), the build result and the scanner counts before and after.
