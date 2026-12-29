# Checks

```sh
python3 -I tools/checks.py                 # every check; no disc needed
python3 -I tools/firewall.py --install     # run them before each commit
```

GitHub runs the same checks. `CHECKS_JOBS=N` sets how many run at once (default 4). `tools/build.py` is the other half:
all 19 programs must say `OK`.

| Check | Refuses | Fix |
|---|---|---|
| `firewall.py` | game data | remove it |
| `ratchet.py` | code that is harder to read than before | [below](#the-ratchet) |
| `names.py --check` | a new function name without evidence | [below](#how-sure-is-a-name) |
| `naming.py --check` | a new function name that isn't `System_Verb` | [below](#one-naming-style) |
| `bugs.py --check` | an old ORIGINAL_BUGS.md | `tools/bugs.py --write` |
| `versions.py --check` | a missing or wrong first comment, an unknown `VERSION_` name, an old VERSIONS.md | `tools/signs.py`, `tools/versions.py` |
| `skipped.py --check` | a shared function without its `NOT USED BY` line | `tools/skipped.py --mark` |
| `todo.py --check` | old UNFINISHED.md pages | `tools/todo.py --write` |
| `drafts.py` | a draft that doesn't compile | [below](#drafts) |
| `enums.py --check` | a bare number that has a name | [below](#named-numbers) |
| `game_lines.py --check`, `name_lines.py --check` | a missing or wrong label | [below](#labels-over-a-functions-comment) |

## The ratchet

`tools/ratchet.py` counts these problems per folder and refuses a higher count than `config/ratchet.tsv` allows.
Library code is left out, except that each library file must name its source. `ratchet.py --update` lowers the allowed
counts after a clean-up.

| Problem | Fix |
|---|---|
| Name over 40 letters or with `_candidate` (Capcom's own names may be longer) | a short name |
| Function with no description | one sentence above it on what it does in the game |
| Comment naming something that no longer exists | the current name |
| Raw offset: `*(s32 *)(p + 0x54)`, `FIELD(...)` | add the member to the shared struct |
| Unnamed field or address: `t->unk54`, `D_0071A030` | name it with evidence |
| Decompiler name: `temp_v0`, `var_s1`, `sp20` | name it for what it holds |
| `#pragma` or `asm` without a `match:` note | try without it, or say what it forces |
| Hex loop limit or array size | decimal |
| Declaration that disagrees with its function | `tools/duplicates.py NAME` shows every one |
| Numbered file: `crow_2.c` | name it for its contents |
| File with one tiny function | put the function in the file of its part |
| File without an opening comment | say what it holds |
| Tab, trailing space, line over 120 characters | [STYLE.md](STYLE.md) |
| `extern` or prototype in a .c file | put it in a header |
| Second definition of a type | use the shared one: `tools/duplicates.py TYPE` |
| Declaration that nothing uses | delete it |
| `#if` for one game that cuts a block in half | put whole statements or functions in it |
| Word that [GLOSSARY.md](GLOSSARY.md) replaces | the glossary's word |
| Library file without a source | name its source and licence at the top |

The ratchet compares with the commit that last changed `config/ratchet.tsv`, so it needs the history
(`git fetch --unshallow`). It follows moved code and renamed functions.

### New functions

A new function may use fields and data without names:

```sh
python3 -I tools/ratchet.py --add FUNCTION
```

This allows only that function's unnamed fields and addresses. A function is new for a game that did not build one of
that name before, so File 2's first use of a File 1 function counts as new. So does a first draft. If
`config/ratchet.tsv` conflicts in a rebase, take the other side's copy and run `--add` again.

## The readable score

`tools/readable.py` gives the share of the games' own finished functions that pass all of these:

- a real name of 40 letters or fewer (Capcom's own may be longer)
- a comment that says what the function does
- no raw offsets and no unnamed fields
- no data or calls known only by address
- no assembly, except instructions the compiler can't write, with a `match:` note

```sh
python3 -I tools/readable.py                    # the score, and what stops the rest
python3 -I tools/readable.py --games
python3 -I tools/readable.py --by-folder
python3 -I tools/readable.py --file moth_f1.c
```

It can't tell whether a name or comment is true. Drafts, library code and original assembly are left out.

Original assembly has the kind `assembly` in `config/<ELF>/functions.tsv`: kernel calls, the start code and the
functions in `HAND_WRITTEN` in `tools/functions.py`, each with its reason. The all-nop entry at the start of each
program has the kind `padding`.

## How sure is a name

Every function name has its evidence in the symbol list (`config/<ELF>/*symbol_addrs.txt`), or the word `guess`:

```
// src: STRING its own driver message says "SDR: SdrInit: Error: ..."
SdrInit = 0x001A66A0; // type:func
// src: BEHAVIOUR script op 0x00 and the unused ops (table gScriptOpHandlers): only returns 0
Scr_Nop = 0x0065AE90; // type:func
Moth_GlideToSentPose = 0x005CA710; // type:func guess
```

- proven: the game, a Capcom symbol table or a library's published source has the name
- good guess: from what the code and its callers do, or from the same function in the other game
- weak guess: `guess` without a reason, an unchecked label, or nothing

`python3 -I tools/names.py Moth_` shows the level and reason of matching names. `config/names_without_evidence.txt`
lists older names without either; don't add to it.

## One naming style

New functions are `System_Verb` ([STYLE.md](STYLE.md#names)). Older names that aren't are in
`config/naming_allowed.txt`, and the list can only shrink. After renaming one, run `tools/naming.py --known`. `--left
FOLDER` lists a folder's older names, `--exceptions` the names kept in another form.

## Labels over a function's comment

- `tools/game_lines.py` writes `Games:` (`Both games.`, `File 1 JP/US + File 2 only.` and so on) from the function
  lists, the `#if` lines and the skip lists, and starts a `Versions:` line. Add to `Versions:` what differs between
  releases. The older single line (`Both games.`) also passes.
- `tools/name_lines.py` spells out a name that has a short form, a tag or a Japanese word, using only
  [GLOSSARY.md](GLOSSARY.md).

`--mark` writes them, `--check` reports missing ones. After `--mark`, run `tools/bugs.py --write`, `tools/todo.py
--write` and `tools/signs.py`.

## Named numbers

`include/enums/` is generated from `config/enums/*.tsv`, where each name has its evidence. Change the `.tsv`, then run
`python3 -I tools/enums.py --emit include/enums`.

- `--lint` lists the bare numbers by family.
- `--fix FILE.c` writes the names into a file. Build afterwards.
- `config/enums/allowed.tsv` holds the bare numbers still allowed. `--write-allowed` lowers it.

## Duplicates

`python3 -I tools/duplicates.py` lists types defined twice and declarations that disagree. Give it a name to see every
place. A wrong declaration changes what a call passes.

## Shared functions one game does not use

`config/<ELF>/<program>.shared_skip.txt` lists shared functions that a game replaces with its own. `tools/skipped.py`
shows where each game's own version is, and `--mark` writes a line above the shared copy.

## Drafts

`tools/drafts.py` compiles the code under `#ifdef NON_MATCHING`, which the build leaves out. It needs the compilers
(`python3 configure.py --compilers`) and is skipped without them. A draft usually breaks because a member or function
was renamed. After mending one that `config/drafts_broken.txt` lists, run `tools/drafts.py --known`.

## Renaming

```sh
python3 -I tools/rename.py RENAMES.tsv     # old<TAB>new<TAB>game<TAB>src line<TAB>program
```

- It renames per game and program, because overlays share addresses. It leaves strings and file names alone.
- A File 2 address name in a shared file needs a File 2 row, a File 1 name in File 2's `*.shared` lists a File 1 row.
- It refuses a row when the name could be another overlay's function or when main reads the function by address. Then it
  writes nothing, unless you pass `--apply-rest`.
- Build afterwards.

## The object cache

`tools/build.py` caches each compiled object. The key covers the file, everything it includes, the command line, the
compiler and the build tools. `BUILD_CACHE=DIR` moves the cache, `BUILD_CACHE=0` turns it off, `BUILD_CACHE_AUDIT=1`
recompiles every hit and stops at a difference (`0.02` does a random 2%).

## Tools that need no disc

| Command | Output |
|---|---|
| `tools/where.py NAME_OR_ADDRESS` | file, neighbours, callers and calls of a function |
| `tools/map.py` | `build/map.html`, every part with its C and readable share |
| `tools/todo.py [WORDS] [--game f1]` | unfinished functions of the Japanese lists |
| `tools/part.py FOLDER_OR_FILE [-v]` | what a part still needs, by the numbers below |
| `tools/names.py NAME` | evidence for a name |
| `tools/export_names.py` | names for PCSX2's debugger and for Ghidra, in `build/names/` |

`tools/functions.py --from-disc` writes `config/<ELF>/functions.tsv` again after `configure.py` and a build of the
current commit.

`NETDNAS` links the crypto C of `NETHTTP` through `config/<ELF>/netdnas.lib.txt`. If its link fails with "defined in
discarded section", run `python -I tools/build.py f1.nethttp`, then
`python -I tools/overlay_lib.py f1 netdnas nethttp` (and the same for f2), and build again.

## What finished code looks like

`tools/part.py` and the ratchet use these numbers.

| No. | Rule |
|---:|---|
| 1 | All 19 programs build to the original bytes |
| 2 | The name says what the function does, and the code shows it |
| 3 | A true sentence above it says what it does; names, files and addresses in it exist |
| 4 | Data is reached through named members and globals |
| 5 | Unknowns stay unknown (`unk54`), not guessed |
| 6 | Plain C: loops, early returns, meaningful locals, no needless casts or `goto` |
| 7 | Compiler tricks have a `match:` note and were tried without |
| 8 | Decimal for counts, sizes, times, distances and health; hex for addresses, offsets, masks, flags and angles; named constants |
| 9 | Calls pass the right arguments; one prototype, in a header |
| 10 | Bugs of the original are marked `@bug` |
| 11 | Files are named for their contents |
| 12 | The opening comment says how the file works and where to start |
| 13 | [STYLE.md](STYLE.md) is followed |
| 14 | No second copy of a type or declaration |
| 15 | A shared function that one game does not use says so |
| 16 | An `#if` holds whole statements or functions |
| 17 | File 1's and File 2's versions have the same names and comments, and are shared where the bytes allow |
| 19 | The part is in [GUIDE.md](GUIDE.md) |
| 20 | Unfinished functions are in [UNFINISHED.md](UNFINISHED.md) |
| 26 | Library code names its source and licence |
