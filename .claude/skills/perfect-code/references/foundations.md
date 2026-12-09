# Foundations: design, architecture, testing, errors, naming, refactoring

Read this when designing something new, changing a module's interface, writing tests, deciding how to handle errors, refactoring, or writing files that another program (a game, engine or loader) will read.

## Contents
1. Code health and change size
2. Managing complexity (deep modules)
3. Architecture that's easy to extend
4. When to abstract (and when not to)
5. Testing
6. Error handling
7. Naming, comments and size
8. Refactoring and technical debt
9. Writing data that another program reads

---

## 1. Code health and change size

- **Every change must improve overall code health, or at least not make it worse.** There's no perfect code, only better code; and no change that makes health worse is acceptable, however small.
- **One self-contained purpose per change.** About 100 changed lines is reasonable; about 1000 is usually too big; 50 files is too many even if each change is tiny.
- **Separate structural changes from behaviour changes** (Kent Beck's "Tidy First"). Renames, moves and extractions go in their own commit, usually *before* the behaviour change. Each commit then has one intent and can be checked for it.
- **"Make the change easy (this may be hard), then make the easy change."** If a feature is awkward to add, first restructure so it fits naturally, in a separate commit, then add it.
- **Tests go in the same change as the logic they cover.** The build stays green after every commit.
- **Assume every observable behaviour will be depended on** (Hyrum's Law): output order, timing, error text, iteration order. Either deliberately leave it unspecified, or test it.
- **If you rely on a behaviour, test it** (the "Beyoncé rule": if you liked it, you should have put a test on it).
- **Code is a liability.** Delete dead code and duplicate systems. Two systems doing the same job is worse than one.

## 2. Managing complexity (deep modules)

From John Ousterhout's *A Philosophy of Software Design*:

- **Watch for three symptoms of complexity:**
  - **change amplification:** one change needs edits in many places;
  - **cognitive load:** too much to hold in your head;
  - **unknown unknowns:** you can't tell what you need to know. This is the worst one.
- **Prefer deep modules:** a small, simple interface hiding a lot of implementation. A simple interface matters more than a simple implementation.
- **Red flags:**
  - pass-through methods and variables that just forward to something else;
  - two adjacent layers with the same abstraction;
  - many tiny classes that each do almost nothing ("classitis");
  - a name that's hard to choose (the design is probably unclear);
  - having to read another module's internals to use it;
  - code split by *when* it runs rather than by *what knowledge* it needs.
- **Pull complexity down.** The module absorbs complexity and offers sensible defaults rather than exposing knobs. A module has more users than developers.
- **Make modules somewhat general:** the implementation fits today's need, and the interface would fit a few uses.
- **Design it twice.** For anything significant, sketch two genuinely different approaches before picking one.
- **Program strategically:** spend a small, steady share of time on design and cleanup, rather than only "getting it working".

## 3. Architecture that's easy to extend

- **Dependencies point inward only.**
  - The core domain logic never names frameworks, UI, databases, GPUs or file formats.
  - At a boundary, the core defines an interface and the outer layer implements it.
  - Only plain data crosses boundaries.
- **Put I/O (disk, GPU, network, OS) behind ports with adapters** ("hexagonal architecture"), so the core can run from a test or a script without real devices.
- **Treat published interfaces as far more costly to change than public ones.** Published means used by anything you can't update in the same commit: plugins, mods, file formats, save data, other repos. Keep published surfaces small, and version them.
- **Enforce the layering mechanically** (build-system visibility plus an import check), not just by convention.
- **Record where data came from at the moment it enters, and answer each question in one place.**
  - When a value is loaded, opened or received, store its provenance with it: which archive entry, file, disc or request it came from. Later code reads that record; it never reconstructs the origin by walking a tree, matching display names or guessing from content.
  - Give every question the app keeps asking ("which file pairs with this one?", "can this be saved?") one function that owns the answer. If you find yourself writing a second function that answers it for a new entry point, the first one is missing information; fix that instead.
  - Identify things by a stable key recorded at the source, not by comparing display strings from different sources. The same item can be spelled differently in two places (case, path separators, an extension or not). If strings must be compared, normalise them in one shared function.

  *Why:* when provenance isn't recorded, every entry point (open from a list, from a link, after a reload) re-derives it its own way. Each new path then needs its own patch, the patches drift, and the same bug comes back through whichever path was missed.
- **Every piece of state has one owner that changes it; everything else reads it.**
  - Domain state (pending edits, the current selection, what's loaded) lives in a model object, not in a renderer or a view. A renderer draws what the model says; a view displays it and calls the model's methods.
  - A lower layer never reaches up for state, for example through a closure an upper layer injects so it can ask "do you have unsaved edits?". The maintainer publishes a plain property instead.
  - Setting state does not start hidden work. If selecting something should also load it, that's an explicit action the caller invokes, not a side effect deferred to the next run-loop turn. Hidden deferred work is invisible at the call site, races with the next action, and makes tests wait on timing.

  *Why:* state kept in the wrong layer gets copied, queried through back channels and recomputed on demand. That's how a GPU renderer ends up holding a level's edits and a window ends up holding its save logic.
- **Record significant decisions as ADRs:**
  - a numbered file with Title, Context, Decision ("We will…"), Status and Consequences (including the downsides), plus the options rejected and why;
  - never edit an accepted ADR; supersede it with a new one.

## 4. When to abstract (and when not to)

- **YAGNI applies to speculative features, not to keeping code easy to change.** Don't build features "for later". *Do* refactor, test and keep the build clean, because YAGNI only works if code is easy to change.
- **Rule of three:** tolerate duplication twice; extract on the third occurrence. Extracting too early usually picks the wrong abstraction.
- **"Duplication is far cheaper than the wrong abstraction"** (Sandi Metz). If an abstraction keeps growing flags and special cases, inline it back into its callers and re-extract along the real seam.
- **SOLID is a set of heuristics, not a rulebook.** Aim for code that is:
  - composable;
  - does one job well;
  - predictable;
  - idiomatic for its language;
  - named in the language of the problem domain.

  (This is Dan North's "CUPID".) Dogmatic single-responsibility splitting creates artificial seams.
- **The exception to "don't abstract early":** stable contracts that you *know* several implementations will use, such as a plugin interface. Design those deliberately, record the decision in an ADR, and keep them small.

## 5. Testing

- **Test through public APIs and assert on resulting state,** not on which internal calls were made. A good test only changes when requirements change.
- **One test per behaviour,** not one per method. Structure each test as given / when / then.
- **No logic in tests** (no loops or conditionals). Prefer clear, repeated setup over clever shared helpers.
- **Failure messages show expected, actual and the inputs.**
- **Mix test sizes:**
  - mostly small, fast unit tests;
  - some integration tests;
  - a few end-to-end tests. Google aims for roughly 80/15/5. For UI-heavy code, lean more on integration tests.
  - If a high-level test catches a bug no low-level test caught, add the low-level test.
- **Hermetic and deterministic:**
  - small tests touch no network, real disk, sleep or real clock;
  - tests don't depend on order or share state;
  - flaky tests are fixed or deleted immediately, because flakiness quickly destroys trust in the whole suite.
- **Characterisation tests before changing untested code.**
  1. Write a test asserting the *current* output.
  2. Run it and paste in the actual result.
  3. Don't fix bugs while pinning; fix them afterwards, deliberately.
- **Property-based tests** for parsers, codecs and maths:
  - round-trip (write then read gives the original);
  - invariants;
  - idempotence;
  - comparison against a simple reference implementation.
- **Golden (snapshot) tests:**
  - normalise nondeterministic fields;
  - keep files small and split by scenario;
  - update only through an explicit flag;
  - review every golden diff.
- **Coverage tells you what ran, not what was checked.** Use it as a hint, not a goal. Mutation testing on changed lines shows whether the tests would actually catch a bug.
- **Every bug fix ships with a regression test** that fails before the fix and passes after. Prove it: run it without the fix (or revert the fix), see it fail with the expected message, restore, see it pass. A test that has never been seen failing may not test anything.
- **Wait on a condition, never a fixed time.** In tests, scripts and agent runs, poll for the thing you need (a file appears, a log line prints, a process you started exits, a port answers) with a timeout that reports what it was waiting for. `sleep 10` is flaky on a busy machine and wasteful on an idle one.
- **A skipped test is a silent pass.** Tests that need real fixtures (a disc image, hardware, a large file):
  - find them through one fixtures helper driven by an environment variable, never a hard-coded path from one machine;
  - report the skip count on every run, and treat a rising skip count as a failure. Otherwise the suite goes green on another machine while testing almost nothing.
- **A test that only prints is not a test.** Every test asserts. Turn exploratory "analysis" tests into assertions or move them into a script.
- **A test that suddenly runs to its timeout has failed.** Investigate it; don't raise the timeout. It usually means a behaviour it depended on changed.

## 6. Error handling

- **Separate bugs from expected failures.**
  - **Bugs** (broken preconditions, impossible states) fail fast: assert, `precondition`, abort.
  - **Expected failures** (bad input, missing files, I/O errors) are typed, checked results the caller must handle.

  Using one mechanism for both produces unreliable code.
- **Define errors out of existence first.** Can the API be designed so the error can't happen (e.g. deleting something missing is a no-op)? If not, handle it in one place rather than everywhere.
- **Validate at boundaries; trust inside.** Parse untrusted data into strong types once, where it enters. Code inside works with types that can't be invalid.
- **Errors carry context:** what failed, where (file, offset, ID), and why.
- **Never swallow errors.** No empty catch blocks, no catch-all that returns a default. Every fallback is deliberate, commented and logged.
- **One error policy per codebase.** For C++, decide on exceptions or `std::expected` and stick to it. For Swift, see languages.md.

## 7. Naming, comments and size

- **A name's length and detail match its scope:** a loop index can be `i`; a module-level function needs a full descriptive name. No abbreviations an outsider wouldn't know.
- **Names say what something *is* or *does* in the problem domain,** not its type. If naming is hard, the design is probably unclear.
- **Format and protocol constants get names,** with where the meaning comes from (spec, decompiled function, observation): `kSceneryHasMeshes = 0x1613`, not a bare `0x1613` repeated in three places. A magic number repeated is a fact stated several times that can drift apart.
- **Comments explain *why*,** plus anything not obvious from the code: invariants, units, ownership, lifetime, thread-safety, and performance assumptions. If code needs a "what" comment, simplify the code instead.
- **Write comments as you write the code;** deferred comments never get written.
- **No history essays, no commented-out code, no stale TODOs.** Git keeps history. TODOs carry an owner or issue (`TODO(#123): …`).
- **Size is a review trigger, not a hard limit.**
  - Look hard at any function over about 40 lines and any file over about 400.
  - A long but cohesive algorithm can be fine.
  - Split along a real abstraction boundary, never into pass-through fragments, which create "classitis".
  - Long methods and god classes do correlate with bugs and churn.

## 8. Refactoring and technical debt

- **Refactoring is a series of small, behaviour-preserving steps,** each leaving the system working. Refactor only with tests green.
- **Leave touched code a little better than you found it** (the boy-scout rule), proportionate to the task, in a separate commit. Note any bigger cleanup you find; don't start it mid-task.
- **Prioritise debt by interest:** fix debt in code that changes often. Leave cold, stable code alone.
- **Catch problems as early as possible:** types, then static analysis, then tests, then review. Each later stage is more expensive.
- **Replace big systems incrementally** (strangler fig):
  1. add a seam;
  2. move callers over in small pieces;
  3. delete the old code.

  Big-bang rewrites rarely finish.
- **Before a restructure that spans many sessions or agents, write a short design guide in the repo:** who owns what, how the parts talk, the rules every change must pass, and the migration order. Each step then follows the same plan and a reviewer has a standard to check against. Without one, each session restructures toward its own idea and the pieces don't fit.

## 9. Writing data that another program reads

Editors, converters, patchers and mod tools write data that a different program consumes: a game engine, a loader, firmware. That program's rules are the specification. A writer that matches only its own reader can round-trip perfectly and still crash the consumer.

- **Learn identity and references from the consumer's loader,** not from field names. Find out, from its code or observed behaviour:
  - whether records are found by an ID field or by their position in a list;
  - whether IDs share a namespace across files (a global table filled from several files) or are local to one file.

  Deleting a record from the middle of a list that's referenced by position shifts every reference after it. Renumber and rewrite references through an old-to-new map.
- **Allocate IDs within the consumer's limits.**
  - Respect table sizes and masks: an ID past a fixed-size table becomes an out-of-bounds write in the consumer.
  - Respect parity or range conventions, where the ID's value itself carries meaning.
  - Check uniqueness across everything the consumer loads together, not just the file being edited. "Max ID in this file + 1" is almost always wrong.
- **Recompute derived fields on every edit.** When a field determines the size or meaning of others (a type that fixes list lengths, a count, a flag saying a block follows, a checksum, a bounding volume), one function owns that invariant. Every edit path goes through it, and the result is validated before writing.
- **Enforce fixed field widths.** Writing a longer string or array into a fixed slot overwrites whatever follows, which in an executable can be code pointers. Check the slot's real extent against the consumer, and refuse oversize values.
- **Match the consumer's expected shape, not just its format.**
  - Generated data (collision trees, cull boxes, group sizes, LODs) should look statistically like the shipped data: similar group sizes, similar tree construction, all LOD levels kept.
  - Compare against the shipped data's distribution. Data that's valid but 1000× larger than anything shipped makes the consumer slow or unstable.
- **Test as the consumer reads.**
  - Round-trip tests are necessary but not enough.
  - Add tests that apply the consumer's own rules (resolve every reference by its real mechanism, check table limits).
  - Where possible, load the result in the real consumer: a headless run, an emulator, the native port.

## Sources
- Google engineering practices: https://google.github.io/eng-practices/review/reviewer/standard.html, https://google.github.io/eng-practices/review/developer/small-cls.html, https://google.github.io/eng-practices/review/reviewer/looking-for.html
- Software Engineering at Google: https://abseil.io/resources/swe-book/html/ch01.html (ch11, ch12, ch15)
- Ousterhout summaries: https://danlebrero.com/2021/02/24/philosophy-of-software-design-summary/, https://freshman.tech/philosophy-of-software-design-summary
- Clean Architecture: https://blog.cleancoder.com/uncle-bob/2012/08/13/the-clean-architecture.html
- Hexagonal architecture: https://alistair.cockburn.us/hexagonal-architecture/
- Published interfaces: https://martinfowler.com/bliki/PublishedInterface.html
- ADRs: https://cognitect.com/blog/2011/11/15/documenting-architecture-decisions
- Tidy First: https://newsletter.kentbeck.com/p/tidy-first-example, https://henrikwarne.com/2024/01/10/tidy-first/
- YAGNI: https://martinfowler.com/bliki/Yagni.html
- The wrong abstraction: https://sandimetz.com/blog/2016/1/20/the-wrong-abstraction
- CUPID: https://dannorth.net/blog/cupid-for-joyful-coding/
- Test pyramid: https://martinfowler.com/articles/practical-test-pyramid.html
- Testing trophy: https://kentcdodds.com/blog/the-testing-trophy-and-testing-classifications
- Characterisation tests: https://www.infoq.com/news/2007/03/characterization-testing
- Property-based testing: https://fsharpforfunandprofit.com/posts/property-based-testing-2/
- Mutation testing at Google: https://research.google/pubs/state-of-mutation-testing-at-google/
- The error model (Joe Duffy): https://joeduffyblog.com/2016/02/07/the-error-model/
- Method length study: https://arxiv.org/abs/2205.01842
- Code smells and fault-proneness: https://link.springer.com/10.1007/s10664-017-9535-z
- Refactoring: https://refactoring.com/, https://martinfowler.com/bliki/OpportunisticRefactoring.html
- Technical debt quadrant: https://martinfowler.com/bliki/TechnicalDebtQuadrant.html
- Strangler fig: https://martinfowler.com/bliki/StranglerFigApplication.html
