# AI-writing tells

Read this when reviewing a draft before handing it over, or when the maintainer says text "sounds like AI".
Distilled on 2026-12-08 from 13 published writing skills (blader/humanizer, hardikpandya/stop-slop,
stephenturner/skill-deslop, b1rdmania/claude-plain-english-skill, joshuadavidthomas/agent-skills writing,
danyuchn/iso-24495-skill, crimeacs/ai-tells-validator, MohamedAbdallah-14/unslop, anthropics/skills
internal-comms and doc-coauthoring, and others).

**Why AI text sounds the way it does:** a model picks the safe default that suits every possible reader. A
person writes for one reader about one thing. Most tells below are defaults standing in for a specific
choice. The cure is the same each time: say the specific thing to the specific reader.

**Strength matters.** Tells marked **strong** justify an edit on one sighting. Tells marked *weak* count
only when 2 or more cluster in a paragraph; alone they're often just normal writing.

## Structures (check these first: words change between models, structures don't)
| Tell | Fix |
|---|---|
| **strong** "Not X, but Y" / "It's not X. It's Y." / "X, no guessing." | State Y. Keep the contrast only if the reader actually believed X. |
| **strong** One-line closer or row of fragments: "That's the real win." "No fuss. No delay." | End on the last concrete fact. |
| **strong** Staged run-up: "Here's the thing:", "The hard part is…", "The result? …" | State the point. |
| **strong** Inflated significance: "marks a pivotal moment", "a testament to", "exciting times ahead", "despite these challenges…" | Cut, or give the concrete fact that shows it. |
| **strong** Text describing itself: "This section explains…", "The table below compares…", "Below is a summary" | Just give the content (the Style Manual bans "the table below" too). |
| Arguing with an objection nobody raised: "To be clear, …", "A tempting approach would be…" | Cut unless the reader holds that view. |
| Forced triads: three adjectives, three parallel clauses, three bullet points by habit | Use the real number of items. Three is fine when there are three. |
| Shallow "-ing" tails: "…, highlighting its importance", "…, ensuring reliability" | Cut, or make it a sentence with a real subject. |
| "Serves as", "stands as", "boasts", "features" for "is" and "has" | Use "is" or "has". |
| Unnamed authority: "experts say", "studies show", "it is widely believed" | Name the source or cut the claim. |
| Synonym rotation: settings, then config, then options for one thing | One name per thing, all the way through. |
| *weak* Three sentences in a row of the same length or shape | Vary length; merge or split one. |
| *weak* Sentence opening with "Whether you're X or Y" | Write to the actual reader. |

## Chat leftovers (always strip)
- Openers that praise or restate the request: "Great question!", "Certainly! Here's…".
- Closers that offer more: "I hope this helps", "Let me know if you'd like…", "Feel free to…".
- Knowledge disclaimers followed by a guess anyway.
- Paste residue: unfilled placeholders, `[citation]` markup, `utm_source=chatgpt.com`.

## Formatting by rule
- Bold lead-in labels on every bullet. Use bold only where a reader scans for that word.
- Title Case Headings (use sentence case), emoji or arrows as decoration, a rule between every section.
- A heading repeated in the first sentence under it.
- Em dashes (—). The Style Manual uses none. Use a comma, brackets, a full stop, or a spaced en dash ( – )
  sparingly for an aside.

## Words (strong only when used figuratively or as filler)
delve, tapestry, testament, underscore (verb), pivotal, crucial, intricate, interplay, showcase, vibrant,
landscape, realm, robust, seamless, meticulous, leverage, elevate, foster, navigate (a challenge), unlock,
embark, journey (not travel), "key" as an adjective, "quietly", "genuinely", "truly", "notably".
Technical uses are fine ("robust regression", "key" in a database).

## Hedging
- At most one hedge per claim ("could potentially" is two). Never delete a hedge that reports real
  uncertainty; that changes the facts.
- "Should" in an instruction is often a disguised hedge: use "must", or state it as fact.

## Writing for the wrong reader
A reply that rebuilds context the reader already has, with the decision in the last line. Lead with the
decision and the one fact the reader lacks. Sentence-level cleanup won't fix this; restructure.

## How to fix a cluster
When several tells sit in one paragraph, don't patch phrase by phrase (that gives "a detailed link that is
important" in place of "an intricate interplay that is crucial"). Ask what the paragraph's point is and
write that, directly.

## Fast mechanical scan
For a saved draft, this finds the mechanical tells (it can't judge structure or tone):

```bash
grep -n -i -E '—|delve|tapestry|testament|pivotal|crucial|intricate|interplay|showcase|vibrant|seamless|meticulous|leverage|hope this helps|let me know if|great question|not just|isn.t just|here.s the thing|serves as|stands as|e\.g\.|i\.e\.|etc\.|and/or' FILE
```
