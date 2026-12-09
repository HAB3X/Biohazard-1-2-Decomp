# Language-specific rules

Read the section for the language you're writing. These add to the general rules; they don't replace them.
If the project has its own style guide, formatter config or CLAUDE.md, those win. Follow the existing codebase's conventions unless they're actively harmful, and if so, raise it rather than silently diverging.

## Contents
- C++: ownership, types, errors, porting across architectures
- Swift: API design, concurrency, SwiftUI performance
- Python (tools and scripts)
- Shell scripts

## C++

**Resources and ownership:**
- RAII for every resource.
- No explicit `new`/`delete`.
- `std::unique_ptr` for ownership; `std::shared_ptr` only for genuinely shared ownership, with a comment saying why.
- Raw pointers and references never own anything.

**Classes:**
- Rule of zero: let members manage themselves. If you define or delete any of copy, move or destructor, define or delete all of them.
- A base-class destructor is public virtual, or protected non-virtual.
- Single-argument constructors are `explicit`.
- Mark overrides `override`.
- Prefer composition over inheritance.

**Variables:**
- Always initialise.
- `const`/`constexpr` by default.
- Never reuse a variable for two purposes.

**Interfaces:**
- Strongly typed parameters, not bare `int`/`float`/`bool` flags; use strong types for units and IDs.
- Few parameters, with no two adjacent ones that are easy to swap.
- Return values or structs, not out-parameters.
- `[[nodiscard]]` on functions whose result must be checked.

**Globals:** no non-const globals or singletons. Pass dependencies explicitly.

**Errors:**
- One policy per codebase: exceptions, or `std::expected`/`Result`.
- State preconditions, and catch errors early.
- Prefer compile-time checks (`static_assert`, types) over run-time ones.

**Headers:** self-contained; include what you use; avoid forward-declaring things you don't own.

**Views:** pass `std::span` / `std::string_view` for non-owning access.

**Tooling:**
- clang-format;
- clang-tidy (`bugprone-*`, `modernize-*`, `performance-*`, `readability-*`);
- `-Wall -Wextra -Wpedantic -Werror`;
- ASan + UBSan builds in CI, and TSan for concurrent code.

**Hot paths:** see performance.md. Flat data, no per-frame allocation, no virtual dispatch per element.

**Binary parsing:** bounds-check every read; use explicit little/big-endian helpers; never `reinterpret_cast` packed file data onto structs without checking alignment and size.

**Porting and running on several architectures:**
- Don't rely on behaviour the standard leaves undefined or implementation-defined. It differs between architectures, so code that "works" on one silently breaks on another:
  - out-of-range float-to-integer conversion: arm64 and some consoles saturate, x86 gives `0x80000000`;
  - integer overflow;
  - integer division by zero, which traps on x86;
  - reading a narrower return type (`bool`, `char`) through a wider one: x86-64 only sets the low byte.
- If you must match a reference platform's behaviour, make it explicit. Use a helper, a compiler flag such as `-fno-strict-float-cast-overflow`, or a thunk that widens results.
- Buffers and offsets derived from another platform's struct sizes (32-bit pointers, a console's layout) are recomputed with `sizeof` on the new platform and pinned with `static_assert`.
- **Enforce with:** build and test every target architecture, and run a UBSan build (including `-fsanitize=float-cast-overflow`) over the real workload, not just the unit tests.

## Swift

**API design** (from Apple's guidelines):
- Clarity at the point of use beats brevity.
- Write a doc comment for every public declaration. If an API is hard to describe simply, the API is probably wrong.
- **Naming:**
  - name by role, not type, and omit needless words;
  - methods without side effects read as nouns (`distance(to:)`); mutating ones read as verbs (`sort()` / `sorted()`);
  - Booleans read as assertions (`isEmpty`);
  - capability protocols end in -able, -ible or -ing.
- Document the complexity of any computed property that isn't O(1).
- Prefer default arguments over families of overloads.

**Errors:**
- Optional when absence is normal and the reason doesn't matter.
- `throws` with a specific error enum (typed throws where available) when the caller needs to know why.
- `Result` only to store or pass a failure along.
- `try?` only when the error genuinely doesn't matter.
- **Never use a `lastError: String` property as an error channel.**

**Structure:**
- Keep view models and views small. Split by responsibility (data loading, selection, editing, export) long before a file reaches thousands of lines.
- Put headless logic in its own module, separate from UI, so it can be tested without the app.
- SwiftUI re-evaluates `body` often, and a computed property is recomputed on every read. Don't read an expensive computed property (filtering or sorting thousands of items) from `body`, let alone several times. Keep derived collections in state, recomputed only when their inputs change.
- **Observation is per property, so scope it to what each view needs.** With `@Observable` (or `@Published`), writing one key of a dictionary invalidates every view that read the dictionary. If a grid of hundreds of cells reads one shared `[Key: Image]` and results arrive one at a time, every arrival redraws the whole grid on the main thread. Give each cell its own small observable object (a slot holding its state), keep the lookup table of slots `@ObservationIgnored`, and read the slot inside the cell's own view struct, so only that cell redraws.
- **Work triggered by `onAppear` must be deduplicated.** A cell scrolled out and back calls `onAppear` again. Record the request as in flight (in the same slot) and skip repeats, or the work queue fills with duplicates that each trigger another redraw.

**Performance:**
- `final` and `private` by default; value types; `some` over `any` in hot paths.
- Never Codable-encode big binary arrays; use `Data`.
- See performance.md.

**Concurrency:** use Swift concurrency (`async`/`await`, actors), mark UI-bound types `@MainActor`, and keep `Sendable` checking on and treat its warnings as errors.

**Tooling:** swift-format or SwiftLint with warnings as errors; `swift test` in CI.

## Python (tools and scripts)

- **Type hints everywhere,** checked with mypy or pyright in strict mode.
- **Formatting and linting with ruff** (format + lint), warnings as errors.
- **Small modules with a `main()`.** No logic at import time, no global mutable state.
- **`pathlib` for paths, `argparse` for CLIs, `logging` instead of print** for anything non-trivial.
- **Errors:** raise specific exceptions; never use a bare `except:`; never `except Exception: pass`.
- **Binary parsing:** `struct.unpack_from` with explicit endianness, `memoryview`, bounds checks.
- **Dependencies** are pinned in a lockfile, and every new dependency is checked to be real and maintained.
- **Tests with pytest.** Use `-I` (isolated mode) when running scripts on untrusted input directories.

## Shell scripts

- Start with `set -euo pipefail`.
- In one-off commands too, a pipe hides the first command's failure. `make | tail -1` reports success when the build failed. Check the exit status (`${PIPESTATUS[0]}`, `set -o pipefail`) whenever a pipeline's output decides what happens next.
- Quote every variable.
- Use `shellcheck` clean.
- Prefer a small Python script once the logic exceeds about 30 lines or needs data structures.
- Remember macOS ships BSD tools (`sed -i ''`, no `xargs -d`); test on the platform it runs on.
