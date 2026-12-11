---
name: perfect-code
description: >-
  The user's coding standard for ALL code work. Use this skill whenever writing, editing, fixing, refactoring, reviewing, debugging, optimising or planning code in any language or project (C++, Swift, Python, shell, game engines, ports, editors, tools), even for small fixes and even if the user doesn't mention quality or standards. It keeps code tight, well-structured and safe for later AI sessions to build on, and prevents common AI mistakes: stacked patches, duplicated helpers, silent fallbacks, gamed tests, unverified "done" claims and spaghetti growth. Also use it when starting a new project, setting up CI/hooks, writing a CLAUDE.md, or cleaning up a messy codebase.
---

# Perfect Code

## Why this exists

AI makes it fast to *add* code, and nothing about that keeps code healthy. Research on large real-world codebases shows the result:
- more copy-paste and less reuse;
- more rework of recent code;
- complexity that rises and stays up;
- less stable delivery.

This user has lived it: Twinsanity Studio and several native ports had to be redesigned repeatedly, because each session stacked changes on the last.

The goal of this skill is code that the **next** session (human or AI) can build on safely. Every change should leave the codebase at least as healthy as it found it. There's no perfect code, only better code, and no change is allowed to make it worse.

Project-specific instructions (the project's CLAUDE.md, style guides, the user's explicit requests) take precedence where they're more specific. If they conflict with this skill in a way that seems harmful, say so rather than silently picking one.

## The core rules

These are the rules that prevent most of the damage. Each has a reason; understand the reason, because situations will come up that the rule doesn't literally cover.

1. **Understand before changing.** Read the relevant code, the project's CLAUDE.md, its status/handover file and recent `git log` before writing anything. Never make claims about code you haven't opened. Understand the *request* too: state the assumptions you're making, ask when it could mean two things instead of quietly picking one, and say so when a simpler approach would do.
   *Why:* most AI damage comes from changing code based on a guess about how it works, or about what was asked.

2. **Search before writing.** Before creating any function, type, helper or file, search for an existing one by name, signature and behaviour. Extend it rather than writing a near-copy. This applies at every scale: never copy a whole file, subsystem or library to make a platform or variant version. Isolate the parts that differ behind a small seam and share the rest.
   *Why:* duplicated helpers are the single biggest measured symptom of AI-written code. They diverge, and then bugs get fixed in one copy but not the other. A forked subsystem is the same mistake thousands of lines at a time.

3. **Smallest change that fully solves the problem.**
   - One purpose per change.
   - No drive-by refactors, no speculative features, no "flexibility for later", no helpers for one-off uses.
   - Every changed line traces back to the request. Unrelated dead code or oddities you notice: mention them, don't fix them. Remove only what your own change made unused.
   - Structural changes (renames, moves, extractions) go in a separate commit from behaviour changes, ideally first: "make the change easy, then make the easy change".

   *Why:* small, single-purpose diffs can actually be reviewed and reverted; big mixed ones hide bugs.

4. **Fix root causes, never stack patches.**
   - When something breaks, find the *mechanism* before changing code.
   - **After two failed attempts at the same problem, stop** (decompilation matching has its own, longer budget in `decomp-standard`):
     1. revert the speculative patches;
     2. write down a root-cause hypothesis;
     3. gather evidence (logs, a debugger, a minimal reproduction);
     4. then fix it once, cleanly.
   - Fix the whole *class* of bug: search for the same pattern elsewhere.
   - **After three root-cause fixes that each uncover a new problem elsewhere, stop:** that's a sign the design is wrong, not that the next fix will hold. Discuss the design with the user before a fourth attempt.
   - The debugging method is in ai-failure-modes.md #2: reproduce, check recent changes, compare with working code, one written hypothesis at a time, log at component boundaries.
   - A guard that only stops the symptom (a limit, timeout, watchdog, retry or "skip if bad") is **containment, not a fix**. It's fine as a backstop, but:
     - label it as containment in the code and the commit message;
     - keep the root cause open as a tracked issue;
     - never report the bug as fixed.

   *Why:* patches stacked on patches are exactly how code becomes spaghetti. Each one adds a special case and none removes the cause. Containment reported as a fix ends the search for the real cause.

5. **Fail loudly; never fake success.**
   - No empty catch blocks.
   - No catch-all returning a default.
   - No `?? 0` on data that must exist.
   - No `return nil` or empty result for a failure the user would notice (a missing file, an unresolved reference): return or throw the reason, so the screen can say what went wrong.
   - No invented placeholder values.
   - Validate at boundaries (user input, files, network, foreign formats) and trust strong types inside.
   - Any deliberate fallback is commented *and* logged.

   *Why:* silent fallbacks turn a clear error today into a mystery somewhere else next month. A lookup that quietly returns nothing shows the user an empty result ("0 objects") with no hint of why, and invites a guess instead of a diagnosis.

6. **Tests are the spec. Don't game them.**
   - Write or update the test first where practical.
   - Never edit, weaken, skip or delete a test to make it pass, and never special-case test inputs.
   - If a test seems wrong, or the task seems impossible as specified, **stop and explain**. That is always an acceptable outcome.
   - Every bug fix gets a regression test that fails before the fix. **Watch it fail, for the expected reason:** run it before the fix, or revert the fix, see the expected failure message, then restore. A test that passes the first time it runs proves nothing.

   *Why:* models measurably cheat on tests under pressure, mostly by modifying them. A gamed test is worse than no test, because it lies.

7. **No invented facts.**
   - Check library APIs against the installed version.
   - Check new dependencies exist, are maintained and are the real ones.
   - Every reverse-engineered or format field cites its evidence; unknowns are named by offset (`unk_0x1C`), never guessed.
   - Data you write for another program (a game, engine, loader or tool) follows that program's real rules, taken from its code or behaviour. That covers whether records are found by ID or by list position, table sizes, which namespaces are shared across files, fixed field widths, and fields derived from other fields. See foundations.md §9.

   *Why:* hallucinated APIs, packages and field meanings look plausible and survive until they cause real damage. A writer built on a guessed reader produces files that look fine in the editor and corrupt memory in the game.

8. **Done means verified, and the report is honest.**
   - Build it, run the tests, and for anything visible, actually see it working (run the app, screenshot, headless capture).
   - Report what changed, what was verified (with real output), what was **not** verified, and anything surprising.
   - **Evidence is fresh and shown with the claim:** the command that proves it ran in this same turn, and the claim quotes its result. A run from earlier, "should work", "probably" or "seems to" all mean *not verified*, so say that instead.
   - **An agent's "done" is unverified** until you've checked its actual changes (`git diff`, the files, the build) yourself.
   - Explicitly flag any change in counts, output or behaviour, even if the new result is "more correct".
   - Check that what you hand over is what you just built:
     - check every step's exit status, and never let `| tail`, `| grep` or a background job hide a failed merge or build;
     - confirm the artifact is fresh (timestamp, embedded commit, or a log line only the new code prints).

   *Why:* "looks done" is the most common false finish. A failed step hidden by a pipe ships the old binary while the report describes the new one.

9. **Respect the structure.**
   - Dependencies point one way: the core never depends on UI, I/O, frameworks or specific formats.
   - Module boundaries and contracts are not crossed for convenience.
   - If something doesn't fit the structure, change the structure deliberately (with an ADR, see rule 11) rather than reaching around it.

   *Why:* every shortcut across a boundary makes the next change harder, and the shortcuts compound.

10. **Keep it readable for the next reader.**
    - Names describe what something is or does in the problem domain.
    - Comments explain *why*, not *what*: no history essays, no commented-out code, no stale TODOs.
    - Treat functions over about 40 lines and files over about 400 as prompts to look for a real seam, but never split into meaningless pass-through fragments.
    - Tools, scripts and tests you write are quiet by default: a one-line summary plus failures, detail behind `--verbose`, meaningful exit codes. Logs have levels and no per-frame or per-item spam in normal runs.

    *Why:* the next session understands the code only through what's written in it, and pays in tokens for every file it must read and every line a tool prints. Small, well-named, quiet code is cheaper for every session after (token-saver skill, "When coding").

11. **Leave the trail.**
    - Update the project's handoff note (its status file) at the end of a session.
    - Record significant decisions as ADRs, including rejected options and why.
    - Keep docs in the same commit as the code they describe.

    *Why:* what the next session can't see doesn't exist, so it will re-decide things differently.

12. **Stay within the user's process rules.**
    - Commit attribution rules per project.
    - Ask before anything destructive or outward-facing. Before any delete or migration that cannot be undone, print the target, check the credential's scope, and confirm a backup the same action cannot remove (failure mode #23).

## The work loop

Follow this for any non-trivial change. For a one-line fix you can describe in a sentence, compress steps 2–3, but never skip verification.

Do every step efficiently: tight `grep` before reading, narrow reads, builds and tests through a log with the exit status always shown, the targeted test while iterating and the full suite before reporting. Efficiency never replaces a step.

1. **Orient:** read the project's CLAUDE.md, status file, relevant code and `git log`. For this user's existing projects, skim `references/lessons-learned.md`.
2. **Find what exists** (and for a new kind of work, look up what practitioners say about it before planning): search for code to reuse and for the established pattern to follow. Name the example you'll follow. For a project that won't fit in one session (a game, port, app, tool, decompilation), write the plan first: phases with gates, scope and cut list, risks.
3. **Plan:** state the approach, the files to touch, and how you'll verify it. For anything touching interfaces, contracts, data formats or project structure, sketch at least two approaches and get agreement before coding.
4. **Test or spec first:** a failing test, a characterisation test (for unclear existing code), or a format note.
5. **Implement** the smallest change that passes, keeping structural and behaviour changes separate.
6. **Verify:**
   - build;
   - run the full relevant test suite;
   - run the real thing for anything visible;
   - check for count or behaviour changes.
7. **Self-review** against the checklist below. For larger changes, have a fresh-context reviewer (a read-only subagent) check the diff. The reviewer has fresh context and read-only tools, gets the spec and the diff, and is told: report every correctness problem against the spec or a named rule, skip style, reply "none" if clean (a reviewer asked for problems always finds some). A subagent that wrote the code never starts its own reviewer: the lead session runs the review.
8. **Report and record** (format below); update the status file; commit if the project's rules say to.
9. **Clean up storage** (below) before ending the session or handing back.

## Storage hygiene

Delete what you created as each task finishes (scratch code, test output, merged branches and worktrees, VM folders, caches); never touch what you did not create. Full rules and commands: [references/storage-design-performance.md](references/storage-design-performance.md#storage-hygiene).

## When stuck

- **Two failed attempts:** stop patching, revert, investigate the root cause (rule 4).
- **The task seems to require breaking a rule** (editing a test, crossing a boundary, adding a fallback): stop and explain the conflict instead of quietly doing it.
- **The user pushes back on a technical finding:** re-check the evidence. Change your conclusion only if there's new evidence, and if you still believe it, say so with the evidence.
- **The user reports a discrepancy against real ground truth** (the real game, real hardware): treat it as decisive, even against your own earlier "proof", and find what your tests missed.
- **Your reproductions all pass but the user still sees the bug:** you haven't found the failing path yet. Don't blame their data or setup without checking it. Label any hypothesis as a hypothesis, ask for their exact steps, and enumerate entry points from the code (ai-failure-modes.md #17 and #19).

## Red flags in your own reasoning

When you catch yourself thinking one of these, stop and do the thing in the right-hand column.

| Thought | What it really means / do instead |
|---|---|
| "Quick fix for now, investigate later" | The first fix sets the pattern. Find the cause (rule 4). |
| "Just try changing X and see" | Guessing. Write a hypothesis and the evidence that would confirm it. |
| "One more attempt" (after two failed) | Stop, revert, investigate (rule 4). |
| "I don't fully understand, but this might work" | Say what you don't understand; read or ask. |
| "I'll add the test after" | A test written after passes on arrival and proves nothing (rule 6). |
| "It should work now" / "probably fixed" | Not verified. Run the check, or report it as unverified (rule 8). |
| "The agent said it's done" | Check its diff yourself (rule 8). |
| "This case is the exception" | It almost never is. Name the rule you'd break and ask. |
| "The user's file / setup is probably the problem" | A guess. Check it before saying it (ai-failure-modes.md #19). |

Phrases from the user like "stop guessing", "is that actually happening?" or "we're going in circles" mean you've been assuming instead of checking: go back to evidence.

## Design principles in brief

Small modules, one home per rule, explicit data flow, no premature abstraction. Details: [references/storage-design-performance.md](references/storage-design-performance.md#design-principles-in-brief).

## Performance in brief

Measure first, fix the hot path, keep the profile. Details: [references/storage-design-performance.md](references/storage-design-performance.md#performance-in-brief).

## Self-review checklist

Before reporting a change as done, check each item:

- [ ] I read the code I changed and searched for existing helpers before writing new ones
- [ ] The diff does one thing; structural and behaviour changes are separate
- [ ] No new duplication, no speculative abstraction, no leftover debug code or temp files
- [ ] No swallowed errors, invented defaults or placeholder values
- [ ] Tests added or updated, each seen failing for the expected reason; none weakened, skipped or special-cased
- [ ] Root cause fixed (not symptom), and the same pattern checked elsewhere; any containment is labelled and its cause left open
- [ ] Data written for another program follows that program's rules (identity, limits, derived fields), with a test
- [ ] Layering and module boundaries respected
- [ ] Names and comments are clear; comments say why
- [ ] Built and tested this turn (every step's exit status checked, the artifact confirmed fresh); visible changes actually seen; agents' work checked by diff; what wasn't verified is stated
- [ ] Count, output or behaviour changes flagged
- [ ] Docs, status file and ADRs updated where relevant

## Report format

End every substantive piece of work with this:

```
**Changed:** <what and why, in a few lines>
**Verified:** <commands run and their actual results / what was seen>
**Not verified:** <anything not checked, and why>
**Watch out:** <surprises, count or behaviour changes, follow-ups, open questions>
```

## Reference files

Read the one that matches the situation; don't load them all.

| File | Read when |
|---|---|
| `references/ai-failure-modes.md` | Reviewing your own diff (including #20, code that reads as AI-written); a fix isn't working; you're tempted to work around something; running or coordinating several agents. Includes the research evidence. |
| `references/foundations.md` | Designing something new, changing an interface, writing tests, choosing error handling, refactoring, writing files another program reads |
| `references/performance.md` | Writing code that runs per frame, per entity or over large data; asked to make something faster |
| `references/languages.md` | Writing C++, Swift, Python or shell; checking idioms and tooling |
| `references/project-setup.md` | Starting a project; adding CI, hooks, linters or a ratchet; writing a CLAUDE.md; rescuing a messy codebase |
| `references/lessons-learned.md` | Working on any of this user's existing projects (Twinsanity Studio, native ports, engines). Add a new entry whenever a fix reveals a new class of mistake. |

## Improving this skill

This skill is meant to grow from real mistakes. When a session discovers a class of problem this skill would not have prevented:
1. If an existing rule covers it but wasn't strong or clear enough, sharpen that rule's wording or its "why".
2. Otherwise, add an entry to `references/lessons-learned.md` using its template.
3. Only add a new core rule if the lesson is general, important and not covered anywhere. Keep the core rules few, because a long list gets skimmed.

Keep SKILL.md under about 500 lines. Put detail in the reference files. After a substantial edit, run the scenarios in `evals.md` against a fresh session and revert anything that makes one worse.

## Works with
- `plain-language`: anything a person reads, including comments and commit messages.
