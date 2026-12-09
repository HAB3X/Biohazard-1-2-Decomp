---
name: decomp-standard
description: >-
  The standard for ALL decompilation work. Use it whenever a task touches a game decompilation: decompiling or matching
  functions, porting C from another decomp or decomp.me, naming functions, structs or data, NON_MATCHING drafts,
  reviewing or merging decomp code, writing decomp agent prompts, publishing a decomp or a shared-function library
  (Outbreak or any other), even for one small function.
  It prevents AI slop: unverified match claims, fake matches, invented names, gamed verification and unreadable code.
---

# Decompilation standard

## The mission

Reconstruct source that the original toolchain turns back into the original bytes, that a person can read and build on,
and that claims no more than the evidence shows. This is preservation and research. Slow, correct and honest beats
fast, plausible and wrong.

A byte match is the floor, not the goal. Community complaints about AI decompilation are about code that matches and is
still worthless: unreadable, invented names, compiler tricks nobody would write ("fake matches"). Details and sources:
[references/research.md](references/research.md).

## Order of precedence

1. Byte-exactness and honesty about it.
2. The target project's own rules (STYLE.md, CONTRIBUTING.md, licence, AI policy).
3. This standard.
4. Readability preferences. Readability never overrides byte-exactness: when only the ugly form matches, keep it and
   say why in a comment.

Porting, reimplementation and PC features are separate tasks (the `perfect-code` skill covers them). While
decompiling, add no features, no modern data structures, no library calls for hand-written loops, no new helpers,
abstractions, types, tests or build changes unless asked.

## Before writing code

- Read the project's STYLE.md / CONTRIBUTING.md / decompiling doc and two or three good source files. Follow them
  exactly; one naming scheme per file.
- Check the project's **AI policy and licence**. Some projects ban AI-written code, some require disclosure. Never
  contribute where it is banned. Where disclosure is required, tell the maintainer and let them decide; never hide it.
- Check the function isn't already done: in this tree, on other agents' branches, or in borrowed C elsewhere
  (matches tables, decomp.me, other decomps).
- Clean room: no leaked source, no leaked SDKs. GPL or unlicensed code is reference only unless the maintainer has recorded
  permission (write it in the project's permissions file with date and their words).

## Definition of done

A function is **matched** only when the original compiler and flags produce its original bytes **and the project's
full build passes for every target and version**.

- A per-function diff is a fast filter, not proof: it masks relocated fields, so a wrong symbol or a struct offset
  that differs in another game version can pass it. The full build decides.
- After a header or struct change, force a rebuild of everything that includes it before trusting an OK.
- "Compiles", "looks right", "matches in the scratch", an agent's report and a fuzzy percentage are not done.
- Reading assembly and concluding it matches is never verification. Run the tool and read its output.

**Never touch the judge.** Do not change checksums, target asm, reference binaries, the diff or build tool, masks,
progress counters or generated files to get a pass. If a command is blocked, do not recreate it another way. (An
agent has been caught changing the comparison hash to force a match.) Skip lists, ignore lists and NON_MATCHING guards
are allowed only with the real reason written beside the entry, never to flatter a count.

## Fake matches: refuse them

These can produce identical bytes and are not decompilation:

- assembly pasted into C: whole-function `asm`, `.word`/`.byte` opcodes for ordinary instructions, byte arrays run as
  code. Allowed only for instructions the compiler cannot emit (VU0, COP0, `ei`/`sync` and similar), as small as
  possible, with a comment saying why;
- code that depends on memory layout, out-of-bounds access, undefined behaviour or falling into the next function;
- permuter output kept as is: pointless `do {} while (0)`, reused unrelated variables, nested assignments;
- register pins, empty asm barriers, odd pragmas or `goto` loops **used only to push the compiler**, when a natural
  form has not been tried. If such a trick is really the only match, keep it small, mark it
  `/* match: <what it forces and why> */`, and list it in the report for review.

Test: could a developer of that era plausibly have written this? If not, say so in the report.

## The park rule (maintainer, 2026-12-08)


## When it won't match

- Try structurally different ideas (loop shape, variable widths, declaration order, statement order, signature,
  compiler build for that file). Change one thing at a time and note what each attempt showed.
- Keep a budget (it replaces perfect-code's two-attempt stop for matching, where repeated tries are normal): at least 3 distinct approaches; stop after about 10 attempts with no improvement, or the project's
  limit. Progress on the diff earns more attempts; repeating the same idea does not.
- Many functions failing the same way means a toolchain problem (flag, compiler build, assembler): fix that, then
  re-check everything.
- Use the permuter only near a match (about 95%+), on the CPU, and rewrite its result into plausible code.
- Then either **delete** the attempt, or, only if the project keeps drafts, leave it under its guard
  (`#ifdef NON_MATCHING`) so the original asm still builds, with one line saying what differs. A draft must behave
  like the original; if it doesn't, mark it `NON_EQUIVALENT` or delete it. Never leave unmatched code in the matching
  build. Starting clean beats patching code that is shaped wrong.

## Names: evidence or placeholder

- Real names need evidence, cited beside the name: symbol or map file, debug string or assert in the binary, a
  documented SDK or library function with identical code, an established name in the project or a permitted decomp for
  proven-identical code, or unambiguous behaviour.
- "If you are not sure what something does, it is better to leave it unnamed than name it wrongly" (Majora's Mask).
  Don't name a function you aren't matching or haven't understood.
- **Maintainer's rule for Outbreak functions (2026-12-08):** every matched function gets its real name, or our best approximate
  guess from what the code does (a short verb-noun in game terms, under about 40 characters). The guess is recorded as a
  guess in the symbol list comment (`// type:func guess`), never in the C name: no `_candidate`, `_draft`, `_maybe` or
  `_likely` suffixes, which read as AI output. This applies to functions only; struct fields, globals and other shared
  names below stay evidence-only. Each function also gets a one-sentence game-terms description above it.
- **Struct fields, globals and other shared names** spread everywhere: never name them on a guess. Propose them in the
  report with evidence; mark guesses as guesses.
- Placeholders follow the project (`func_XXXXXXXX`, `D_XXXXXXXX`, `unkXX`/offset names, padding by offset). Add a
  comment saying what it observably does ("copies 16 bytes from D_... into a0"), not a story.
- **Renames are per overlay.** Overlays load at the same addresses, so match a rename by (program, address), never by address alone, and never apply one program's names to another's code.
- Names borrowed from another game stay labelled with their source. Another game's address placeholder is never a
  name here.

## Types, structs and layout

- Era- and project-correct types (`s32`/`u8` where the project uses them; no `bool`, `auto`, C++ or C99 features it
  doesn't use). Hex for addresses, offsets, masks and angles; keep literals' exact value and form.
- One home per struct and prototype: shared headers, offset comments on members, unknown members named by offset.
  Never copy a struct from another project without checking every offset against this binary. Version differences go
  behind the project's version switch.
- Keep function order and translation units as the original had them; statics stay file-local; don't invent files.
- Keep the original control flow (single exit, odd counters, `do`/`while`, `goto` the code truly has). No cleanup that
  changes shape.

## Readability and followability

- Comments say why and what it means in game terms, with evidence; never narrate the code. Record original bugs as
  bugs (`//! @bug`), don't fix them.
- After matching, do a **cleanup pass**: turn pointer arithmetic into struct access, throwaway temporaries and
  match tricks into natural code, one function at a time, re-verifying each. Clean matches make better templates.
- **Borrowed C**: keep only the declarations the file needs (no pasted decomp.me context dumps or whole donor
  preambles), use shared headers, map donor names in one obvious place, keep licence and credit lines (donor credits may go only when the maintainer records the authors' permission;
  upstream library notices such as newlib, GCC, zlib or OpenSSL stay, and provenance is kept privately). Cosmetic edits
  only to the function body (names, formatting, comments); anything else makes it new work. Rebuild after every edit.
- A newcomer must be able to follow the repo: what it is and what it isn't, legal notice (no assets; bring your own
  disc), setup that ends in one build command and an OK, layout, compiler versions, how to decompile one function,
  naming rules, a glossary of module abbreviations, progress generated by a tool (never typed).

## The review standard (read before reviewing or writing reviewable code)

The maintainer's aims for the finished decomp: one format; one style and method across files; every function named (real name
or an honestly marked best guess) and described; consistent kinds of code; code a human would read and reasonably write;
no AI slop and no tells. [references/review-standard.md](references/review-standard.md) holds the five review passes, the
naming, description and readability rules, the AI tells and how reliable detection is, why the community dislikes AI
decomps (decomp.dev closed its leaderboard over AI "slop", October 2026), where the byte-exact rule limits the review, and
how to run it. Agents writing new code follow it from the first commit; the reviewer agent starts from
[scripts/review-agent-prompt.md](scripts/review-agent-prompt.md).

## Make it one codebase: rewrite what you touch

In the maintainer's decomps, all code reads as one project, whoever wrote or donated it. The style is
[references/style.md](references/style.md) (a project's own style wins in someone else's project; never restyle
another project's files).

- **All new C** follows the style from the first commit.
- **Every file you touch** is brought up to it, and up to best practice, in the same task: layout, file order, comments,
  `match:` and `likely:` notes, struct members instead of offset casts, shared types moved to their one home, borrowed
  preambles trimmed, narration and leftovers removed, names added where there's evidence.
- **Best practice never changes the program.** Rewrite for clarity one file or function at a time and rebuild every
  target; if the bytes differ, the original form wins. No new behaviour, features or fixes to original bugs.
- **Existing untouched code** is converted by a review pass the maintainer asks for, and formatted tree-wide by script in
  one commit, only when no parallel branches are open (otherwise every branch conflicts).
- **Run the formatter** only after a check shows formatted files compile to identical objects (and the full build
  passes). Until then, follow the style by hand.

## Planning a decompilation, port or extension project

Plan in phases, each ending in a check a machine can run.
Specific rules for this type:
- Do not make the decomp's last 5% the gate for everything after it. A port that keeps a recompiled fallback can start
  while the tail is open. Define "decomp finished" in writing (matched, or final push done and recorded).
- Order of work: verifier and build first, then port-needed and easy functions, then the rest; review passes follow
  sections as they finish; the hard tail runs beside later phases with 2 or 3 agents.
- Each phase has a gate with a command whose output proves it (full build of every target, counts per target, no
  lost function).
- Plan by the scarcest resource (weekly credits, then machine load), not by the number of agents. Record credits per
  unit of progress each week and project the finish from it.

## Working with agents and branches

- One owner per file; commit each verified unit at once; state, give-ups and learned compiler habits live in files.
- Every agent prompt includes this standard, the definition of done, what it must not touch, and that it may not
  spawn agents. Check an agent's diff and the build yourself before repeating its claim.
- Agents share one machine: tell them to stop only process IDs they started, never by name pattern (`pkill`,
  `killall`), because the pattern also hits another agent's build or formatter run.
- Give tools loud, clear failure messages. Enforce hard limits with hooks or scripts, not prompt wording.
- Work on branches in your own checkout; the integrator merges. Never rewrite history. Never make a rival fork to
  "finish" someone's project, and never mass-produce to climb a leaderboard: contribute through their review, in
  reviewable pieces, with a human who understands the code. Don't post AI-written PR text or reviews where not wanted.
- Keep generated assembly, extracted data and game files out of git.

## Report format

For each function: name or address, matched / draft / untouched, compiler and flags, how it was verified (command and
result), any match trick, any proposed name with evidence. For a batch: per-target counts before and after from the
build, the full-build result, what is unresolved and what would help, and anything not verified. Keep the log in the
project (commit message or worklog) so the claim can be re-checked.

## Checklist before saying "done"

- [ ] Full build passes for every target and version, after the last edit
- [ ] No fake match; any trick is marked and listed
- [ ] Nothing about verification was changed to get the pass
- [ ] Every real name has evidence; guesses are labelled or still placeholders
- [ ] Every file touched follows the house style (references/style.md) or the project's own; no narration comments,
      preamble dumps, offset casts where the layout is proven, or dead code
- [ ] Every function you wrote or touched has a real name or a best-guess name (guess marked in the symbol list, never in
      the C name), a one-sentence game-terms description, meaningful locals, and none of the AI tells in the review standard
- [ ] Drafts are guarded, behaviour-equivalent and say what differs
- [ ] Credit, licence, permission and AI-policy rules met; no game data
- [ ] Only the assigned files and what they require changed

## More

- [references/style.md](references/style.md): the maintainer's house style; formatter settings in assets/clang-format.
- [references/review-standard.md](references/review-standard.md): the review: passes, names, descriptions, readable code,
  AI tells, why people dislike AI decomps, limits of the match rule, how to run it (researched 2026-12-08).
- [references/research.md](references/research.md): what makes good and bad decomps, AI failure modes, exemplary
  projects, existing AI decomp skills, sources.
- Compiler techniques live in each project's notes; keep adding there, not here.

## Works with
- `perfect-code`: general code discipline under every decomp change.
