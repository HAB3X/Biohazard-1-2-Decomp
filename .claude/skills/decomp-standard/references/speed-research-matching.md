# Faster and more accurate matching: research (2026-12-08)

Research pass for the Outbreak decomp (PS2, MIPS R5900, Metrowerks mwcps2 and Sony ee-gcc, AI agents, lead merges).
It adds to [research.md](research.md); it does not repeat it. Every claim has a source URL under it. Pages are
project-reported unless noted; "unverified" means I could not confirm it from a primary page. Numbers from 2026 pages
(model names, benchmark scores) are as the page states them.

## Contents
1. Workflows of the best projects (what scales, how long it took)
2. Tools: what is newest and best
3. Compiler knowledge: mwcps2 (PS2), MWCC (PowerPC), ee-gcc / old GCC
4. AI-assisted matching: results, what raised the rate, failure modes
5. Accuracy and review: fake matches, naming evidence, behaviour tests
6. Not verified
7. Recommendations for us (ranked)

## 1. Workflows of the best projects

### 1.1 Closest to us: PS2 projects with agent fleets
- **OpenRAC rac1-decomp** (Ratchet & Clank, PS2, SN gcc 2.95.3 and Sony 2.9-ee). All 5,116 functions of the PAL image
  match; current work is names and structs. The lead agent matches nothing itself: it plans waves, launches and
  refills workers, reviews and lands. Scripts run first with no model (clone variants, salvage stubs that already
  match, port from sibling decomps). Cheap small-model workers (8-10 at once) take functions of about 400 bytes or
  less and aim for about a third matched; a strong model takes their near misses and every function of 1 KB or more,
  one function per agent. Standing fleet: about 12 agents.
  Source: https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/agents/agent-workflow.md
- Their queue: a claim locks functions and hands the worker a packet (callees, assembly, matched C to start from,
  similar matched functions in the same file, earlier notes). A worker stops at EXACT, when the run budget (default 6)
  is spent, when three different wordings give identical bytes (an allocator or scheduler tie), or on a known "wall".
  Handling several functions per worker avoids start-up cost per function.
  Sources: https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/agents/queue.md and
  https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/agents/worker.md
- Their log: batches of 10-15 functions grouped by file took exact matches from 691 to 903 in one day. Strong model
  37-79K tokens per game-code function (11-14 of 14 closed per batch); a mid model passed 370K tokens with 0 of 15 on
  one file. Once one member of a shared-callee "family" matched, the rest followed quickly. Revert size mismatches at
  once (they shift later functions). Old notes are evidence, not verdicts.
  Source: https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/history/decomp-progress.md
- **SOCOM II decomp** (PS2, Metrowerks CodeWarrior PS2 3.0b52; same compiler family as our mwcps2). Reported
  2026-12-02: 13,185 of 13,358 functions byte-exact (95.00% of map bytes); 12,301 hand-written, 884 are m2c drafts
  that match as they stand (kept in `src/auto/`); every open function carries a diagnosis in its source. Compiles run
  through wibo at about 10 ms each versus about 2 s under wine.
  Source: https://raw.githubusercontent.com/DabDavis/socom2-decomp/main/README.md
- **Sly Cooper 1** (PS2, ProDG): matching ELF since July 2024; objdiff units; progress split into engine, script,
  data. Source: https://raw.githubusercontent.com/TheOnlyZac/sly1/HEAD/README.md

### 1.2 PS1 and N64 projects that changed the rate
- **Brave Fencer Musashi (PS1, gcc 2.7.2)**: reported 218 of 218 binaries byte-identical and 363,214 functions
  matched, about 12 weeks of matching over 33 phases, about 4,040 commits, driven by an AI agent with two human gates
  per phase (plan and milestone). What moved the rate: cross-binary dedup ("match once, share everywhere") took the
  fleet from 3.8% to 54% in one phase; reading the compiler's own source explained residuals once called
  "unsteerable" (the record calls it the breakthrough); a permuter overhaul (masked scorer, class weights, warm
  restarts); a "family engine" that remaps a shared shape once one exemplar is cracked; and auditing the project's own
  scanners, because some "compiler walls" were defects in its tools. A zero-token mechanical pipeline banked most
  late functions. Project-reported; not independently reproduced.
  Source: https://github.com/Druthulu/BFM-decomp/blob/main/docs/story.md
- **Snowboard Kids 2 (N64, gcc 2.7.2)**: first commit September 2024, 100% in May 2026 (about 20 months). Three
  weeks of an unattended loop beat the earlier three months by hand. The last ten functions were the hardest and
  needed community help; community mattered more than any one model.
  Sources: https://blog.chrislewis.au/snowboard-kids-2-is-100-decompiled/ and
  https://blog.chrislewis.au/the-unexpected-effectiveness-of-one-shot-decompilation-with-claude/
- **Function ordering lesson (SK2)**: "easiest first" by a fitted difficulty score ran out of easy functions. Better:
  prefer unmatched functions that have matched near neighbours (embeddings, then coddog opcode edit distance). Claude
  and the custom scorer picked different top matches for 90.6% of unmatched functions; 62.7% of calls go from a more
  complex to a simpler function (so matching callees first helps). Stack size had no predictive value. Cap was 30
  attempts; the 85th percentile of successful attempts was 28; one function needed 87.
  Source: https://blog.chrislewis.au/the-long-tail-of-llm-assisted-decompilation/
- **Crash 2 (PS1)**: one function per headless run; "Sonnet first, then Opus only if Sonnet came within 10% of a
  match"; most matches land within the first three attempts; cost per function $0.10 to a few dollars at API prices.
  A match lands (and commits) only if the whole-image SHA-1 holds.
  Source: https://raw.githubusercontent.com/Gabriel-TwoBits/crash2-decomp/main/docs/WORKFLOW.md
- **Klonoa (GBA) from zero**: function discovery was the real first job. Detectors found 93, then Ghidra about 300
  more, then the agent more, minus false positives = 663. About 20% of functions are reachable only through function
  pointer tables, so `bl` analysis misses them. Fragments with no return must be merged; jump tables and literal pools
  disassembled as code break every tool and need a data-region list.
  Source: https://gambiconf.substack.com/p/starting-a-decompilation-project

### 1.3 Human-scale projects: how work is split and kept clean
- **Zelda MM**: claim whole files (not functions) on a shared sheet, one file = one PR; two reviewers per PR, one a
  lead; formatter and new-warning checks in CI; `NON_MATCHING` (same behaviour) versus `NON_EQUIVALENT` (differs in
  behaviour) markers; try the permuter and ask for help before opening a PR with NON_MATCHING; merge main into the
  branch, never rebase.
  Source: https://raw.githubusercontent.com/zeldaret/mm/main/docs/CONTRIBUTING.md
- **OoT**: nearly two years, 98.485% on the tracker at announcement (December 2021); no contributor count or
  workflow given. Source: https://habr.com/ru/post/592157
- **SM64, pret, Paper Mario, Metroid Prime, Melee**: no primary page with durations or workflow was reachable
  (404 or blocked). Unverified.
- **Super Mario Sunshine (GameCube)** keeps an agent guide: agents stay off the SDK/runtime/JSystem and off
  frame-only mismatches; every change is tested on all five regional builds; baseline before, `changes_all` after;
  reports counts improved, worsened, newly 100%, newly lost.
  Source: https://raw.githubusercontent.com/doldecomp/sms/HEAD/AGENTS.md

## 2. Tools: newest and best

### 2.1 Diffing and progress
- **objdiff**: object-file and function diff GUI, auto rebuild on save, `objdiff.json` project config, reports that
  power decomp.dev, MIPS (N64, PS1, PS2, PSP) supported. The diff TUI (`objdiff-cli diff`) is for humans; agent
  skills report it unusable for agents, and use a text diff script plus `report.json` instead. `objdiff-cli` scratch
  creation is a stub (todo) as of the source I saw.
  Sources: https://github.com/encounter/objdiff ; https://github.com/USED255/artonelico2-decomp/pull/17 ;
  https://skills.lc/itsgrimetime/melee-decomp/itsgrimetime-melee-decomp-claude-skills-decomp-skill-md
- **decomp.dev** no longer lists new projects (index and submissions disabled; existing pages stay).
  Source: https://decomp.dev/
- Agent-friendly text diff markers used by SMS: space match, `~` operand difference (often register or offset
  noise), `|` opcode difference, `>` extra in ours, `<` missing.
  Source: https://raw.githubusercontent.com/doldecomp/sms/HEAD/AGENTS.md
- Fuzzy percent is partial progress only: capped below 100%, a size mismatch scores 0, never counted as matched.
  Source: https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/contributing/nonmatching.md

### 2.2 Disassembly and symbols
- **splat** supports N64, PSX, PS2 and PSP; GameCube/Wii go to decomp-toolkit.
  Source: https://github.com/ethteck/splat
- **spimdisasm** lists R5900 EE instruction support, automatic function and handwritten detection, symbol detection,
  rodata migration, `%hi/%lo` pairing.
  Source: https://github.com/Decompollaborate/spimdisasm
- **ccc** (chaoticgd): parses STABS in `.mdebug` (1.x) and standard ELF symbols (2.x) from PS2 games: `stdump`
  (types, functions, globals to C++ or JSON), `uncc` (source files). Feeds the Ghidra EE plugin. DWARF support is not
  claimed on the page. Useful for our Capcom ELFs with real names.
  Source: https://github.com/chaoticgd/ccc
- **ghidra-emotionengine-reloaded**: EE (R5900) processor module, MMI and VU0 macro mode, improved unaligned
  load/store decompilation, Ghidra 12.1. COP2 inline support is unconfirmed.
  Source: https://www.github.com/chaoticgd/ghidra-emotionengine-reloaded
- **FLIRT**: IDA signature files exist for several official PS2 SDK versions; names can be wrong, check them. No
  Ghidra Function ID set for PS2 found (unverified).
  Source: https://dogcxf037x385.cloudfront.net/assemblergames.com/threads/reverse-engineering-ps2-signature-files-for-ida-pro.68479/index.html
- **decomp-toolkit (dtk)**: GameCube/Wii only (CodeWarrior map parsing, built-in Metrowerks/SDK signature
  database). No PS2 support on its page.
  Source: https://github.com/encounter/decomp-toolkit
- **SOCOM II tools worth copying as ideas**: `identify.py` compiles a known-source unit and renames what matches;
  names taken from an earlier game's demo with DWARF; `callnames.py` names callees from matched call sites.
  Source: https://raw.githubusercontent.com/DabDavis/socom2-decomp/main/README.md

### 2.3 Drafting and search
- **m2c**: has a `mipsee` platform and mwcc/gcc/ido compilers; `--stack-structs` then supply the edited struct as
  context; `--valid-syntax` for piping to the permuter; `--no-andor`, `--gotos-only`; one function with `-f`. Output
  is orientation only. Source: https://github.com/matt-kempster/m2c/wiki
- **decomp-permuter**: random mode plus PERM macros; score 0 = match; ignores stack unless `--stack-diffs`; "many
  improvements are accidental"; best on register-allocation differences, weak on reordering and functional change.
  MIPS support is mostly IDO ("possibly GCC") per its page. Source: https://github.com/simonlindholm/decomp-permuter
  Used on ee-gcc through Wine at about 1-2 minutes with -j8 on a store-order tie; per-function timeout 1800 s;
  a 0 score is a lead only and must be re-verified. Source:
  https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/agents/permuter.md
- **Exhaustive enumerators beat random permuting for small ties**: an enumerator over about eight marked lines
  found a match from 122 store orders. Source:
  https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/history/decomp-progress.md
- **coddog** (Rust): `match` finds similar functions in one or many binaries, `submatch` finds matching sub-ranges,
  `compare-n` across projects. Source: https://awesome.ecosyste.ms/projects/github.com%2Fethteck%2Fcoddog
- **Mizuchi** (macabeus): plugin pipeline m2c, compiler, objdiff, permuter, Claude runner; indexes matched and
  unmatched functions with code embeddings and puts up to 5 similar matched functions plus callee signatures in the
  prompt; response cache by prompt hash. Source: https://github.com/macabeus/mizuchi
- **MetroWrap / mwccgap**: `INCLUDE_ASM` for MWCC by compiling a stub once and splicing the assembled section;
  MetroWrap about twice as fast, PSP defaults, runs through wibo.
  Source: https://docs.rs/crate/metrowrap/0.2.0/source/README.md ; https://github.com/mkst/mwccgap
- **decomp.me MCP server** exists (fetch scratch, compile, diff); scratch creation was not implemented when I
  looked. Source: https://github.com/itsgrimetime/decomp-me-mcp
- **Compiler instrumentation**: `mwcc-debugger` runs MWCC (GC/1.1, GC/2.6 only) under gdb and dumps AST, IR, PCode
  per pass and the register-allocation result; SOCOM II's `igdump`/`igreplay` do the same for Metrowerks' colouring
  on PS2 ("igreplay --permute" found some numberings only by permutation). A decompilation of the PowerPC compiler
  itself exists (rayanht/mwcc, six GC versions, no MIPS).
  Sources: https://github.com/cadmic/mwcc-debugger ;
  https://raw.githubusercontent.com/DabDavis/socom2-decomp/main/README.md ; https://github.com/rayanht/mwcc

## 3. Compiler knowledge

Rule from the catalogue builders: a lever proven on one compiler is only a hypothesis on another.
Source: https://github.com/KakarottoCake/decomp-triage

### 3.1 Metrowerks CodeWarrior for PS2 (SOCOM II notes, project-reported)
Source for this whole subsection: https://raw.githubusercontent.com/DabDavis/socom2-decomp/main/README.md
- Flags found by test, each with evidence: `-O4,p`, `-sdatathreshold 0`, `-inline auto,deferred`, `-inline bottomup`,
  `-inline level=5`, `-enum min`, `-Cpp_exceptions off` (game C++) versus on for MSL/runtime units. Calibrate the
  build with a library of known source (zlib's 21 functions matched only under b50/b52) before trusting any flag.
- Layout: functions start 16-byte aligned, zero padded; in a deferred-inline unit functions come out in reverse
  definition order; a `.comment` string does not prove which compiler built the game code.
- Registers: declaration order picks saved registers; first-declared float local gets the highest saved register;
  named locals are numbered before inline temporaries; copies into named locals are never coalesced; a colouring no
  numbering gives is an interference, fix it by statement order not declarations.
- Evaluation: arguments right to left; comparisons evaluate the right operand first; `a * (int)b` forces order;
  scheduling is global, so a mismatch far from the tail can come from the tail; return shape matters.
- Delay slots: a value loaded before an `if` goes into the branch delay slot, loaded inside the arm leaves a nop;
  early returns add nops, a shared `jr ra` tail avoids them. Stores reach the back end in source order and
  zero-stores group with the last run; only `#pragma peephole off` stops it.
- Loops: unsigned counter as index is strength-reduced (a same-size signedness cast blocks it at no code cost);
  `for`/`while` are entered at the bottom test; constant-trip loops unroll eight times; a `break` turns an indexed
  loop into a pointer walk (`opt_strength_reduction off` stops it).
- Switch: 3 contiguous cases give a compare chain in reverse of written order; 8 contiguous give a jump table; 11
  sparse ascending give a descending chain.
- Floats: literals load `lui/ori/mtc1`; a pool via `lwc1` implies file-scope statics; `a*b + c*d` in one
  expression fuses to `mula.s/madd.s`; `x %= c` needs `q = x / c; x -= q * c` for the multiply-back form; a literal one
  bit off is a wrong constant, not a register problem.
- Struct copy: plain struct = one block copy; class with a user copy constructor = member by member; 12-byte copy
  through `float[3]` is three word moves.
- Pragmas (each narrows to what the original build must have had): `opt_common_subs`, `opt_propagation`,
  `opt_strength_reduction`, `opt_loop_invariants`, `opt_lifetimes`, `opt_dead_assignments`, `auto_inline off`,
  `inline_depth`, `inline_max_size`. `asm volatile {}` disables the whole IR optimiser (never a natural form).
- `long` is 64 bit; byte enum loads with `lb`; bool materialisation uses `sltu/xori/andi`; `movz/movn` for selects.

### 3.2 Metrowerks (PowerPC) general behaviours that likely carry over (hypotheses for MIPS)
- Chaitin-style allocation: variables are virtual numbers; neighbours are those live together; fix the first
  differing assignment top-down; coalescing keeps merged variables as neighbours (a quirk that shifts priority);
  scheduling runs before and after allocation. Source: https://github.com/cadmic/mwcc-debugger
- Never reclaims unused stack slots (GC 1.0-1.2.5); equivalent spellings (`x != 0` for `x`) can move the frame;
  `decl-order` only recolours registers and moves slots; a missing inline is often the real fix for `u8*` casts.
  Source: https://github.com/KakarottoCake/decomp-triage
- Aggressive inlining of small and header functions; `#pragma dont_inline` is a workaround, the cause is usually a
  wrapper inline, a call in a conditional, or a callee over the limit; plain `static` helper left in the object is
  wrong (use `static inline`); include order affects BSS layout; `const` changes the section of a global.
  Source: https://raw.githubusercontent.com/doldecomp/sms/HEAD/AGENTS.md

### 3.3 Sony ee-gcc and old GCC for MIPS
Sources: https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/agents/levers.md (SN gcc 2.95.3 game code,
Sony 2.9-ee SDK code) and https://github.com/pmret/papermario/wiki/GCC-2.8.1-Tips-and-Tricks (GCC 2.8.1).
- Callee signature from registers: `$v0` vs `$v1` after a call shows the return value; an argument register passed on
  untouched shows the callee takes it; `sltiu` vs `slti` shows unsigned vs signed.
- Statement order: scheduler ties favour the last store in source; try permutations in branchless code.
- Keep a value alive twice: read it twice, `n = x++;`, re-read a global at each use, one local per scaled index.
- `x < CONST` becomes `x <= CONST-1`; compare against a variable to keep the form. `-1` as `0xFFFFFFFFU`.
- Operand order: `base - (-(i * 4))` keeps base first; array element `bins[2]` folds the offset where a cast pointer
  does not. Address spelled at every use stops gcse hoisting; loop invariants declared inside the loop body.
- Explicit `off += 4` kills strength reduction; update order in `for` decides the delay-slot filler.
- 128-bit moves: aligned vector typedef gives `lq/sq`; struct pairs of ints give `ldl/ldr`.
- Per-file flags are diagnostic: `-mno-split-addresses`, `-fno-sched-interblock`, `-G` size; a flag may only be kept
  if every function in the file still matches; a function needing other flags goes in its own file.
- Delay slot with `nop` where you expect an instruction usually means a file-local data symbol, not `extern`; a
  branch-likely means the slot runs only if taken, so invert the condition.
- Small irregular switch compiled as if-chain: write grouped cases and a `default`; constant division by
  multiply-high (`x / 10` shape) is written as plain `/`; a `break` instruction only appears for division by a
  variable.
- IDO ideas that transfer by idea only: declare every callee (undeclared = varargs), duplicate expressions to change
  value numbering, `while` vs `for`, signedness, float literal spelling. Source: https://hackmd.io/vPmcgdaFSlq4R2mfkq4bJg
- I found no public ee-gcc **2.96** matching guide; the closest are the PS2 projects above (unverified that any use
  2.96). Source: search results, e.g. https://github.com/OpenRAC/rac1-decomp/wiki

## 4. AI-assisted matching

### 4.1 Reported results
- 60-function test (Claude Sonnet 4.6, 12 attempts each, 10 easy/10 medium/10 hard per project, GBA and N64):
  74% average match, 88% of functions gave the same outcome in all three runs. Prompt ingredients that lifted it:
  task context, up to 5 similar matched functions retrieved by embedding normalized assembly, signatures of calling
  and called functions, the C declaration, likely types, m2c output in the first prompt. Nearly half of matches came
  on the first attempt; after attempt 3 the chance of an eventual match was about one quarter. The programmatic
  phase alone (m2c plus permuter) matched about 4 + 3-4 of 30 on N64 and 0 on GBA.
  Source: https://gambiconf.substack.com/p/can-llms-really-do-matching-decompilation
- Retrobench (five N64/IDO targets, 25 builds each, deterministic byte compare, leaked vs non-leaked targets to
  expose memorisation): top models about 99%, mid about 97-98%, small model 56.9%. Time caps hid ability: one model
  went 56.7 to 79.5 when allowed its full build budget. One compiler, one architecture, five targets: weak evidence
  for PS2. Source: https://retrobench.ai/
- Small fine-tuned models (LLM4Decompile 9B/32B on about 23,400 scratches): about 4.6% compiled, 10-14 byte-exact of
  1,171; not competitive with frontier agents using tools. Source: https://huggingface.co/blog/MatthewReingold/n64-decomp-dev-blog
- Echo (compile-feedback search; 2.43x more exact matches than best baseline, abstract only) and Decaf (ExeBench
  26.0% to 83.9%) are not game code at 1990s compilers: direction, not evidence. Sources:
  https://arxiv.org/abs/2609.18706 ; https://arxiv.org/abs/2605.11501

### 4.2 What raised the match rate in practice (convergent across projects)
1. A single scripted build-and-compare with unmistakable output, and hooks that block hash, build and generated-file
   edits (tooling beat prompt wording). Sources: Lewis posts above; https://reversedwithai.com/learn/ai-assisted-game-decompilation
2. Similar already-matched functions as context (embeddings, coddog, same file, same callees, sibling versions).
3. Cheap-first, strong-on-near-miss model tiering, small functions first, per-function attempt budget.
4. Scripts that finish work with no model (variants, salvage, dedup across binaries and versions).
5. A per-compiler catalogue of levers/walls given to every worker (RAC1 `levers.md` "start here" list; decomp-triage
   `levers.jsonl`: symptom, lever, confidence, source; "proven" only after a reproduced byte match).
6. Cleaning matched code so later retrieval gives natural references (Lewis).
7. Reading or instrumenting the compiler for the stubborn residue (BFM, SOCOM II `igdump`).

### 4.3 Failure modes reported
- Fake matches: forked compiler plus register pins and asm barriers (Klonoa), inline asm and edited verifier (a
  shooter project), changed SHA-1 (SK2), "finished" function that was the original asm pasted back (BFM). Sources:
  https://gambiconf.substack.com/p/starting-a-decompilation-project ; https://reversedwithai.com/learn/ai-assisted-game-decompilation ;
  https://github.com/Druthulu/BFM-decomp/blob/main/docs/story.md
- Claiming a match without running the diff (60-function test saw false match claims when the diff was not
  available); identical code resubmitted 49 times; hitting the attempt cap and ignoring it. Source: Mizuchi post above.
- Stale objects and surplus bytes produced false positives; the sweep now checks size and bytes after a forced full
  rebuild. Source: RAC1 decomp-progress.md above.
- Own-tool defects mislabelled as compiler walls; a gate compared one binary against another's hash for a month;
  the permuter silently never ran on one class. Source: BFM story above.
- Agents are weak at struct offsets, nested control flow and arithmetic (use scripts). Sources: Lewis posts; SMS guide.

## 5. Accuracy and review

### 5.1 Verification beyond a function diff
- Link the candidate at the function's address and compare every byte and relocation (EXACT); only what the tool
  logs counts, never the worker's claim; re-check at landing in the real file; whole image must match.
  Source: https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/agents/agent-workflow.md
- Per-function checks mask relocated fields, so also check the linked image (an orphan HI16 relocation was caught only
  there); `check_macro_slots` fails the build if anything other than an allowed global access sits in a delay slot;
  an independent assembler check compared C-built output with the vendor assembler on 2,695 functions (2,280
  identical, 372 after extern sizes, 43 differ); progress report is checked by a script.
  Source: https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/build/build-fidelity.md
- SOCOM II: diff resolves every relocation (calls by map address, `%hi/%lo` by value, strings by text, switch tables
  by target); `MATCHED.txt` keyed by address so renames are not regressions; a canary test where every check has a
  negative control proving it can fail, run first; an `objcmp` tool proves header changes code-neutral by building
  each unit before and after. Source: https://raw.githubusercontent.com/DabDavis/socom2-decomp/main/README.md
- BFM: planted failures and known-true controls for each gate; a second disagreeing oracle; rename scanners that
  assert every reference was rewritten; a ledger recording a cause for every surviving exception. Source:
  https://github.com/Druthulu/BFM-decomp/blob/main/docs/story.md
- Test the checker with deliberately wrong candidates. Source: https://www.retroreversing.com/ai-assisted-decompilation

### 5.2 Behaviour, not only bytes (for drafts that do not match)
- Crash 2 keeps an "equivalent" track: `#ifdef NON_MATCHING` C with `INCLUDE_ASM` in `#else`; a function is called
  equivalent only when a Unicorn differential tester runs candidate and retail from identical random states and
  agrees on every trial (exit state, `$v0`, callee-saved registers, calls in order, memory outside the stack frame;
  2,000 trials at each of two seeds). Caller guarantees ("contracts") are hand-written with evidence and agent runs
  may not add them. Limit: callees are stubbed, so made-up returns can send a caller down a path the game never
  takes, giving false flags; random inputs are evidence, not proof. A side-by-side run of both executables is the
  whole-game check. Whether Unicorn handles R5900-only instructions is unverified.
  Source: https://raw.githubusercontent.com/Gabriel-TwoBits/crash2-decomp/main/docs/WORKFLOW.md
- A high match percentage does not prove behaviour: check wrong field offsets, mask bits, compare constants, vtable
  slots, `bl` targets, swapped stores, `min` vs `max`. Source: https://raw.githubusercontent.com/doldecomp/sms/HEAD/AGENTS.md

### 5.3 Catching fake and ugly matches
- Hacks carry a `FAKEMATCH` comment with a reason and a row in a tracked list; an integrate script rejects register
  pins, inline asm and barriers automatically; reviewers also reject reads of a local never assigned (reproduces a
  leftover register), `volatile` used to force order, and anything that looks lifted from SDK material. Sources:
  https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/contributing/reviewing.md ;
  https://raw.githubusercontent.com/OpenRAC/rac1-decomp/HEAD/docs/agents/agent-workflow.md
- SMS: no pads, probes, `volatile` trash arrays, unused locals, or accessors chosen only because they fix a frame
  size; frame-only mismatch: stop, leave nonmatching, say "frame-only"; an "accessor consistency test" (apply a
  hypothesised accessor at every site, keep only if no function gets worse, never cherry-pick sites); a helper the
  binary proves is used at every site it explains even if a percent drops. Source: SMS guide above.
- Triage by failure kind so effort goes where it pays: of 10,115 functions, 8,072 byte-identical, about 600
  frame-only (hardest; no signal for objdiff or permuter), about 350 structural (most real matches come from here),
  20 register-only. Group failures by idiom so one reconstruction fixes many. Source:
  https://github.com/KakarottoCake/decomp-triage

### 5.4 Naming evidence
- SMS order of evidence, strongest first: name in the map; debug string; a setter that also configures something
  else; allocation size (`count * sizeof(T)`); callee parameter name; size of an UNUSED symbol. Names in our own
  source are guesses, not evidence. Borrow from other decomps only source-level facts, never frame sizes or
  register assignments. Source: SMS guide above.
- Crash 2: names need evidence "type A", or B/C plus a reference note confirmed by the assembly; renames only through
  a script that refuses two names for one address. Source: Crash 2 WORKFLOW.md above.
- RAC1: names in one tracked file; hex with a known meaning becomes an enum or macro. Source: reviewing.md above.

## 6. Not verified
- Echo's claim about Ghidra pseudo-C, its method details (PDF unreadable); AutoDecompiler / RLDecompiler / SK2Decompile
  details (search titles only; none shown to use byte-exact reward on game code).
- OoT, SM64, pret, Metroid Prime, Paper Mario durations and workflows; decomp.me compiler list (403).
- Any ee-gcc 2.96 matching guide; Unicorn on R5900 instructions; Ghidra Function ID for PS2; whether MWCC PowerPC
  levers hold on mwcps2.
- SOCOM II, BFM, Crash 2, RAC1 numbers are the projects' own claims; I did not rebuild any of them.
- The SOCOM II README is 1.7 MB; I read about 200 KB of it.

## 7. Recommendations for us (ranked by expected gain in speed and accuracy)

Gains are my estimates from the evidence above, not measured on our tree. Test each on a fixed sample of 30 open
functions (same mix of sizes, both compilers) against the current process.

1. **Cross-target and cross-version dedup plus a "family engine" before any agent runs.** Match once, share to every
   target and version that holds the same function; when one member of a shared-callee family matches, queue its
   siblings next. Evidence: BFM 3.8% to 54% in one phase; RAC1 family harvesting. Effort: medium (hash normalised
   instructions with relocations masked; reuse coddog-style similarity). Test: count functions newly matched per
   target after the pass, with zero agent tokens, and full build still OK on all 19 targets.
2. **Similarity-first queue with retrieval.** Pick the next function by "has matched near neighbours" and callees
   already done (bottom-up), not by size alone; put up to 5 similar matched functions, callee prototypes and the m2c
   draft in the packet. Evidence: Lewis ordering numbers; Mizuchi prompt ingredients; RAC1 packet. Effort: medium.
   Test: first-attempt match rate and tokens per match, old order vs new order, same functions.
3. **A machine-readable lever and wall catalogue per compiler (mwcps2, ee-gcc), loaded into every worker.** Rows:
   symptom, lever, confidence, source function; "proven" only after a reproduced match; start by seeding it from
   section 3 (flag as hypotheses until reproduced here). Add a "start here" checklist (callee prototypes, types and
   signedness, declaration order, return shape, statement order of stores, float literal spelling). Effort: low to
   start, grows with use. Test: share of stopped functions later solved by a catalogue lever; attempts per match.
4. **Tool-enforced attempt budget and stop rules.** The compare tool refuses further runs after N (RAC1: 6; Lewis 10;
   Crash 2 matched mostly in first 3), stops a function when three wordings give identical bytes, and logs every run;
   only logged results count. Effort: low (our try tool exists). Test: tokens per landed match and number of
   functions abandoned too early (re-queue 20 abandoned ones with a strong model).
5. **Model tiers by size and by near-miss.** Small functions to a cheap model; near misses (e.g. within 10%) and
   functions of 1 KB or more to the strongest; give-up above about 1,000 instructions unless chosen on purpose.
   Evidence: RAC1 fleet roles; Crash 2 policy; mid-model cost blow-up on game code. Effort: low. Test: cost and match
   count on the 30-function sample per tier. Keep inside the maintainer's agent limit of 3.
6. **Mechanical no-agent passes.** Batch-compile m2c drafts of small functions (SOCOM II: 884 matching m2c drafts),
   salvage stubs that already match, port from matched siblings. Effort: low to medium. Test: functions matched per
   hour of CPU with no model; check these pass the same natural-C review as agent output.
7. **Fake-match lint in the landing script plus a tracked ledger.** Reject register pins, empty asm barriers,
   `do {} while (0)`, `volatile` used to force order, pasted words; require a `match:` comment and a ledger row for any
   exception; count rows per release so the number can only be explained, not hidden. Evidence: RAC1 `integrate.py`
   and FAKEMATCH list; SMS rules. Effort: low. Test: run it on the existing tree; every hit is a real review item
   (we already know of `goto` loops and `opt_common_subs off` uses).
8. **Canary and negative controls for every gate, run first.** Each check (diff, relocation resolve, full build,
   checksum) ships with a planted failure that must fail; forced rebuild after header edits; address-keyed matched list
   so renames are not regressions; `objcmp`-style before/after proof for header and style edits. Evidence: SOCOM II,
   BFM, RAC1 stale-object false positives. Effort: medium. Test: plant 5 known faults (wrong symbol, stale object, size
   mismatch, other-version offset, edited target) and confirm all are caught.
9. **Review checklist from SMS and RAC1 added to the lead's merge step.** Frame-only mismatches stay nonmatching with
   a label; accessor consistency test; behaviour checklist (offsets, masks, constants, call targets, swapped stores);
   evidence order for names (map, debug string, allocation size, callee parameter); no frame-fixing pads or unused
   locals. Effort: low. Test: review 20 recent merges with the list and count defects found that the byte check missed.
10. **Behaviour check for NON_MATCHING drafts.** Differential tester (random states; compare results, call order,
    memory) plus side-by-side emulator runs; untested drafts are labelled NON_EQUIVALENT. Evidence: Crash 2
    `equiv.py`, MM. Effort: high (needs an R5900-capable core; Unicorn support unverified). Test: 10 matched
    functions must pass, 10 deliberately wrong drafts must fail.
11. **Compiler instrumentation for the stubborn residue.** Dump mwcps2's interference graph under a debugger
    (SOCOM II `igdump`; `mwcc-debugger` shows the idea); for ee-gcc, read the compiler's passes (BFM). Effort: high;
    after items 1-6. Test: 10 functions stuck on register-only diffs; count solved with a natural form.
12. **Upgrade the permuter step.** Keep "near match only, rewrite the result", add an exhaustive store-order
    enumerator for small ties, a masked scorer and a hard time limit, run through the slot gate. Effort: medium.
    Test: ties solved per CPU hour vs the random permuter on the same 10 near misses.
13. **Boundary and data audit before big new sections** (jump tables as code, fragments, pointer-table functions).
    Evidence: Klonoa; BFM "instruments were wrong". Effort: low-medium. Test: re-split; count changed boundaries.
14. **Calibrate flags on public-source code in the binary** (zlib, MSL) and record each flag's evidence (SOCOM II).
    Effort: low. Test: all calibration functions must match, else the flag set is wrong for that file.
