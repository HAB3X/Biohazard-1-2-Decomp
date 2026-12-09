# Using AI on this project

**Using AI is fine here.** We do not mind how a function was written, only that it is good: matching, honest and
readable. Two conditions:

1. **You understand the code.** You can explain what every line does and why. If an AI wrote it and you cannot explain it,
   it is not ready to send.
2. **It reads like something a regular person would read and write.** Plain names, short functions, comments that say
   why, one house style across the tree. No clever tricks, no code that only exists to coax the compiler (those go
   under `#ifdef NON_MATCHING` with a note of what differs), and no invented names: a function stays `func_XXXXXXXX`
   until there is evidence for a real one.

You do not have to say whether an AI helped, and you do not need to add AI attribution lines to commits. What you must not
do is claim a match you have not built: `python -I tools/build.py f1 f2` has to print OK for every target.

## Instructions and skills for your AI

We have written down how we want the work done, so an AI that follows it produces something we can merge. They are in
the repository:

| File | What it is for |
|---|---|
| [`AGENTS.md`](../AGENTS.md) (and `CLAUDE.md`, which points to it) | The short rules every AI or person works by here |
| [`.claude/skills/decomp-standard/`](../.claude/skills/decomp-standard/SKILL.md) | How to decompile and match, name, and review decomp code; the house style (`references/style.md`) and formatter settings (`assets/clang-format`) |
| [`.claude/skills/perfect-code/`](../.claude/skills/perfect-code/SKILL.md) | General coding standard and the common ways AI-written code goes wrong (`references/ai-failure-modes.md`) |
| [`.claude/skills/plain-language/`](../.claude/skills/plain-language/SKILL.md) | How to write comments, commit messages, issues and docs so a person can follow them |
| [`.claude/skills/decomp-standard/references/review-standard.md`](../.claude/skills/decomp-standard/references/review-standard.md) and [`scripts/review-agent-prompt.md`](../.claude/skills/decomp-standard/scripts/review-agent-prompt.md) | The review standard, and a ready prompt for an AI that reviews a change before you send it |

Claude Code reads the skills in `.claude/skills/` by itself. With another tool, tell it to read `AGENTS.md` and the files
above first.

## Review

Every change is reviewed to the same standard, whoever or whatever wrote it. Before you open a pull request, read your own
diff as a reviewer would, or have an AI do it with the review prompt above.

## When you finish something

Do not push to `main`. Work on a branch, and when it is done, **ask the maintainer to merge it into `main`** (a pull request
is the way to ask). An AI agent working here does the same: it finishes on a branch, tells you what it did, and asks before
anything is merged.
