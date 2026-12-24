# Checks

Every change has to pass two kinds of check. `tools/build.py` proves that the C still rebuilds the games byte for byte; it
needs your disc. The checks on this page keep the code readable; they need no disc and take under a minute (checks.py
runs four at a time, `CHECKS_JOBS=N` to change it, and prints each one's output whole, in order). The pre-commit hook
and GitHub run them all:

```sh
python3 -I tools/checks.py
```

To run them before every commit, install the hook once: `python3 -I tools/firewall.py --install`.

## The ratchet: nothing gets harder to read

`tools/ratchet.py` counts the problems below in each folder and refuses a change that raises any count. The allowed counts
are in `config/ratchet.tsv`. They only go down: when you clean something up, `python3 -I tools/ratchet.py --update` keeps the
lower number, so nobody can bring the problem back later.

It counts per folder, so a clean-up in one folder cannot hide new damage in another. Library code (`libraries/`, and the
subfolders of `include/`) is left out: other companies wrote it, and we keep it as it was.

When it refuses, it prints the problem, the folder and the new lines, like this:

```
src/game/enemies/crow: unnamed field (unk54): 579, and 578 allowed. Instead: name it with evidence; for a newly finished function, use --add.
  src/game/enemies/crow/crow.c:14: t->unk54 = 2;
```

| Problem | What to do instead |
|---|---|
| Name over 40 letters, or one ending in `_candidate`. Capcom's own names, proven by a symbol table, may be longer | Find a short name that says what it does in the game |
| Function with no description | Say above it, in one sentence, what it does in the game |
| Comment naming something that no longer exists | Use the name it has now |
| Raw offset: `*(s32 *)(p + 0x54)`, `FIELD(...)` | Add the member to the shared struct and use it |
| Unnamed field: `t->unk54` | Name it, with evidence |
| Data or a function known only by address: `D_0071A030`, `func_005CB470` | Name it, with evidence |
| Name a decompiler made up: `temp_v0`, `var_s1`, `sp20` | Name it for what it holds |
| `#pragma` or `asm` with no `match:` note | Try without it; if it must stay, say what it forces |
| Hex for a loop's limit or an array's size | Write it in decimal |
| Declaration that disagrees with its function | Make them agree: `tools/duplicates.py NAME` shows every one |
| Numbered file: `crow_2.c` | Name the file for what is in it |
| File that holds one tiny function | Put the function in the file of its part |
| File that does not open with what it holds | Say in a comment at the top how it works |
| Tab, trailing space or line over 120 characters | See [STYLE.md](STYLE.md) |
| Declaration (`extern`, a prototype) inside a .c file | Put it in the header of its part, or include the header that has it |
| Second definition of a type | Use the one in the shared header: `tools/duplicates.py TYPE` shows them |
| Declaration that nothing in the file uses | Delete it |
| `#if` for one game that cuts a block in half | Put whole statements or whole functions under the `#if` |
| In the game's code, a name with a word [GLOSSARY.md](GLOSSARY.md) replaces: `Crow_SetState` | Use the glossary's word: `Crow_SetAction`. Old words with a note, such as "object (for items)", are left to a reader |
| Library file that does not say where it comes from | Name its source and its licence at the top |

### Moving files

Moving code is not damage. The ratchet compares with the commit that last changed `config/ratchet.tsv`, sees which code
moved, and moves its share of each count with it. After a move, `--update` writes the new folders' counts. It needs the
project's history for this, so a shallow clone has to `git fetch --unshallow` first.
A function that only its address named (`func_005C0080`) counts as the same function once a symbol list names it.

### A function you have just finished

A newly finished function often uses fields and data that nobody has named yet. Name what you can. For the rest, run
`python3 -I tools/ratchet.py --add YOUR_FUNCTION`: it allows that function's unnamed fields and addresses, and nothing
else. It refuses a function that was already in the code.

A function counts as new for a game when that game did not build a function of that name before. So File 2's copy of a
function that File 1 already had is new too: `--add` allows it for File 2's file only, and not again for a game that
already had it. A game does not count as having a function of a file for both games while its skip list
(config/<ELF>/<program>.shared_skip.txt) names it. So when File 2 first uses a shared copy, or gets its own copy beside
File 1's, that copy is new for File 2. `--add` allows only the lines of the new copy, never File 1's again. A
NON_MATCHING draft is built into no program, so a function finished from its draft is new too.

### A first draft

The ratchet counts the problems inside NON_MATCHING drafts too. A first draft of a function that had no C before (only
its assembly) is new work, just as a finished function is, so `--add` takes it: run `--add YOUR_FUNCTION` for it (with
`land.py --check --add YOUR_FUNCTION`, since a draft leaves no row of the unfinished pages). It allows the draft's
unnamed fields and addresses, and nothing else. A draft counts as new for a game when that game had no C of that name at
all before, finished or draft; so File 2's first draft of a function File 1 has finished is new for File 2. A draft that
was there already is not new, and may not gain problems. When you finish a draft, `--add` allows only what the finished
code adds: the uses the draft had are in the numbers already.

### After a rebase

If a rebase conflicts in config/ratchet.tsv and you take hab3x's copy, your branch's `--add` allowances are gone. Run
`--add` again for your new functions after the rebase. If it now says "not new" (your functions sit in a commit that
changed the numbers), soft-reset your branch onto hab3x, take hab3x's ratchet.tsv, run `--add`, and make one commit.

### After a merge

Two branches can each lower a folder's count. After merging them, run `--update` once so that the file holds the lower
numbers of both.

## Landing a branch on hab3x

When several people or agents work at once, each works on their own branch in their own worktree and lands it on
`hab3x` with `tools/land.py`. It does the landing steps in one order every time, so nobody writes their own script.
Commit everything first; it refuses to start with uncommitted changes.

```sh
.venv/bin/python -I tools/land.py --check              # 1. rebase onto hab3x, write the lists again, ratchet, checks
.venv/bin/python -I tools/land.py --build              # 2. the clean build; all 19 programs must equal the base
.venv/bin/python -I tools/land.py --land "what changed" # 3. under the lock: rebase again, checks, one commit, land it
```

**1. `--check`** rebases your branch onto `hab3x`. If the rebase stops on a file the tools write (the ratchet numbers,
the unfinished pages, ORIGINAL_BUGS.md, VERSIONS.md, functions.tsv, drafts_broken.txt, a folder's README), it takes
`hab3x`'s copy. If it stops on a symbol list, it keeps both sides' lines, unless the two sides give one name two
addresses or one address two names. On any other file it puts your branch back as it was and names the file: merge that
one by hand. It then makes your branch one commit on `hab3x` with `hab3x`'s ratchet numbers, writes the lists again
(signs.py, skipped.py --mark, bugs.py --write, todo.py --write, versions.py, drafts.py --known, and game_lines.py and
name_lines.py --mark when their check fails) and runs `ratchet.py --add` for the functions your branch finishes. It
finds those from the unfinished pages: what `hab3x` lists and your branch no longer does. Name others, and every new
first draft, with `--add NAME ...`. Library functions are left out, as the ratchet leaves library code out. Doing all
this on one commit avoids the trap in "After a rebase" above. Last, it runs checks.py and says whether anything `hab3x`
gained since your last clean build touches your files.

**2. `--build`** removes `build/` and builds both games through the slot gate, with the object cache every worktree
shares (`<workspace>/objcache`; "The object cache" below says why a hit can be trusted) and the build log in your
scratch folder (`api-run/rewrite/scratch/<agent>/`, or `--scratch DIR`). It compares the 19 program hashes with
`api-run/audit/base-results.txt` and records which commit it built (in your worktree's git folder, not in the repo).
When all 19 are equal it writes `config/<ELF>/functions.tsv` again from that build (`tools/functions.py --from-disc`)
and the lists that read it (the same ones as step 1), and commits what changed as "Lists written again from the clean
build of ...". So a function finished, or put back to assembly, shows on the unfinished pages at once. That commit
changes nothing the build reads, so the build still stands; if the lists ever change a build input (a C comment),
it commits them and refuses: build again.

**3. `--land "what changed"`** takes the merge lock (`api-run/merge.lock`, made with mkdir, and an owner file with your
agent name, the time and your branch). If someone else holds it, it waits (up to `--wait` minutes, 120 by default) and
never removes their lock. Holding it, it rebases again. A clean build stands for the branch only while every file the
build reads that changed since came from `hab3x`, and none of those is one of your files, a header your files include,
a build tool, or a name your code uses that `hab3x` renamed. Otherwise it refuses and says to build again. A symbol
list both sides changed is judged line by line: the build stands when the merged list is the plain union of the two
sides' lines, `hab3x`'s changed lines share no name or address with yours, and your changed C and headers use none of
those names (nor `func_`/`D_` plus one of those addresses); it then compiles your changed C files for every game
and the merge-log line says "rebased over symbol-list-only changes; changed files recompiled". Then it runs
checks.py, makes your branch one commit with your message and "(19 match, checks pass)" on the end, fast-forwards
`hab3x` in the main checkout (only a fast-forward, and only while that checkout is on `hab3x`), adds a line to
`api-run/merge-log.md` (time, agent, old -> new, what, functions matched per game, ratchet allowance, how it was
checked) and releases the lock, but only if the owner file still holds its own line.

If any step refuses, nothing has landed and the lock is released; the message says why and what to do. The agent name
is your branch's name without `hab3x-`; give another with `--agent NAME`. Only on the lead's ruling (a caller-side declaration),
`--raise FOLDER PROBLEM N --reason "lead ruling: ..."` (with --check and --land) raises one ratchet cell by exactly N
after it takes `hab3x`'s numbers; each raise needs its reason, and both go into the commit and the merge-log line. `python3 -I tools/test_land.py` shows the
lock, the fast-forward, the stale-build refusal and the train still work.

### The landing queue (one build for many branches)

A clean build is most of a landing's time. When several branches are ready, hand them to the queue instead of building
each one; one lander (the lead) then lands them all with one build:

```sh
.venv/bin/python -I tools/land.py --check                  # as before: one commit on hab3x, the lists, checks
.venv/bin/python -I tools/land.py --queue "what changed"   # instead of --build and --land; no build
# the lander, in a worktree whose branch has no commits of its own (git worktree add -b hab3x-train ../wt-train hab3x):
.venv/bin/python -I tools/land.py --train
```

**`--queue`** takes the branch only as `--check` left it (no commit since; `--check` records the commit it checked),
with the `--add` names and lead-ruled raises `--check` recorded, and adds it to `api-run/land-queue.jsonl` (a branch
queued again replaces its earlier entry). Your branch is never changed by the train: it uses the queued commit.

**`--train`** holds the merge lock for the whole train. It puts the queued branches on `hab3x` one at a time, in queue
order, each as one commit, the way `--check` does (generated files take the side before it, symbol lists keep both
sides, the lists are written again, its raises and `ratchet.py --add`). A branch that does not go on is dropped. Then it
builds the combined result once, clean (the same build as `--build`), writes functions.tsv and the lists again from that
build, and runs checks.py. If the build or the checks fail, it finds the first branch whose part of the train fails by
halving (each try is a clean build of a shorter train; the shared object cache makes those quick), drops that branch and
tries the rest again. When all 19 equal the base and checks.py passes, it fast-forwards `hab3x` with one commit per
branch, each with its own message and "(train of N: 19 match, checks pass)": the claim is about the combined build, the
commits keep the trees that passed. The merge log gets a line per branch and one for the train, with the functions
matched over the whole train. A dropped branch gets a line in `api-run/land-queue-dropped.md` and the reason in its
worktree's record; fix it, then `--check` and `--queue` again. `--build` and `--land` work as before.

### The object cache

`tools/build.py` keeps each compiled object in a cache that every worktree shares (`BUILD_CACHE=DIR` moves it,
`BUILD_CACHE=0` turns it off). A hit is only served when everything that shapes the object is the same: the file's path,
the compiler command line, the text of the file and of every file the compile reads (headers through `#include`,
assembly through `INCLUDE_ASM`, `INCLUDE_RODATA`, `.include` and `.incbin`, followed through those files' own
includes), the compiler's programs (its folder, and wibo or the native build, whichever runs it) and the tools that turn
compiler output into the cached object (tools/build.py, tools/mwo_sections.py, tools/eegcc.py). An ee-gcc object is
keyed by its worktree too: ee-gcc writes the folder it compiles in into the object's stabs. A file with an include
that can't be followed is not cached. In December 2026 the sound data objects (sebank_tables_f1.c) came out of the cache
stale because the tools were not part of the key; tests/test_build_cache.py keeps each part of the key honest.

`BUILD_CACHE_AUDIT` checks the cache as it is used: `1` recompiles every hit, a share such as `0.02` a random 2% of
them, and any byte difference stops the build (the cached copy is kept as `<key>.o.bad`). `land.py --build` and
`--train` always audit 2%, so a wrong hit cannot hide for long. Each program's log line says how many objects came from
the cache, how many hits were recompiled and equal, and how many were compiled.

### Renaming

`tools/rename.py RENAMES.tsv` renames names across the tree, each in its own game and program
(`old<TAB>new<TAB>game<TAB>src line<TAB>program`; its docstring has the rules). It never renames an address name in
another overlay that has its own function at that address, nor inside string literals or file names. File 2 address
names inside `#ifdef VERSION_F2` lines of shared files are renamed by a File 2 row; File 1 names in File 2's
`*.shared` lists only by a File 1 row; short forms (`func_1C1D40`) with their name. A function another program calls by
its address name (main calling a game function: main links without the game's list) keeps it, and so does a header line
that could mean either overlay's function: those rows are refused, and nothing is written unless `--apply-rest`. A new
function or data name goes into its own program's own list. Another overlay's data (`D_` and an address) that a program
reads by name is renamed there too, and that program's own list gets the new name with the same address. When the reader is
main, the entry goes into the list only main reads (File 1: `config/SLPM_654.28/main-overlay-refs.symbol_addrs.txt`),
never main's own list, which every overlay reads; File 2's main-overlay-refs holds File 1's names, so a File 2 row that
main reads is refused. tests/test_rename.py has a test for each rule. After renaming, run
`land.py --check` and build.

### Publishing from the landing build

`tools/publish/publish.py` reads the main checkout's `build/` and `asm/`. `land.py --place-build` copies the last
landing's build there instead of building again, but only when it stands for `hab3x`: the 19 build folders still say
they were built from the recorded commit with nothing uncommitted, and no file the build reads differs between that
commit and `hab3x` (the rule `--land` uses for a build that stands). Each program's built-from.txt then names `hab3x`'s
commit and where the build came from. After a train this always holds; after a `--land` that rebased over other
changes it does not, and the main checkout is built as before.

## The readable score

The finished count says how much C gives the game's bytes. It cannot say whether a person can follow that C. The readable
score can, roughly: it is the share of the games' own finished functions that pass every test below.

```sh
python3 -I tools/readable.py               # the score, and what stops the rest
python3 -I tools/readable.py --games       # for each game
python3 -I tools/readable.py --by-folder   # for each folder
python3 -I tools/readable.py --file moth_f1.c # what stops each function of one file
```

A function is readable when it has:

- a name, not only an address, of 40 letters or fewer (unless it is Capcom's own, from a symbol table) and with no
  `_candidate`
- a comment above it that says what it does
- no raw offsets and no unnamed fields (`unk54`)
- no data and no calls known only by address (`D_0071A030`, `func_005CB470`)
- no assembly, except instructions the compiler cannot write (the VU0's and other coprocessors') with a `match:` note
  that says why. A function written wholly in assembly never counts.

Functions their makers wrote in assembly are neither finished nor left: the build takes them from the split's assembly,
and `config/<ELF>/functions.tsv` gives them the kind `assembly`, so the unfinished lists and the progress counts leave
them out. `never_c` in tools/functions.py decides which: kernel calls, the start code, and the library functions in its
`HAND_WRITTEN` list, each with its reason (the owner's decision of 2026-12-22: newlib's string and memory functions that
use the EE's 128-bit instructions, sceSifWriteBackDCache, _copyRefImage and func_00116DBC; then libmpeg's
`_rix_*`, `_ri0_*` and _copyAddRefImage and CRI's two cftraw_CnvMbRAW8to* converters, which use the same instructions;
then libkernl's iGetTimerSystemTime and GetTimerSystemTime, whose shared timer block leaves a `jr $ra` delay slot
empty, and InitTLB32MB, which keeps a counter in a caller-saved register across calls: the lead's ruling of 2026-12-23).
memmove uses only 128-bit loads and stores, which ee-gcc can write, so it stays a C target.
The all-nop entry the split makes at the start of each program (`func_xxxxx040` in the overlays, the first entry of
`main`) is not a function at all: `padding` in tools/functions.py gives it the kind `padding`, and the lists and counts
leave it out too (the owner's decision of 2026-12-22). An empty function (`jr $ra` and a nop) is still a function.
The ByteMatch report (tools/bytematch.py) gives such an entry the status `padding`: its bytes stay in the code total, in
a `padding` unit of their program, but it is no function, so it is neither finished nor unfinished there.
`python3 -I tests/test_bytematch.py` checks it.

Library code and drafts are left out. The progress pages and the map show the score beside the finished count, because
either number alone misleads.

What it cannot tell: whether a name or a comment is true, whether the code reads naturally, and whether a constant should
have a name. A function can pass every test and still be hard to follow, or fail one test for a single unknown field and
be clear. Read it as a trend, not a grade. It is also stricter than the first count we made by hand: a line that only
names where a function came from (`// src: ...`) does not count as a description.

## How sure is a name?

Every function name says how sure we are of it, in the symbol list (`config/<ELF>/*symbol_addrs.txt`):

```
// src: STRING its own driver message says "SDR: SdrInit: Error: ..."
SdrInit = 0x001A66A0; // type:func
// src: BEHAVIOUR script op 0x00 and the unused ops (table gScriptOpHandlers): only returns 0
Scr_Nop = 0x0065AE90; // type:func
Moth_GlideToSentPose = 0x005CA710; // type:func guess
```

`tools/names.py` sorts every named function into three levels:

- **proven**: the game itself, another Capcom game's symbol table, or a library's published source names it
- **good guess**: what the code and its callers do, or the same function in the other game
- **weak guess**: marked `guess` with no reason, a fan's label nobody has checked, or nothing recorded at all.

`python3 -I tools/names.py Moth_` shows the level and the reason for each name that matches. `--write` puts the whole list
in `build/name_evidence.tsv`. `--check`, which the hook runs, refuses a new name that says nothing: give it a `// src:`
line or the word `guess`. Older names that say nothing are listed in `config/names_without_evidence.txt`; that list can
only get shorter.

## One naming style

Functions are named `System_Verb` (docs/STYLE.md, "Names"). `tools/naming.py --check`, which checks.py runs, refuses a
new function name that breaks the style. These keep their own form: address names, code in libraries/, `static inline`
helpers, and names whose `// src:` line gives another project's name (a Capcom symbol table, the game's text, a library
or another decomp; our own readings are BEHAVIOUR, TWIN, PORT-DOCS, COMMUNITY and PAL-SERVER).

The older names that break the style are in `config/naming_allowed.txt`. Like the ratchet, it only shrinks: the check
refuses a line the list gained against `hab3x`'s copy, and a name that has since been renamed (run
`tools/naming.py --known` to take it off). `tools/naming.py --left FOLDER` lists a folder's older names, and
`--exceptions` the names kept in another form with their `// src:` lines.

## Labels over a function's comment

Two tools write one line into the comment above each function of the games' own C (library code is left as it was):

- `tools/game_lines.py` ends the comment with the releases that build the function, as a pair of lines:
  `Games: Both games.` (or `File 1 only.`, `File 2 only.`, or a finer one such as `File 1 JP/US + File 2 only.`;
  [VERSIONS.md](VERSIONS.md) says how they read) and `Versions: Japanese.`, where a person adds in words what differs
  between versions (the tool never changes those words). A comment that ends with the older single line
  (`Both games.`) passes while that line is right; `--mark` writes the pair where it has to write.
  It reads which games build the function from the games' function lists (`config/<ELF>/functions.tsv`), the
  preprocessor lines (`#ifdef VERSION_F2`, `#ifdef VERSION_F1_PAL`), the shared functions a game does not use
  ([below](#shared-functions-one-game-does-not-use)) and which programs each release's disc has. It never goes by the
  name or folder of the file. A function with no comment gets one. A data table gets the line too when an `#if` makes
  it for fewer releases than its file.
- `tools/name_lines.py` starts the comment with a line that spells the name out when it carries a short form, a tag or a
  Japanese word, using only the words in [GLOSSARY.md](GLOSSARY.md). A name with a part nobody explains gets no line:
  nothing is guessed. A name that already reads as plain words gets none either. Run it without options to list the
  parts nobody explains; add them to the glossary first, then to the tool.

Both take `--mark` to write the lines and `--check` to fail when one is missing or wrong, and both print counts. The
order does not matter. Only comments change. `tools/signs.py` and the readable score leave both lines out of a
description. After `--mark`, run `tools/bugs.py --write`, `tools/todo.py --write` (line numbers move) and `tools/signs.py`.
`tools/test_labels.py` tests them.

## Versions: which release each part is for

Every file of the games' own code starts with a sign that names the releases it is for (`/* BOTH GAMES | ... */`,
`/* FILE 1 JP/US + FILE 2 ONLY | ... */`), written by `tools/signs.py`; functions and some tables end their comment with
the same words (above). [VERSIONS.md](VERSIONS.md) explains the markers and, in its lower half, how the releases differ.
`python3 -I tools/versions.py --check` fails when a file's sign is missing or wrong, a file has a second sign, an `#if`
asks about a version name that no release in `config/versions.json` defines (a misspelt `VERSION_F1_PAl` would hide code
from every build), or VERSIONS.md is out of date. `python3 -I tools/versions.py` writes VERSIONS.md again.

## Named numbers: no new bare number where a name exists

The numbers the games' code compares and switches on (enemy types, item ids, scenarios, characters, actor types,
control bits, each enemy's actions ...) have names in `include/enums/`. `tools/enums.py --emit include/enums` writes
those headers from the family files in `config/enums/`, where every name carries its evidence: change a family file and
run the tool, never a header. `python3 -I tools/enums.py --check` fails when a family has more bare numbers that have a
name than `config/enums/allowed.tsv` allows; write the name (`--fix FILE.c` does it, a file at a time, then build all
19 programs). `allowed.tsv` only ever falls (`--write-allowed`). The 6 item ids it allows are zeros that only fill an
item slot before its real id is set: they are not the handgun. `--lint` lists every bare number by family, named or not.

## Duplicates: one type, one prototype

`python3 -I tools/duplicates.py` lists the types defined in more than one file and the functions declared in ways that
disagree with each other or with the function itself. `--types` and `--functions` show one list; give a name to see
every place that name is declared. A disagreeing declaration matters: the compiler builds each call from the declaration
it sees, so a wrong one changes what a call passes.

## Shared functions one game does not use

A function in a file without `_f1` or `_f2` is built for both games, except where a game's skip list
(`config/<ELF>/<program>.shared_skip.txt`) leaves it out because that game has its own version.
`python3 -I tools/skipped.py` lists those functions and where each game's own version is. `--mark` writes a line above
each one, such as `/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_3_f2.c. */`, so that nobody
changes the shared copy and wonders why the other game did not change. `--check` fails when a line is missing or out of
date, and the checks run it. Only comments change; rebuild all 19 programs after `--mark` all the same.

## Drafts

A draft is a function (or a few declarations) under `#ifdef NON_MATCHING`: the build leaves it out, so a rename or a
moved declaration can break it and nothing notices until someone runs `tools/try.py` on it. `python3 -I tools/drafts.py`
compiles each draft on its own, for each game its file is built for, with the file's compiler, and fails on one that does
not compile. Answers are kept in the object cache, so after the first run only changed files are compiled again. It
needs the compilers (`python3 configure.py --compilers`), not the disc; without them it says so and passes, as on GitHub.

When it refuses a draft, the message names the file, the function and the game, and the first lines the compiler said.
Usually a member or a function was renamed: use the name the tree uses now. `config/drafts_broken.txt` lists the drafts
that were already broken when the check came (2026-12-22); they pass until mended, and the list only shrinks: after
mending one, run `python3 -I tools/drafts.py --known`. `python3 -I tools/test_drafts.py` shows the check still refuses a
broken draft.

## Local hooks

`python3 -I tools/hooks.py --install`, once per clone, sets up what keeps `hab3x` checked on this machine. Git keeps
hooks and its settings in `.git/`, which is never pushed, and every worktree shares them; GitHub's checks are not
touched.

- **checks.py before `hab3x` moves.** In the main checkout (the only one that can have `hab3x` checked out), a merge
  into `hab3x` runs `tools/checks.py` first and stops if it fails. A merge commit is checked by the `pre-merge-commit`
  hook, on the merged tree. A fast-forward, which is how `tools/land.py` lands, makes no merge commit, so the
  `reference-transaction` hook checks it: at the merge's first step, before git touches the checkout, it checks the
  new commit out into a throwaway worktree (with `.venv`, `orig` and `tools/compilers` linked in), runs the checks
  there, and refuses the merge if they fail. The checkout is then left as it was. A landing takes about a minute
  longer. Other branches and worktrees are not checked. To get past the hooks once:
  `git -c core.hooksPath=/dev/null merge ...`.
- **Generated pages merge by keeping one side.** `.gitattributes` gives docs/UNFINISHED.md, docs/unfinished/,
  docs/ORIGINAL_BUGS.md and docs/VERSIONS.md the `generated` merge driver, which the install defines in `.git/config`.
  When both sides of a merge or rebase changed such a page, git keeps the current side's copy instead of stopping on a
  conflict (on a rebase that is `hab3x`'s). The page is then out of date until the tools write it again:
  `tools/land.py` does that on every landing; after a plain merge, run `tools/todo.py --write`, `tools/bugs.py --write`
  and `tools/versions.py`. Without the install, git merges these pages as text, and land.py takes `hab3x`'s side on a
  conflict as before.

The pre-commit hook (checks.py before every commit) is separate: `python3 -I tools/firewall.py --install`.
`python3 -I tools/test_hooks.py` checks both hooks and the merge rule in a throwaway repository.

## Tools that need no disc

Everything below works from a fresh copy, before `configure.py`. The function table each game has,
`config/<ELF>/functions.tsv`, holds every function's program, address, length, and which functions it calls; the
names come live from the symbol lists. `python3 -I tools/functions.py --from-disc` writes it again after `configure.py`
and a build (tools/land.py --build does it for you). It reads the build's link maps, so it refuses when `build/` was not
made from HEAD: tools/build.py writes the commit it built from, and whether the tree had uncommitted changes, into
`build/<ELF>/<program>/built-from.txt`, and `--from-disc` wants HEAD with no changes. Build again, then run it.
`python3 -I tools/test_functions.py` checks the refusal.

| Command | What it shows |
|---|---|
| `tools/where.py NAME_OR_ADDRESS` | where a function is, its neighbours, what calls it and what it calls |
| `tools/map.py` | `build/map.html`: every part of the game, how much is C and how much is readable |
| `tools/todo.py [WORDS] [--game f1]` | the unfinished functions, shortest first, with a hint of what each does; `--write` makes [UNFINISHED.md](UNFINISHED.md), the one list of what is left (by program and by folder), and the checks fail when it is out of date |
| `tools/part.py FOLDER_OR_FILE [-v]` | what a part still needs, by the lines of the list below, and which lines need a person |
| `tools/readable.py` | the readable score |
| `tools/names.py NAME` | how sure a name is, and why |
| `tools/game_lines.py`, `tools/name_lines.py` | the lines over each function's comment: which games build it, and what its name spells out (`--mark` writes, `--check` fails when one is missing) |
| `tools/versions.py` | the releases and how they differ: writes the lower half of [VERSIONS.md](VERSIONS.md); `--check` fails on a missing or wrong sign |
| `tools/enums.py` | the named numbers: `--lint` lists the bare ones by family, `--check` fails on a new one that has a name, `--fix FILE.c` writes the names |
| `tools/bugs.py` | the original games' bugs that the C marks with `@bug:`; `--write` makes [ORIGINAL_BUGS.md](ORIGINAL_BUGS.md), and the checks fail when that page is out of date |
| `tools/export_names.py` | our names for PCSX2's debugger (`build/names/<game>/<program>.sym`) and for Ghidra's ImportSymbolsScript.py (`.ghidra.txt`) |

These need the disassembly that `configure.py` makes from your disc: `tools/build.py`, `tools/try.py`, `tools/draft.py`,
`tools/xmatch.py`, and `functions.py --from-disc`.

netdnas links nethttp's crypto C at netdnas's own addresses (`config/<ELF>/netdnas.lib.txt`). A function newly finished
in nethttp breaks netdnas's link ("defined in discarded section") until that list has it. Build nethttp alone
(`tools/build.py f1.nethttp`), run `python -I tools/overlay_lib.py f1 netdnas nethttp` (and f2), then build netdnas:
the tool reads netdnas's own C from the source, so netdnas need not build first. `python3 -I tools/test_overlay_lib.py`
checks it.

## What finished means

A part of the game (an enemy, a screen, an engine system) is finished when nobody has to go over it again unless
something new turns up. That takes every line of this list. The numbers are the ones the tools print.

Every function:

1. The build gives the original bytes for all 19 programs, and no finished function is lost.
2. Its name says what it does in the game: a verb and a noun, 40 letters at most (Capcom's own names from a symbol
   table may be longer), no address, no `_candidate`. The code
   and its callers show it, not only its comment. The symbol list says how sure the name is.
3. One plain sentence above it says what it does and why. Every name, file and address in it still exists.
4. Data is reached through named members and named globals: no raw offsets.
5. What nobody can name yet stays an honest unknown (`unk54`), never a guess passed off as fact.
6. Plain C that a person would write: loops, early returns, locals with meaningful names, no needless casts or `goto`s.
7. Every compiler trick had an honest try without it. If it must stay, a `match:` note says what it forces.
8. Decimal for counts, sizes, times, distances and health; hex for addresses, offsets, masks, flags and angles. Named
   constants for states, flags, items, enemies and rooms.
9. Every call passes the right arguments and uses the right return type. One prototype, in a header.
10. Bugs of the original game are marked `@bug`, and a second person has checked them.

Every file:

11. Named for what is in it. No numbers and no files holding one tiny function, unless Capcom's own file was like that.
12. It opens with how it works: the steps or states, and where to start.
13. It follows [STYLE.md](STYLE.md); the same thing is done the same way as in other files.
14. No type or declaration that a header already has; no private copy of a shared struct; nothing borrowed that
    nobody uses.
15. It is in the right game's folder. A shared function that one game does not use says so where it is written.
16. An `#if` for File 1 or File 2 holds whole statements or whole functions.
17. File 1's and File 2's versions of a function carry the same names and comments, and are shared where the bytes
    allow.

Every part:

18. Every proposal from a review of it is taken, or refused with a reason.
19. It has a guide page: what it does, where it starts, its data on the disc, and what a modder can change.
20. Its unfinished functions are on the list in [UNFINISHED.md](UNFINISHED.md).
21. Every old name has its new name recorded, so that notes and other projects can follow.
22. Somebody who did not write it has read every function and could say what each does.
23. Its writer and its reader have signed it off.

The whole project:

24. These checks run on every change.
25. Progress shows two numbers side by side: finished and readable.
26. Library code stays in `libraries/` as it was, with its source and its licence named.
27. The setup steps work from a clean copy.
28. Few documents, short, written for people.
29. Each commit makes one kind of change and says what changed.
30. No game data, no leaked code, credits kept.
31. Other releases of the game (American, European) fit without restructuring.
32. New readers can do the tasks a newcomer would try.

The ratchet covers the parts of lines 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 13, 14, 16 and 26 that a script can judge. It
cannot tell whether a name or a sentence is true, whether code reads naturally, or whether a trick was really needed.
Those take a reader.
