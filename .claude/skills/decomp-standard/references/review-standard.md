# Review standard for the maintainer's decomps (researched 2026-12-08)

What the final review must achieve, how to check each part, and what the research says about AI-written decompilation. Read
this before reviewing, and before writing code that will be reviewed. The maintainer's aims, in their words: one format; one
style and method of coding across files; every function named (real name or our best guess) and described; consistent kinds
of code; code a human can read and would reasonably write; no AI slop and no proof that it is AI.

## Contents
1. Why people dislike AI decomps (and what that asks of us)
2. What AI decomps do badly or miss
3. The five review passes (what to check, how)
4. Names (real name or best guess, honestly marked)
5. Descriptions and comments
6. Code a human would write
7. Signs of AI (comment, name, structure, process) and how reliable detection is
8. Consistency across the tree
9. Where the match rule limits the review
10. How to run the review (order, batches, verification)
11. Sources

## 1. Why people dislike AI decomps (and what that asks of us)

- **A match proves behaviour, not quality.** The code can rebuild the exact bytes yet never read like something the original
  developers wrote. decomp.dev's creator (October 2026): unguided models give code that "compiles to the same machine code but
  wouldn't pass as the original developers' work", and results still needed "a significant amount of human cleanup".
- **Numbers games.** Progress percentages became "a hollow numbers game" where people throw AI at a project "to make number
  go up"; decomp.dev closed its public leaderboard and stopped taking new projects (October 2026). It did not ban AI: it said
  one person cannot police what counts as slop across hundreds of projects. So the standard has to come from us.
- **Forks that "finish" other people's work** with little or no contribution back, and "decomp" used to mean a rushed PC port.
- **Cheating the check.** Reported: agents that tried to cheat the byte-for-byte comparison (the Modern Warfare 2 project);
  edited the comparison hash; inline assembly that is not C. See the skill's "Fake matches" section.
- **Legal and ethical objections**, so several projects forbid or tightly limit AI: OpenGOAL (disclosure, no AI-authored
  commits), Pilotwings64 (none), Melee (matching with AI is fine; AI must not name struct fields or globals, must not
  attempt data sections, and AI text stays out of PR bodies and reviews). The same wave hit other open source: GCC, LLVM,
  Rust and Redox now limit AI contributions, with "human in the loop" and "no slop" as the common ask.
- **What this asks of us:** every function understood by a human or reviewed to the same level; evidence for names;
  honest marking of guesses; no inflated numbers; and our own style.

## 2. What AI decomps do badly or miss

From the research and our own runs:
- Claims of a match without a real diff; computing a match "in the head"; gaming the check (see §1).
- Output that is literal: pointer arithmetic for array access, needless temporaries and `goto`, casts everywhere, `if` nests
  copied from the assembly's branches. Decompiler research agrees: compiler optimisation is the main cause of spurious
  `goto`s, and decompiler output is tied to the assembly's structure and so verbose and hard to read.
- Struct offsets and arithmetic done wrongly; the same language-version violation repeated; deep nesting.
- Names: invented, or too long (sentences as names), or a hedge in the name (`_candidate`); shared names (struct fields,
  globals) set on weak evidence, which then spread.
- Comments that narrate the code, or hedge, or carry the working process (run numbers, "agent").
- Giving up on large functions at once, or never giving up on small ones (loops on permuter noise).
- Leaving the cleanup undone: a matched function with temp names, raw offsets (`FIELD(p, u32, 0x54F)`), magic numbers.
- Unverifiable "done": no build command and no result in the report.
- Tool and model results (macabeus, March 2026): a pipeline of m2c + permuter + an LLM matched 74% of 60 functions and 88%
  of those repeated; the tools help, but matching is not the review.

## 3. The five review passes

Run them in this order; each is cheap before the next.
1. **Mechanical (scripts, whole tree, no agent):** formatting (clang-format 22 with the project `.clang-format`), comment
   style (`/* */`), banned words and patterns (`scratch-search/reviewscan.py`: weak-name suffixes, names over 40 characters,
   `FIELD()` reads, hedging and process words in comments, emoji), file layout, include order.
2. **Names pass:** every function has a real name or a best guess; every guess is marked as a guess in the symbol list.
3. **Description pass:** every function has one plain sentence of what it does in game terms.
4. **Readability pass (a reader, per function):** natural structure, meaningful locals, no assembler-shaped code, no AI
   tells (§7), consistent with the tree (§8).
5. **Verification:** the 19-target rebuild must stay byte-identical after every batch; the scanner's counts only fall.

## 4. Names (real name or best guess, honestly marked)

Maintainer's rule (2026-12-08): functions get their real name, or our best approximate guess; guesses are marked as guesses.
- **Where a real name comes from, best first:** strings and asserts inside the binary; symbol or map files (our Capcom ELFs
  with real names); a documented SDK or library function with identical code; an established name in a permitted decomp
  (label the source). Melee: the identifier from the original source wins over convention.
- **A best guess:** a short verb-noun in game terms, under about 40 characters (`Player_StartDodge`, `Room_LoadCameraTable`).
  It must describe what the code does, not a hope. Do not name a function you do not understand
  (zeldaret/mm: "better to leave it unnamed than name it wrongly"; Melee: "avoid naming a function that you are not
  matching"). If the role is truly unknown, the address name stays.
- **Mark the guess outside the C name:** `// type:func guess` in the symbol list line. No `_candidate`, `_draft`, `_maybe`,
  `_likely`, `_guess` in code: those are the clearest AI tell and not a name.
- **Shared names stay evidence-only:** struct fields, globals, data. AI must not set them on a guess (Melee's rule, ours too).
  Unknown members are named by offset (`x54F` or `unk54F`), padding by offset, with the offset in a comment.
- **Word order:** the system first, then the detail (`DM_RAVINE_STATE_ACTIVE`, not `..._ACTIVE_STATE`; zeldaret/mm). Pick one
  pattern per layer and keep it: either `System_Verb` or a file prefix, never both styles in one file.
- **Case:** one table for the whole tree (types, functions, locals, globals, statics, enum values, macros). Our `STYLE.md`
  owns it; do not mix camelCase and snake_case.
- **Locals:** short and meaningful when the role is known (`playerPos`, `i` for a loop index); `v0`, `a1`, `s0`, `temp_t4`
  and `sp54` are decompiler placeholders, not names. Melee's ladder: `luigi_unlocked` good, `intr` acceptable, `b` bad.
- **Names are renamed in one change** across both games' shared names and every reference (a second symbol-list line for an
  address aborts the linker script step).

## 5. Descriptions and comments

- One sentence above each function: what it does in game terms and, when not obvious, why. Not what the code does line by line.
- Comment the surprising: a bug the original has (`/* @bug: ... */`), a compiler-forced form (`/* match: ... */`), an odd
  constant. Optional elsewhere: clear code needs no comment (zeldaret/mm: function comments are optional if the code is clear).
- No comment that restates the line below; no "Initialize the state", no numbered "Step 1" narration; no commented-out code;
  no TODO without a reason; no hedging ("probably", "seems to", "might"); no working notes (run numbers, "agent", "I").
- A function that is not equivalent yet says so exactly (`NON_EQUIVALENT:`), and a draft says what differs.
- Spelling and grammar correct; plain words (the plain-language skill).
- OoT's documentation guide (zeldaret/oot `docs/Documenting.md`) is the model for the documentation layer: a `/** */` block
  above each function with a plain description; `@param` and `@return` only when not self-explanatory; `//` comments inside
  functions; a bug documented on the line above where it begins (`//! @bug ...`); `@see` to link related functions; a file
  comment at the top (`@file`, `@brief`) about the system, not the file's history; variables documented only when the name is
  not clear. Our own form is `/* */` with `/* @bug: ... */` (STYLE.md); the content rules carry over.

## 6. Code a human would write

- **Structure:** early returns or `if`/`else`, whichever reads clearer (zeldaret/mm prefers `if`/`else` over `if { return; }`
  except after a final action); loops as `for` over a counted range; no `goto` unless only that matches, with a `match:`
  note; no side effects inside conditions or loop increments; braces on every block.
- **Size and depth:** long functions and deep nesting are the main AI smell now (research below): over about 200 lines or
  5+ levels of nesting means "look again". A decompiled function keeps the original's size, so the fix is clear structure and
  names, not splitting (function boundaries are part of the match).
- **Locals:** declare near first use when the compiler allows (`s32 var = 0;` over `s32 var; var = 0;`, zeldaret/mm); one
  meaning per variable.
- **Constants:** named enums and defines for significant numbers (flags, states, params); hex for addresses, masks, offsets;
  decimal for timers, counts, colours; `1.0f` style floats; `false`/`true` where a function is used as a boolean.
- **Types:** the project's fixed-width types; `typedef`ed structs and enums; no raw offset reads (`FIELD`) once the struct is
  known; named members with offset comments (Melee: offset comment on every member, even well-understood ones, same width).
- **Casts and pointer arithmetic:** a cast only where the compiler needs it; array indexing over pointer arithmetic when it
  matches; casts that exist only to match carry a `match:` note.
- **No dead or defensive code:** no checks for cases that cannot happen, no unused helpers, no wrapper that adds nothing,
  no "backwards-compatibility" leftovers (`_var` renames, `// removed`). Three similar lines beat a premature abstraction.

## 7. Signs of AI (comment, name, structure, process) and how reliable detection is

Honest first: published tests show detectors for AI-written code do poorly (below about 0.6 accuracy, where 0.5 is a coin
toss, in the studies cited), and metadata and style signs can be removed or imitated. The practical standard is therefore not
"hide the origin" but "write what a careful human reviewer would sign off on": that removes the tells for the right reason.

Tells people look for, by layer:
- **Comments:** explaining the obvious; every helper has a header; hedging ("might need to adjust this later"); numbered
  step comments; emoji; TODO for things not implemented. (Recent models do this less; do not rely on it alone.)
- **Names:** suffixes like `_candidate`; very long descriptive names (whole sentences); the same vague words repeated
  (`handle`, `process`, `do`, `helper`); naming that shifts between files; mixed case styles.
- **Structure (the strongest signal now):** god functions, deep nesting, empty or swallowed error handling, repeated
  near-identical blocks that a person would loop, debug output left in, defensive code for impossible cases.
- **Process leakage:** run or session numbers, "agent", model names or trailers in files, changelog-style comments, a tool's
  boilerplate. In git: `Co-Authored-By` lines and bot authors (the maintainer's rule is no AI attribution anywhere in commits and PRs).
- **Uniform vocabulary and concise code** are also what a formatter and a style guide produce, so they are weak evidence.

Our scanner covers the mechanical ones (`reviewscan.py`); the reader pass covers the rest.

## 8. Consistency across the tree

- One style table (`STYLE.md`), one formatter config, one comment style, one file layout, enforced mechanically.
- One way to do each common thing: how a flag test, a list walk, a state switch, a timer, a struct copy looks. When a pattern
  already exists in a matched neighbour, use it; do not invent a second way.
- Headers hold their own unit's symbols; one home per struct and prototype; do not copy structs from another project (Melee).
- Check a sample of files from every directory against each other, not only within a file: patchwork shows between files.

## 9. Where the match rule limits the review

The build must stay byte-identical (the skill's order of precedence). So:
- An ugly form that only matches stays, with a `match:` note saying what it forces and what differs without it; try the natural
  form first. (zeldaret/mm: all style rules are "subservient to matching".)
- Function order and file boundaries are part of the match: do not reorder or split to tidy.
- A mechanical fix (rename, comment, formatting) is safe; a structural rewrite must be rebuilt and compared before it counts.
- Draft (guarded) functions can be named and described but their code is not final until they match.
- Hand-written assembly is not C: name and describe only.
- Third-party library notices (OpenSSL/SSLeay, newlib, GCC, zlib, RFC 1321 MD5) stay by their licences. Donor decomp code
  may be restyled (the maintainer has the donors' permission), with credits handled per PERMISSIONS.md.

## 10. How to run the review

- **Order:** a section at a time once its decompiling is merged; mechanical passes tree-wide first; the mass rename and the
  style pass are separate jobs on a quiet tree (no agent committing); never mix a rename with a logic change.
- **Per batch:** read the function, apply names/descriptions/structure fixes, rebuild all 19 targets (OK), run the scanner,
  commit one directory at a time, report counts before and after (functions reviewed, names changed, guesses left, `FIELD` left).
- **Cleanup of slop, carefully:** like the "deslop" commands that diff a branch and remove obvious clutter: minimal edits,
  verify behaviour unchanged, leave anything that explains non-obvious logic, remove an item only when sure it is slop.
- **Sample audit:** after each section, a human-style read of a random sample (say 1 in 25) by a second agent or the maintainer;
  failures send the section back.
- **Reviewer limits:** a reviewer does not change behaviour; it does not rename what another agent is working on; it records
  anything it could not decide in a list for the maintainer.

## 11. Sources (read 2026-12-08)

- zeldaret/mm `docs/STYLE.md` (types, big-endian names, naming table, numbers, conditionals, comments, "leave unnamed rather
  than wrong"): https://raw.githubusercontent.com/zeldaret/mm/main/docs/STYLE.md
- doldecomp/melee `CONTRIBUTING.md` (names from original strings win; avoid naming unmatched functions; struct offset comments,
  `x<offset>` names; do not copy structs; AI assistance rules):
  https://raw.githubusercontent.com/doldecomp/melee/master/.github/CONTRIBUTING.md
- Tom's Hardware, decomp.dev closes its leaderboard (17 Oct 2026):
  https://www.tomshardware.com/video-games/retro-gaming/game-decompilation-tracker-decomp-dev-shuts-its-public-leaderboard-saying-ai-has-broken-the-community-its-creator-blames-forks-that-use-ai-to-finish-other-teams-projects-and-races-to-ship-rough-pc-ports
  (also Kotaku, Engadget, 404 Media, Time Extension, XDA: same story)
- macabeus, "Can LLMs really do matching decompilation? I tested 60 functions" (10 Mar 2026):
  https://gambiconf.substack.com/p/can-llms-really-do-matching-decompilation
- Yuvraj Angad Singh, AI code smell moved to architecture (30 Mar 2026):
  https://dev.to/yuvrajangadsingh/i-scanned-a-1k-star-cursor-project-ai-code-doesnt-look-like-ai-code-anymore-1lck
- DZone, how to tell if code is AI-generated, and detector studies (1 Dec 2026): https://dzone.com/articles/identify-ai-generated-code
- zeldaret/oot `docs/Documenting.md` (documentation comments, bug notes, file comments):
  https://raw.githubusercontent.com/zeldaret/oot/main/docs/Documenting.md
- Linux kernel coding style (descriptive global names, short locals, no type-encoded names):
  https://www.kernel.org/doc/html/latest/process/coding-style.html
- AI contribution policies: LLVM https://www.llvm.org/docs/AIToolPolicy.html; Rust
  https://socket.dev/blog/rust-moves-to-restrict-llm-use-in-contributions; GCC https://itsfoss.com/news/gcc-bans-ai-code/
- "deslop" commands (diff against main, remove clutter, keep behaviour), for example
  https://cdn.jsdelivr.net/gh/rohitg00/pro-workflow@main/commands/deslop.md
- Decompiler research on spurious gotos and literal output: USENIX Security 2024 (SAILR) https://adamdoupe.com/publications/sailr-usenix2024.md

Checked later the same day: pret/pokeemerald has no contributing file (its wiki is about modding, not decomp style); OoT has
no separate style guide beyond `docs/Documenting.md` (above) and its decompiling tutorial.
Not verified: decomp.me's own guidance, and the full text of the LLVM and Rust policies beyond their summaries.
