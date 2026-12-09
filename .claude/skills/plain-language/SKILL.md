---
name: plain-language
description: >-
  Use whenever writing or rewriting anything a person will read: reports, articles, biographies, documentaries
  and scripts, summaries, emails and messages, GitHub issues, comments and posts written as the maintainer, letters, docs, READMEs, PR descriptions, explanations, final
  answers and the maintainer's closing messages. Also use when the maintainer says it's unclear, too wordy, full of
  jargon or quotes, "doesn't make sense", "make it plain", "sounds like AI", "I'd have no idea what this is
  about", or asks to rewrite, tighten or simplify text, or to follow the Australian Government Style Manual.
  Not needed for code itself, but needed for comments, commit messages and docs.
---

# Plain language

This project writes everything for people in plain language, following the five principles of Plain Language Australia
("Avoid the Pain. Make it Plain.") and the Australian Government Style Manual (stylemanual.gov.au). Text is for a reader. If the reader has to work to get the point, the writing failed,
however accurate it is.

Reference files, read when the task needs them:
- `references/word-swaps.md`: plain words, hidden verbs, padding. Read when editing a long piece.
- `references/style-manual.md`: the Style Manual's full rule set by theme (headings, lists, links,
  tables, numbers, dates, inclusive language, Easy Read). Read for public-facing, formal or official
  writing, or whenever a detail below is unclear.
- `references/ai-tells.md`: patterns that make text sound machine-written. Read before handing over
  anything longer than a few paragraphs, and whenever the maintainer says it "sounds like AI".

## The five principles

### 1. Consider the reader
Before writing, answer these questions: Who will read this? What do they already know? What do they need to know, and how will they use it (to act, decide or understand)? Where and in what state of mind will they read it (on a phone, in a hurry, upset)? What should they feel, think or do after reading?

Include what the reader needs and leave out what they don't. Never bury or leave out something they must know, such as a cost, a deadline, a risk or a limit.

Assume an intelligent outsider unless told otherwise. Explain every name, term, acronym and bit of jargon in a short clause the first time it appears ("Kiwi Farms, a forum known for mocking people online").

Aim for an Australian year 7 reading level (ages 12 to 14) for general readers. Experts prefer plain language too, so a specialist reader is no reason to write densely; it only changes which terms need explaining. Use the words the reader would use or search for.

*Why:* the maintainer's sharpest complaint is "if I read this I'd have no idea who or what we're talking about." About 44% of Australian adults read at the two lowest literacy levels (Style Manual).

### 2. Know your message
Put the main point first: the answer, conclusion, recommendation or action needed, in a sentence or two. Then give detail from most to least important. Readers' attention fades in the middle and many never reach the end.

- Make any action you need from the reader clear and easy to spot.
- Long documents open with a short summary of the findings or recommendations.
- The first paragraph under each heading sums up that section. Read together, the first paragraphs should make a summary.
- Ask "so what?" of every paragraph. A paragraph with no answer goes.

### 3. Write effectively
- **Active voice: the actor before the action.** "A family member tried to evict him," not "An eviction action was brought." Watch for is, was, were, been and being plus a past participle, and for sentences with no clear actor.
- **Strong verbs.** "Decided," not "made a decision." "Reviewed," not "undertook a review."
- **No noun trains.** Don't stack three or more nouns or adjectives. Unpack them with a clause or "for", "about" or "of": "a system for monitoring X," not "an X monitoring system."
- **Short sentences: average about 15 words, none over 25.** One idea per sentence. Vary the length so the text doesn't sound robotic. Heavy punctuation (semicolons, several commas, brackets) means the sentence is too long.
- **Positive sentences.** "Include these documents when you apply," not "You can't apply if you don't include these documents." No double negatives.
- **Modifiers next to what they modify.** Don't wedge a phrase into the middle of the main clause; put it at the end. Put "only" next to the word it limits. State the main rule before its exceptions, and never write an exception to an exception.
- **Say exactly what's required.** "Must" for what's required, "need to" for steps, "can" for options. Never "shall". Avoid hedged permissions like "may be able to".
- **Plain, everyday words, with no padding.** Use about, start, show, help, before, use and because. Cut "in order to", "it should be noted that", "the fact that" and empty "there is/there are".
- **One name per thing.** Pick a term and keep it. Switching between "settings", "config" and "options" makes the reader wonder if they're different.
- **Hedge once, and only for real doubt.** One hedge per claim ("could potentially" is two). Keep every hedge that reports genuine uncertainty.
- **Personal pronouns.** Use "you" for the reader and "we" or "I" for the writer. Use you and I in messages to the maintainer.
- **Tone: standard by default.** Respectful and direct, like talking across a desk. Contractions and pronouns are fine; no idioms, metaphors, slang or emotive adjectives (one checked analogy in an `eli12` explanation is the exception) ("handled 10,000 claims", not "an amazing service"). Use formal tone (no contractions, literal words) for legal, policy and official letters, or first contact with a stranger.
- **Instructions are commands, in order.** "Remove the cover," not "The cover should be removed." Number the steps, and put any warning before the step it applies to. After each step that runs, opens or installs something, say what the reader should see ("A menu with three options appears") and what to do if they don't. *Why:* the maintainer, following setup steps, said "ok so i run this and then what is it supposed to do this is so confusing" (2026-09-29).
- **Examples beat abstractions.** Where a rule or idea is hard to picture, give a concrete example, or a diagram if the medium allows.
- **Lists** (full rules in `references/style-manual.md`, section H):
  - Every list has a lead-in or heading, at least two items, and parallel items.
  - Fragment lists: colon after the lead-in, items start lower case, and only the last item ends with a full stop.
  - Sentence lists: each item is a full sentence, punctuated as one.
  - No semicolons, "and" or "etc." at item ends. Number a list only when order matters.
  - Avoid nested lists. If one is unavoidable, use two levels at most.

### 4. Organise the information
- **Use a familiar order:** past to present for a story or report of events, most to least important for a report or answer, step by step for instructions (in the imperative).
- **Open by engaging the reader.** Set the scene briefly, say what the piece covers, and flag how it's laid out.
- **Headings state the point:** "Thrown out of the Ganval circle", not "Section 4" or "October 2019".
  - Never an empty heading such as "More information", "Other" or "Overview": name what's there ("Questions and the full agreement").
  - Sentence case, 70 characters or fewer, keywords first, no full stop.
  - No questions as headings: they push the keywords to the end.
  - Never a lone subheading: at least two at any level. Don't skip levels, and use no more than three or four.
- **Use short, sharp paragraphs:**
  - one topic per paragraph, with the topic in its first sentence; start headings, paragraphs, bullets and links with their keywords, because scanners read only the first few words of a line
  - most paragraphs 2 or 3 sentences, up to 6 in a long report
  - a link from each paragraph to the next, and no paragraph opening with an unclear "This" or "These"
  - a one-sentence paragraph when something needs emphasis, but not often.
- **Say each thing once.** Move detail that isn't part of the main line to an appendix or a reference section.

### 5. Present it well
- Leave white space. Use bold sparingly: for a word the reader scans for, never on every bullet. Never underline anything that isn't a link. Never write blocks in capitals or italics.
- **Tables** only for exact values or comparisons that prose would bury, never for one or two items. Introduce each table by saying what it shows, not "the table below". Fill every cell (use "nil" or "n/a"), and put units in the column heading.
- **Link text** says where the link goes and makes sense on its own. Never "click here". For files, give the title, type and size: "Annual report [PDF 1.2 MB]".
- Don't rely on colour or position alone to carry meaning.

## Australian conventions (default)
House style is Australian English. Follow Style Manual house style unless a project's own style guide says otherwise. Code, commands, quoted UI text and other people's exact words keep their own form.
- **Spelling:** Australian (-ise, -our, -re: organise, colour, centre; judgement; licence/practice as nouns, license/practise as verbs).
- **Numbers:** numerals for 2 and above, words for zero and one, words at the start of a sentence (or rearrange it). Always numerals for measurements, money, percentages, dates, times, ages and steps. Use one form for one count throughout: not "Three failed" then "the 3 files". Commas from 4 digits: 1,750. Big round numbers: 2.5 million.
- **Dates and times:** 31 December 2026, Thursday 31 December (no commas, no "1st"). Spans in words ("from 2015 to 2019"); financial years with an en dash (2025–26). Times: 8:30 am, noon, midnight.
- **Change in real amounts:** "now $70, up $20", not just "up 40%". Write "15%" with numerals; "per cent" is two words.
- **Shortened forms:** expand at first use, full term first: "Department of Social Services (DSS)". Skip shortened forms used only once or twice. No full stops: NSW, Dr, Ltd. Write "for example" and "that is", not "e.g." and "i.e.". Never "etc.".
- **Punctuation:** single quotation marks ('like this'), double only for a quote inside a quote. No comma before the final "and" unless it prevents confusion. No em dashes: use a comma, brackets, a full stop, or a spaced en dash ( – ) for an aside. No "and/or" and no slashes between words.
- **Inclusive language:** mention age, disability, gender or culture only when relevant. People with disability (person-first), older people (not "elderly"), singular "they" when gender is unknown. Full guidance, including First Nations terms, is in `references/style-manual.md`, section N.

## Storytelling (biographies, documentaries, histories)
- **Tell, don't quote.** Paraphrase in plain words: "He was furious when his mother sold his computer," not a block of the person's own lower-case post.
- **Quote only when the exact words matter.** That means threats, the wording of an allegation, a catchphrase, or a contradiction where the wording is the point. Use at most one short quote per paragraph, and never stack quotes.
- **Tell events in date order, and weave later statements in at the event:** "As a child he…; years later he said…"
- **Keep one main line.** Use a later remark only where it settles a fact, never as a running aside; a paragraph that jumps from 1997 to 2013 to 2026 loses the reader. When adding new research to an existing story, place each fact at its date and re-read the whole section, rather than bolting paragraphs on.
- **Summarise runs of evidence in one sentence carrying all the citations.** For example: "Every age he gave over the years fits that date [3][4][5]."
- **Let footnotes carry the sourcing.** State facts plainly. Keep attribution only where it changes the meaning: allegations, unverified claims, and conflicting accounts.
- **Check every source once before handing over.** Open each link or identifier: a link that doesn't resolve, a reference never cited in the text, or a tracking parameter in a URL is a deeper fault than any wording problem.
- **Base it on evidence.** No cause-and-effect claim the sources don't support.

## Messages sent as the maintainer (emails, GitHub issues and comments, DMs, posts)
These go to one real person or group, in the maintainer's voice. They are not reports.
- **Write to that reader.** Principle 1 still applies, but the reader is the named person, not an outsider. Don't explain what they know better than you (a maintainer knows their own tools).
- **Sound like a person.** Open with a greeting and who the maintainer is in one line, then the ask. Use contractions and "I". No bold section headings and no report structure.
- **Keep it short.** Aim for under about 150 words: who you are, what you're offering or asking, one or two questions. Leave out detail the reader can ask for.
- **Subject lines work like headings:** main point first, short and specific.
- **Show the draft and ask before sending.** Notes for the maintainer go after the draft, kept apart from it.

*Why:* the maintainer rejected a 225-word, headed GitHub issue to a stranger as needing to be "more human and more concise" (2026-11-30).

## Review before handing over
Run these in order. Each catches what the one before misses.

1. **Reader check.** Re-read as someone who knows only what's on the page. Is the main point in the first two lines? Could they say what to do after one reading? Is every name, term and acronym explained at first use?
2. **Structure check.** Familiar order, headings that state the point, short paragraphs with one topic each, nothing said twice.
3. **Sentence check.** Active voice, strong verbs, no noun trains, most sentences near 15 words and none over 25, plain words (check `references/word-swaps.md` for long pieces).
4. **AI-tells check.** Scan for the strong tells in `references/ai-tells.md`: "not X but Y", one-line closers, staged run-ups, inflated significance, text describing itself, bold labels on every bullet, em dashes, chat leftovers. When several cluster in a paragraph, rewrite it from its point rather than patching phrases.
5. **Conventions check.** Australian spelling, numerals for 2 and above, dates as 31 December 2026, single quotes, no "e.g./etc.", lists punctuated by type.
6. **Facts check, after any rewrite.** Every fact, name, number, date, condition, limit and honest hedge is still there and unchanged, and nothing was added that the source didn't give (such as a worked-out end date). Rewrites most often drop facts when cutting qualifiers, triads and bold-label lists.

Treat any number limit (15 words, 25 words, 3 sentences) as a tripwire for a second look, not a mechanical cap. Some sentences need 27 words; most don't. A readability score is not proof either: formulas can't see order, headings or relevance.

**Testing with a reader.** The only real proof is a reader who can find, understand and use the text (ISO 24495, the plain-language standard). For an important document, give the draft to a subagent with no context and ask it to say, in its own words, who the text is for, the main message and what to do next; fix whatever it gets wrong. For public-facing documents, suggest the maintainer test with 3 to 9 real readers by asking them to explain it back.

## Red flags
| Thought | Do instead |
|---|---|
| "Quoting keeps it accurate" | Paraphrase accurately; the citation keeps it checkable. Quote only when the wording matters. |
| "Readers can look up the term" | They won't. Explain it in a clause. |
| "Formal sounds more professional" | Plain is professional. Swap the official word for the everyday one. |
| "The passive is more neutral" | Name the actor. If the actor is unknown, say so ("someone filed…"). |
| "It's all important, so I'll keep every detail inline" | Keep the story line clean and move reference detail to an appendix. Merge minor points into one cited sentence. |
| "These readers are experts, so dense is fine" | Experts prefer plain language too. Keep the technical terms they use; cut everything else that slows them. |
| "Bold labels make the bullets scannable" | When every bullet is bolded, nothing stands out. Write bullets that start with their keyword. |
| "A closing line ties it together" | A summary closer repeats what the reader just read. End on the last fact or the next step. |
| "Plainer wording loses precision" | Keep the precise fact and say it plainly. If a term can't be simplified without changing the meaning, keep it and explain it. |

## Works with
- Where a project's own style guide is more specific, it wins.
