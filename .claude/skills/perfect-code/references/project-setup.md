# Setting up a project so it stays healthy

Read this when starting a new project, when a project has no guardrails yet, or when asked to "clean up" or "restructure" a codebase.
Rules written in docs drift; checks that fail the build don't. So set these up **before** the codebase grows. Retrofitting them later costs far more.

## Contents
1. The minimum setup (any project)
2. Automatic checks
3. The ratchet
4. Claude Code harness: CLAUDE.md, hooks, skills
5. Status and decision records
6. Rescuing an existing messy codebase

---

## 1. The minimum setup (any project)

- [ ] **One command builds; one command tests;** and a single test can be run on its own.
- [ ] **Tiered test runs** when the full suite is slow (for example, real-data tests that take half an hour): the fast suite plus the tests for the area being changed while iterating, and the full suite once before merging. Name the tiers in CLAUDE.md, so agents don't run the slow suite after every edit or skip it entirely.
- [ ] **A formatter** runs automatically (clang-format, swift-format, ruff format, prettier).
- [ ] **A linter or static analyser** with warnings as errors (clang-tidy, SwiftLint, ruff, eslint).
- [ ] **Tests run in CI** on every change.
- [ ] **A short root `CLAUDE.md`:** build/test commands, the module map, project-specific rules. Only things that can't be inferred from the code.
- [ ] **`docs/STATUS.md`:** where things are up to, updated at the end of every session.
- [ ] **`docs/decisions/`** for ADRs.
- [ ] **The checks in §2,** and **the ratchet in §3.**
- [ ] **A way to see output without a human** for anything visual: headless screenshot, frame dump or image diff.

## 2. Automatic checks

Run them all from one script (e.g. `scripts/check-all.sh`) used by both the hooks and CI.

| Check | Example tools | Catches |
|---|---|---|
| Module boundaries / layering | Build-system visibility (CMake `PRIVATE` includes, Swift package targets, Python import-linter) + a script that reads imports and fails on forbidden edges | Tangled dependencies |
| Duplication | jscpd, PMD CPD, plus a script that finds the same function name and signature defined in more than one file | Copy-paste instead of reuse. Window-based tools miss 3-line helpers (a byte reader copied into 10 files); the signature check catches them |
| Complexity and function length | lizard | God functions |
| File length | small script: warn at about 400 lines, fail at about 800 | God files |
| Banned patterns | grep script: empty catch, catch-all returning a default, `TODO` without an issue, commented-out code, debug prints | Silent fallbacks and debris |
| Memory and undefined behaviour | ASan + UBSan (C/C++), Thread Sanitizer for concurrent code | Crashes and corruption |
| Secrets and data | gitleaks; a script blocking large binaries outside fixture folders | Leaked keys, committed game data |
| Dependencies | lockfile check; new dependencies need review | Hallucinated or typo-squatted packages |
| Docs freshness | each module folder has a README | Undocumented modules |
| Comment style | grep or small script: banned phrases (conversation history, "real, reported bug"), and any style the user bans (e.g. em dashes); doc comments over about 12 lines | Session narration in comments |
| Debug switch registry | a script that finds every environment or debug-flag read and fails if it isn't in the one documented registry | Permanent "temporary" switches |
| Shipped-build contents | release configuration builds without self-tests, test drivers or debug-only code (a build option, checked in CI) | Test code shipped to users |
| Fixtures and skips | tests find fixtures through one helper driven by an environment variable; CI reports the skip count | Suites that pass by skipping |

**Error messages should say how to fix the problem** ("`core/` may not include `runtime/`; move the shared type into `core/` or invert the dependency"). Agents fix what the message tells them.

## 3. The ratchet

Store a baseline of quality numbers in the repo, e.g. `docs/HEALTH.json`:
- duplication %;
- warning count;
- largest file;
- maximum complexity;
- number of banned-pattern hits;
- test count;
- skipped-test count;
- comment-line share, where comment noise has been a problem.

CI fails if any number gets **worse**. When a number improves, update the baseline in the same commit.
This allows existing debt while stopping it from growing, and it gets paid down a little at a time. Apply stricter rules to *changed* lines than to old ones.

## 4. Claude Code harness

**CLAUDE.md, layered:**
- **Root:** commands, module map, and the handful of rules that matter most. Keep it short, because it loads every session.
- **Subfolders:** local rules, e.g. `contracts/CLAUDE.md`: "changes need an ADR".
- For each line, ask: "would removing this cause a mistake?" If not, cut it. Bloated context files measurably hurt agents.

**Hooks (`.claude/settings.json`):** for rules that must never be broken. Instructions can be ignored; hooks can't.

| Hook | When | Does |
|---|---|---|
| Format | after Edit/Write | Format the changed file |
| Fast checks | after Edit/Write | Run boundary and banned-pattern checks on the changed file, and report back |
| Protected paths | before Edit/Write | Block edits to vendored code, test expectations and baselines unless the task allows it |
| Finish gate | Stop | Build + unit tests; if they fail, the session can't end as done |

**Project skills (`.claude/skills/`):** step-by-step recipes for repeated work ("add an importer", "add an endpoint"), so it's done the same way every time.

**Subagents:** a read-only explorer, so searches don't flood the main context, and a read-only reviewer that checks a finished diff with fresh eyes.

## 5. Status and decision records

**`docs/STATUS.md`:**
- current milestone;
- what the last session did and verified;
- what's next;
- open questions;
- **branches holding unmerged work**, and which of them contain fixes the shipping build still lacks.

The next session reads it first.

A fix that lives only on a side branch isn't in the build the user runs. When several branches or worktrees are active, merge fixes into the shipping branch promptly, and list anything still unmerged.

**Build artifacts identify themselves.** Embed the commit hash and build time in every build, so "is this the build with the fix?" can be answered from the artifact, not from memory.

**ADRs (`docs/decisions/NNNN-title.md`):** context, options considered (including rejected ones and why), decision, consequences. Accepted ADRs are never edited; a new ADR supersedes an old one. This stops later sessions from quietly reversing decisions they don't know about.

## 6. Rescuing an existing messy codebase

Don't rewrite from scratch. Work in this order:
1. **Add the checks and a ratchet baseline first,** so it stops getting worse today.
2. **Characterisation tests:** before touching unclear code, write tests that pin its *current* behaviour, including its quirks.
3. **Fix correctness first:** crashes, corruption, wrong output.
4. **Then remove duplication,** then restructure (split god files and god classes), **moving code only.** Behaviour-preserving changes are separate commits from behaviour changes.
   - Write the short design guide first (foundations.md §8), so every step heads toward the same structure.
   - Prove each move-only commit mechanically: ignoring blank lines, imports and access modifiers, the multiset of lines before and after must match apart from the new wrappers (extension or namespace lines, braces, section markers), and the sorted list of declarations must match. A reviewer can trust that check; nobody can read a 6,000-line move.
5. **Then comments and docs.** Delete history essays and noise; keep the "why".
   - Prove each comment-only commit changes no code: strip comments with a lexer that understands string literals (so `//` inside a string or an embedded shader isn't taken as a comment), normalise whitespace, and compare before and after. Make the tool refuse to write the file if the code differs.
   - Do the comment pass after the restructure, or alongside it, rather than before. Comments on code that's about to be replaced are wasted effort.
6. **Strangler fig:** for big replacements, build the new piece next to the old one, switch callers over gradually, then delete the old one.
7. Re-baseline the ratchet after each phase.
