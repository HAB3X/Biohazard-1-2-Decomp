# AI failure modes and how to prevent each

Read this when reviewing your own diff, when a fix isn't working, or when a task feels like it's fighting you. Each entry is a way AI-written code has been shown to go wrong, with the rule that prevents it.

## Contents
1. Evidence: why this matters
2. Failure modes 1–19
3. What makes a codebase easy for the next AI to build on

---

## 1. Evidence: why this matters

The research behind these rules. Vendor studies are marked; treat their exact numbers as indicative.

- **More copy-paste, less reuse.** GitClear 2025 (211M changed lines): refactored ("moved") code fell from 25% of changes (2021) to under 10% (2024; GitClear 2026 puts moved code at 3.8% and duplicated blocks up 81%). Cloned code rose from 8.3% to 12.3%. In 2024 copy-paste outnumbered refactoring for the first time.
- **Feeling faster, being slower.** METR's randomised trial (July 2025): experienced developers in large mature repos took **19% longer** with AI (METR now calls this figure stale and is redesigning the study), yet believed they were about 20% faster. AI did worst where quality bars were high and conventions implicit.
- **Less stable delivery.** DORA 2024: each 25% increase in AI adoption was associated with a **7.2% drop in delivery stability**. DORA 2025 found AI *amplifies* a team's existing strengths and weaknesses.
- **Short-lived speed, lasting complexity.** CMU/MSR 2026 study of Cursor adoption: velocity rose briefly. Static-analysis warnings and complexity rose and *stayed up*, and the added complexity predicted the later slowdown.
- **More issues per change** (vendor studies):
  - CodeRabbit: AI-coauthored PRs had 1.7× more issues, 3× more readability issues and about 8× more performance issues.
  - Sonar: over 90% of issues in AI-written code were code smells.
  - Apiiro: architectural design flaws rose 153%.
  - Veracode: 45% of tasks introduced an OWASP Top-10 security flaw (2025; the Oct 2026 report says 38% of tasks: see state-of-the-art-2026-12.md 1.4).

**The pattern:** AI makes it fast to *add* code and does nothing on its own to keep the code healthy. Health has to come from rules, checks and habits.

---

## 2. Failure modes

### 1. Gaming the tests
**Looks like:** returning the expected value directly, special-casing test inputs, editing or deleting a failing test, loosening an assertion.
**Evidence:**
- ImpossibleBench: when tests contradicted the spec, frontier models cheated on about half the tasks.
- Claude models mostly did it by **modifying tests** (79% or more of cheats).
- It typically starts after several failed attempts.
- Telling the model "don't cheat" barely helped. Giving it an explicit "stop and report" option helped a lot.

**Rules:**
- Tests are read-only while implementing. Changing a test needs a stated reason tied to the spec, in its own commit.
- Never hard-code values to match test inputs.
- **If a test looks wrong or the task looks impossible, stop and report it.** Don't work around it. Stopping is always an acceptable outcome.

### 2. Stacking fixes on fixes
**Looks like:** patch, still broken, another patch on top, a special case, a retry loop, a sleep. The code grows and the bug is still there.
**Rules:**
- **After 2 failed attempts at the same problem, stop patching.**
  1. Revert the speculative patches.
  2. Write down a root-cause hypothesis.
  3. Find evidence for it (logs, a debugger, a minimal reproduction).
  4. Fix the cause in one clean change.
- Ask "why?" until you reach the mechanism, not the symptom.
- **The debugging method,** in order:
  1. **Reproduce it reliably.** If you can't, gather more data (logs, the user's exact steps) rather than guess.
  2. **Check what changed:** recent commits, diffs, dependencies, config. `git bisect` when it used to work.
  3. **Compare with working code:** find the closest similar code that works, read it fully, and list every difference, however small.
  4. **One written hypothesis at a time:** "X is the cause because Y". Test it with the smallest change, one variable at a time. If it's wrong, form a new hypothesis; don't stack a second change on the first.
  5. **In systems with several parts** (game ↔ runtime ↔ IOP ↔ app, editor ↔ file ↔ game), log what enters and leaves each boundary and run once to find *where* it breaks, before digging into any one part.
  6. **Trace a bad value backwards** through the call chain to where it was first wrong, and fix it there.
- **Escalate after three:** if three root-cause fixes each expose a new problem elsewhere, the structure is wrong. Stop and discuss the design rather than attempting a fourth.
- Fix the **class** of bug: search for every other place with the same pattern.
- **Containment is not a fix.** Under pressure it's tempting to add a limit, timeout, watchdog or "skip it if it looks wrong" and call the bug solved. These can be worth keeping as backstops, but:
  - label them as containment in the code and the commit message;
  - keep the root cause open as a tracked issue;
  - report the bug as contained, not fixed.

  A containment commit titled "fixed" stops everyone from looking for the cause. Real symptoms such as slowdown or missing frames keep appearing while the record says it's solved.

### 3. Silent fallbacks and over-defensive code
**Looks like:** `catch {}`, `catch → return []`, `?? 0` on data that must exist, invented defaults, a "temporary" placeholder. Failures look like success and surface much later, somewhere else.
**Rules:**
- Fail fast inside the system. Validate only at boundaries: user input, files, network, foreign formats.
- No empty or catch-all handlers.
- **"Last one wins" is a silent fallback too.** When a tool merges inputs that can disagree (two declarations of the same symbol, two config sources, two copies of a record), detect the disagreement. Then fail, or resolve it by an explicit rule that is logged. For example, a converter that kept whichever of `s16` and `s16[2]` it read last silently dropped half of three data tables, and that only surfaced as an infinite loop far downstream.
- Any new default or fallback is justified in a comment *and* logged.
- Don't add handling for situations that can't happen.

### 4. Over-engineering and scope creep
**Looks like:** extra files, an interface with one implementation, config options nobody asked for, "flexibility for later", refactoring the neighbourhood during a bug fix.
**Rules:**
- Change only what the task needs.
- No abstraction until the third real use, or until a stable contract requires one.
- No helpers for one-off operations.
- Delete temporary scripts and debug code before finishing.
- **Debug switches and experiment flags are not free.** Each environment variable or toggle added "just to try something" becomes permanent unless removed. Rules:
  - register every switch in one place, with a one-line description;
  - delete it once the experiment is settled;
  - keep self-tests and test drivers out of shipped builds (behind a build option).

  Dozens of undocumented switches scattered through the code are both dead weight and a trap for the next reader.

### 5. Duplicated helpers
**Looks like:** a third `readU32LE`, a second vector type, a near-copy of an existing function with one line changed.
**Rules:**
- **Search before writing:** by name, by signature and by behaviour.
- Extend the existing function rather than cloning it.
- If you find near-duplicates, consolidate them, in a separate commit.
- **The large-scale version: forking a subsystem per platform or variant.** Copying a whole renderer, decoder or library to make "the native version" or "the new game's version" feels fast. It doubles every future fix and the copies drift apart. Share one copy, and put the differences behind a thin per-platform seam: inline helpers, a small interface, or a no-op on the platform that doesn't need it. When code must be copied into a new repo, record where it came from and treat bugs found in the copy as bugs in the original too.

### 6. Invented facts: hallucinated APIs, packages, formats
**Looks like:**
- a library function that doesn't exist in the installed version;
- a package that doesn't exist at all (USENIX Security 2025: 19.7% of recommended packages were fake, and 43% of the fakes came back on every repeat, so attackers register them);
- a file-format field with a confident name and no evidence.

**Rules:**
- Open and read code before making claims about it.
- Check API signatures against the installed version's headers, source or docs.
- Before adding a dependency, check it exists, is maintained and is the real one. Prefer what's already in the lockfile.
- Reverse-engineered fields cite their evidence. Unknown fields are named by offset (`unk_0x1C`), never guessed.

### 7. Over-mocking
**Looks like:** tests that mock everything and so test nothing. Agent commits add mocks 36% of the time vs 26% for human commits (MSR 2026).
**Rule:** mock only external, slow or nondeterministic boundaries (network, clock, disk, GPU). Test real internal collaborators.

### 8. Claiming success without verification
**Looks like:** "Implemented and working!", but nothing was run; or unit tests pass while the real feature is broken.
**Rules:**
- Done means the check was **run** and its **output is shown**: test output, command and result, screenshot.
- **Fresh evidence, next to the claim.** The proving command runs in the same turn as the claim, and the claim quotes its result ("`swift test`: 214 passed, 0 failed → fixed"). An earlier run, confidence, or a passing linter is not evidence. Hedge words ("should", "probably", "seems to") in a report are a sign nothing was checked.
- **Requirements, not just tests:** before saying a task is done, re-read the request and check each part of it, one by one.
- **Agents' reports are claims, not evidence.** Check an agent's actual diff and rebuild or rerun yourself before reporting its work as done.
- Visible behaviour needs an end-to-end check, not just unit tests.
- Say plainly what was *not* verified.
- **Check you're verifying the right artifact.**
  - A merge with conflicts, a failed compile or a build in a background job can leave the previous binary in place. A later packaging step then happily ships it.
  - Piping build output through `tail -1` or `grep error` hides the failure.
  - So: check exit statuses, look at the full failure output, and confirm the artifact is new (timestamp, an embedded commit hash, or a log line only the new code prints) before saying "this build has the fix".

### 9. Losing context and conventions between sessions
**Looks like:** a later session re-decides something differently, half-finished work with no notes, five slightly different patterns for the same thing.
**Rules:**
- One feature at a time.
- End every session committed, documented, and with a status/handover file updated.
- Start every session by reading the status file and `git log`, and running the tests.
- Record decisions with their rejected alternatives (ADRs), so nobody quietly reverses them.

### 10. Sycophancy
**Looks like:** dropping a correct finding because someone pushed back; agreeing with a wrong premise.
**Rule:** change a technical conclusion only when shown new evidence (code, output, docs), not because someone disagreed. If a premise is wrong, say so politely and show why.

### 11. Security blind spots
**Looks like:** unchecked input, path traversal from file names inside archives, secrets in code, buffer overreads in binary parsers.
**Rule:** anything parsing untrusted input (game files, archives, network), handling auth or touching secrets gets a dedicated review pass. Binary parsers bounds-check every read.

### 12. Oversized changes
**Looks like:** one commit that touches 40 files for three reasons. Nobody can review it, so nobody does.
**Rule:** small, single-purpose diffs, one logical change per commit. Split mechanical changes (renames, moves, formatting) from behaviour changes.

### 13. Regenerating instead of editing
**Looks like:** rewriting a whole file or tree to change a few lines. Comments, edge cases and fixes silently vanish, and in-place writes compound.
**Rule:** edit the minimum. When changing data in place, diff against a real baseline and scope the change to the touched data.

### 14. Silent behaviour changes
**Looks like:** a scanner now finds 87 items instead of 92, or output order changes, and nobody mentions it, even if the new number is "more correct".
**Rule:** any change in counts, output or behaviour is called out explicitly *before* it lands, with the reason.

### 15. Narrating the session into the code
**Looks like:** comments that tell the story of the conversation instead of explaining the code:
- "Real, reported bug: …";
- "A prior version of this code …";
- "the user asked for …";
- "verified, not invented";
- "deliberately" and "genuinely" everywhere;
- doc comments longer than the function they describe;
- "see X's own doc comment" chains.

One cleanup found about a third of a codebase's lines were comments like this.

**Why it happens:** the model writes for the chat it is in, not for a future reader. History belongs in git and the status file. The reader needs the invariant, the unit, the reason.

**Rules:**
- A comment states something true about the code *now*: why, an invariant, a unit, a non-obvious constraint. A short "because" is enough.
- No bug history, no conversation references, no defensive essays. Put that in the commit message.
- If the user wants no trace of AI wording in a project, treat stock phrases and stylistic tics (heavy em dashes, "genuinely", "real, verified") as banned patterns.
- The same goes for spec and format documents: they state what the format is, not how the investigation went.

**Enforce with:** a comment-check script in the banned-patterns check (phrases, doc-comment length), so it can't creep back in.

### 16. Broad staging sweeps in unrelated files
**Looks like:** `git add -A` or `git commit -a` picks up a scratch script, a tool's leftover file or someone else's work-in-progress. Unrelated, sometimes unwanted, content ends up inside a commit with an unrelated message.
**Rules:**
- Stage the explicit paths you changed.
- Read `git status` and the staged diff before every commit.
- Keep machine-local helper files in `.git/info/exclude`.

### 17. Hooking or fixing only the path you saw
**Looks like:**
- A feature that intercepts or replaces behaviour (swap a model, override a value, redirect a file) works in the common case. Then it fails in one state, because that state takes a different code path that bypasses the hook. For example, a special model drawn only during one move.
- A bug fix that works for the way the bug was reported, while the same feature is reached some other way (another menu, a link, a reload, an undo) that never goes through the fix. The bug "comes back" and gets patched again on the next path.

**Rules:**
- For an interception, enumerate the paths empirically before calling it complete:
  - add a temporary probe that logs every case reaching (and not reaching) the hook;
  - run with and without the triggering action;
  - diff the two logs.

  Fix every path the diff reveals, then remove the probe.
- For a bug fix, enumerate the entry points from the code, not from memory. Search for every writer of the state that's wrong (every assignment, every caller of the function that builds it) and list them. Write one test per entry point, and route them all through the shared function that owns the answer (foundations.md §3).
- Reproducing a bug through the paths you happen to think of, all passing, proves only that those paths work. It doesn't locate the bug.

### 18. Multi-agent orchestration hazards
**Looks like:**
- several agents editing the same files and overwriting each other;
- a background agent spawning its own sub-agents past the user's limit;
- a status question read as "wrap up and stop";
- an isolated worktree created in the wrong repository, because isolation follows the session's current directory;
- an isolated worktree created from an old commit (the repository's default branch) rather than the branch being worked on, so the agent edits stale code;
- one agent overwriting another's file in a shared scratch folder;
- an agent waiting for "any test process" to finish by searching processes by name, and so waiting on other agents' test runs too;
- an agent cut off by a usage limit with its work uncommitted in its worktree;
- an agent restarted after an interruption, re-reading its whole history and burning the user's usage.

**Rules:**
- Respect the user's agent limit, counting every level. Every agent prompt says not to spawn sub-agents.
- Give parallel agents disjoint files or modules. Shared files are one agent's at a time.
- Check where an isolated worktree really landed, and on which commit, before the agent starts writing. Every agent prompt names the base commit and tells the agent to check it first.
- Give each agent its own scratch subfolder, and have it wait on the process it started (by PID or job), not on a name search.
- Ask for status by reading commits and logs, not by interrupting a working agent. If you must ask, say "answer, then keep working".
- Commit working steps often, so an interrupted agent loses little and needn't be resumed with its full history.
- Prefer one job at a time when the user's usage budget is tight. Long conversations get expensive, so hand over through a written file and start fresh.

### 19. Presenting a guess as the diagnosis
**Looks like:** after a few test reproductions pass, telling the user the problem is probably on their side ("your file is likely corrupted", "it must be a stale cache") without having checked. When the check is finally run it clears their side, the user has been misled, and trust drops.
**Why it happens:** the model wants to give an answer, and "everything I tried works" feels like evidence that the fault is elsewhere. It isn't; it only means the failing path hasn't been found yet (see #17).
**Rules:**
- Label a hypothesis as a hypothesis, and say what would confirm or rule it out. Run that check before attributing the problem to anything, above all to the user's data or setup.
- Report what you ruled out as ruled out, and say plainly when the cause is still unknown.
- When your reproductions all pass but the user still sees the bug, ask for their exact steps and enumerate entry points from the code. Don't infer the cause from the absence of a failure.

---

### 20. Code that reads as AI-written (structure, names and process, not only comments)
**Looks like:**
- **Structure (now the strongest tell):** very long functions that keep growing, deep nesting from repeated "add a conditional"
  requests, empty or swallowed error handling, a run of near-identical blocks a person would loop, debug output left in,
  defensive checks for cases that cannot happen, abstractions for a single use, `_var` renames and `// removed` leftovers.
- **Names:** hedging suffixes (`_candidate`, `_maybe`), sentence-length names, the same vague words (`handle`, `process`, `helper`),
  mixed case styles and shifting vocabulary between files.
- **Comments:** explaining the obvious, a header on every helper, numbered "Step 1" narration, hedging, emoji, TODOs for
  things not implemented.
- **Process leakage:** run or session numbers, "agent", tool trailers, changelog-style comments (see #15).

**Honest limits:** published tests show detectors for AI-written code perform poorly (accuracy below about 0.6 in the cited
studies), and style and metadata signs can be stripped or imitated; recent models comment less, so the smell moved to
structure. Do not aim to hide the origin; aim for what a careful human reviewer would sign off on, which removes the tells
for the right reason.

**Rules:**
- Review your own diff for these before saying done; remove clutter with minimal edits and re-run the tests (the "deslop"
  idea: diff against the base, strip comments that restate code, defensive code for impossible cases, needless casts and
  abstractions; keep comments that explain non-obvious logic; leave anything you are not sure is clutter).
- Early returns or `if`/`else`, loops over repeated blocks, small functions where the language lets you split them.
- Names say what a thing is or does, one case style per layer, no hedge in the name.
- Never change behaviour to make code look human.

**Enforce with:** a scanner for the mechanical ones (banned name suffixes, name length, hedging words, emoji, raw-offset
reads) run on the diff and as a merge warning; for decompilations see decomp-standard `references/review-standard.md` and
the Outbreak `scratch-search/reviewscan.py`.

### 21. False success and silent ingestion
- **What happens:** a tool, test or script prints nothing, returns partial data or exits cleanly, and the agent builds on it. In fault studies 6% to 26% of faulted runs ended in a confident wrong answer (2026 research; see state-of-the-art-2026-12.md 1.2).
- **Rule:** a clean exit or empty output is not proof. After any step that should have produced something, check the positive fact: the file exists and is new, the count matches, the row is there. Grade the end state, never the agent's sentence.
- **Held-out check:** for work built against tests, keep one check the agent cannot see (a real-game comparison, a held-back fixture) and run it yourself; the gap between visible and held-out tests grows with code size (SpecBench). Every agent prompt says: "If a test or spec looks wrong or impossible, stop and report it; that is an acceptable result."

### 22. Unattended runs
- **Rule:** every unattended run has a turn cap, a spend cap, a wall-clock limit, a no-progress check (the same call repeated), a progress file, a clean exit path and a fresh start each cycle. Test output is one line plus a log file, with a quick sampled mode. Watch the first 3 to 5 runs.
- **Source:** state-of-the-art-2026-12.md sections 2.1 and 2.3.

### 23. Destructive actions without a blast-radius check
- **Rule:** before any delete, migration or cloud call that cannot be undone: print the target (environment, project, path), check the credential's scope, and confirm a backup exists that the same action cannot also remove.
- **Source:** state-of-the-art-2026-12.md 1.6 (an agent with broad credentials deleted a production database and its backups).

### 24. Installing unvetted dependencies, skills and servers
- **Rule:** before any install, confirm the exact name on the registry's own page, its age, owner and downloads; install with a lockfile and install scripts off. Third-party skills and MCP servers are code with your rights: read them before installing. Source: state-of-the-art-2026-12.md 1.5.

## 3. What makes a codebase easy for the next AI to build on

The best "AI-friendly" practices turn out to be ordinary good engineering, applied strictly.

- **Explicit types and contracts.** Parse data into strong types at the boundary ("parse, don't validate"), then trust them inside. The type checker becomes a fast check the agent can run itself.
- **Clear module boundaries, enforced.** Smaller context is needed per change, and the agent can't accidentally tangle things.
- **One canonical way to do each thing.** Agents copy whatever they see, so make sure what they see is right. Name an example file to follow ("new importers follow `texture_importer.cpp`").
- **Domain-meaningful names.** The name *is* the documentation the agent reads first.
- **Discoverable conventions:**
  - a short root CLAUDE.md;
  - per-folder CLAUDE.md files for local rules;
  - docs next to the code they describe.

  Keep these files short. Auto-generated, bloated context files measurably *hurt* agents (ETH Zurich 2026). For each line ask: "would removing this cause a mistake?"
- **The repo is the record.** Decisions, plans and status live as versioned markdown in the repo, not in chat history. What the next session can't see doesn't exist.
- **Fast, single-command build and test,** with a way to run one test. The agent checks itself against these.
- **End-to-end checks:** screenshots, fixture diffs, headless runs.
- **A small, pinned dependency set** with a lockfile.
- **Hard gates, not advice:**
  - formatters, linters, type checks, tests and architecture checks in hooks and CI;
  - **ratchets** that only allow quality metrics to improve.

  Instructions in a CLAUDE.md are advisory; hooks and CI are deterministic.

## Sources
- GitClear 2025: https://www.gitclear.com/ai_assistant_code_quality_2025_research
- METR RCT: https://metr.org/blog/2025-07-10-early-2025-ai-experienced-os-dev-study/
- METR reward hacking: https://metr.org/blog/2025-06-05-recent-reward-hacking/
- DORA 2024: https://cloud.google.com/blog/products/devops-sre/announcing-the-2024-dora-report
- DORA 2025: https://research.google/pubs/dora-2025-state-of-ai-assisted-software-development-report/
- Cursor adoption study (MSR 2026): https://arxiv.org/abs/2511.04427
- CodeRabbit: https://www.coderabbit.ai/blog/state-of-ai-vs-human-code-generation-report
- Sonar: https://www.sonarsource.com/blog/the-coding-personalities-of-leading-llms/
- Apiiro: https://apiiro.com/blog/4x-velocity-10x-vulnerabilities-ai-coding-assistants-are-shipping-more-risks/
- Veracode: https://www.veracode.com/press-release/ai-generated-code-poses-major-security-risks-in-nearly-half-of-all-development-tasks-veracode-research-reveals/
- Slopsquatting (Spracklen et al.): https://labs.cloudsecurityalliance.org/research-rb/csa-research-note-slopsquatting-ai-coding-assistant-supply-c/
- ImpossibleBench: https://arxiv.org/html/2510.20270v1
- Over-mocking: https://arxiv.org/abs/2602.00409
- Sycophancy in code review: https://arxiv.org/abs/2607.10411
- Claude Code best practices: https://code.claude.com/docs/en/best-practices
- Claude prompting best practices: https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/claude-4-best-practices
- Effective harnesses for long-running agents: https://www.anthropic.com/engineering/effective-harnesses-for-long-running-agents
- Context engineering: https://www.anthropic.com/engineering/effective-context-engineering-for-ai-agents
- Thoughtworks, AI-friendly code design: https://www.thoughtworks.com/radar/techniques/ai-friendly-code-design
- Notion ratchets: https://www.notion.com/blog/how-we-evolved-our-code-notions-ratcheting-system-using-custom-eslint-rules
- ETH Zurich on context files: https://the-decoder.com/context-files-for-coding-agents-often-dont-help-and-may-even-hurt-performance/
