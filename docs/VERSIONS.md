# Versions: which release each part of the code is for

Biohazard Outbreak came out in Japan, the USA and Europe (PAL), and so did File 2. File 1 US came out on two disc
revisions, v1.01 and v2.00, whose programs differ in size, so one build cannot match both: each is a release of its own.
That is seven releases. This project has **one source tree and one build** for all of them: no copy of the code per
release. One switch names the release to build,
and every file, function and data table says which releases it is for. Where releases differ, an `#if` in the code says
how, next to the part it changes.

The lower half of this page is a table of how the releases differ, made from the repository's own data.

## The one switch

A release has one name, used everywhere: `f1`, `f1us101`, `f1us200`, `f1pal`, `f2`, `f2us`, `f2pal`. `f1` and `f2` are
the Japanese releases, the ones the project started with, so every existing command still means what it did.

`config/versions.json` lists each game's releases under `releases`, in the order they came out within each game: the
region, the disc revision where a region has more than one (`v1.01`), the disc measured for it (by its name in
`config/bytematch.json`) and the names its build defines. The build defines those names and nothing else, so the code
can ask about them:

| Ask about | True for |
|---|---|
| `VERSION_F1`, `VERSION_F2` | every release of that game |
| `VERSION_F1_US`, `VERSION_F1_PAL`, `VERSION_F2_US`, `VERSION_F2_PAL` | that region's releases (`VERSION_F1_US`: both File 1 US revisions) |
| `VERSION_F1_US_V1_01`, `VERSION_F1_US_V2_00` | that one File 1 US revision |
| `NETFRONT_REGIONAL` | File 2 US and File 2 PAL; an older name the regional link tools still pass. New code asks about `VERSION_F2_US` or `VERSION_F2_PAL` instead |

The Japanese releases have no name of their own: Japanese-only code is the `#else` of the regional names. A name in an
`#if` that no release defines fails the checks, so a misspelt version name cannot hide code from every build.

Where the switch stands today:

- `configure.py f1 f2` and `tools/build.py f1 f2` build the two Japanese releases, byte for byte.
- The US and PAL releases are not built by `configure.py` yet (`configure.py f1pal` says so): nobody has their
  splits. `tools/us_gameplay.py` and `tools/region_objects.py` compile the same C with each disc's release names, all
  of them, taken from `config/versions.json` through `tools/outbreak_regions.py` (`defines`), and link it against the
  retail discs (docs/BYTEMATCH.md). `tools/region_progress.py` takes its list of discs from the same place. File 1
  PAL's gameplay program mixes layouts, so `tools/us_gameplay.py` searches, file by file, from the Japanese layout
  through File 2's, File 1 PAL's own and File 1 PAL's with `PAL_ENEMY_VER`, a trial name no release defines.
- The stored results in `config/progress/` (us.json, pal.json and the per-disc files) were made before the tools read
  `config/versions.json`; they need making again with the discs (`tools/verify_retail.sh`) before anyone trusts them.
- File 1 US v1.01 and v2.00 have the same programs; their main programs differ in size. Whether any function's code
  differs between them is not known yet; until someone finds one, the code asks about `VERSION_F1_US` and both
  revisions build the same C.

## The markers

There is one marker system, the one the project already had, with finer values. The same words are used at three levels.

| Where | Example | Who writes it |
|---|---|---|
| First line of every C file and header of the games' own code (`src/`, the top of `include/`) and of `libraries/` | `/* FILE 1 JP/US + FILE 2 ONLY \| online > lobby > chat > chat_window.c */` | `tools/signs.py` |
| Last line of the comment above every function | `File 1 JP/US + File 2 only.` | `tools/game_lines.py` |
| Last line of the comment above a data table that is not for every release its file is for | `File 2 only.` | `tools/game_lines.py` |

How a marker reads:

- `BOTH GAMES` (`Both games.`): all seven releases.
- `FILE 1 ONLY` (`File 1 only.`): every File 1 release, Japanese, both US revisions and PAL. `FILE 2 ONLY` likewise.
- A game followed by regions names only those: `FILE 1 PAL ONLY`, `FILE 2 US/PAL ONLY`.
- Parts for releases of both games are joined with ` + `: `FILE 1 JP/US + FILE 2 ONLY` is every release but File 1 PAL.

The grammar, for tools: `BOTH GAMES`, or one or more parts joined by ` + ` and followed by ` ONLY`, where a part is
`FILE 1` or `FILE 2`, then optionally a space and regions from `JP`, `US`, `PAL` in that order joined by `/`. A region
that has revisions is written alone when all of them are meant, else each meant revision is written after it
(`FILE 1 US v2.00 ONLY`). A game is written without regions when all its releases are meant, and `BOTH GAMES` is used
when every release of both games is. So each set
of releases has exactly one spelling. The function and table line is the same words in sentence case ending in a full
stop. `tools/versions.py` holds the grammar; the other tools import it.

What decides the releases of a part (never its name or a guess):

1. **The game.** For a file: its name (`_f1`, `_f2`) and its program (`tools/folders.py`). For a function: the games'
   function lists and skip lists, as `tools/game_lines.py` always did.
2. **The disc.** A release has a part only if its disc has the part's program. File 1 PAL has no online programs (no
   NETWK, NETDNAS, NETHTTP or NETAQ), so the online code is `FILE 1 JP/US + FILE 2 ONLY`.
3. **The preprocessor.** A part under an `#if` is for the releases whose names make the `#if` true.

A data table with no line of its own is for every release its file's sign names. A table needs a line when an `#if`
makes it, or the tables under its comment together, for fewer releases than the file. Struct fields under an `#if` are
marked by the `#if` itself; the table below lists every such block.

A marker says what the one build compiles for each release. Whether the retail disc really has those bytes is a separate
question, answered by the byte-match reports (docs/BYTEMATCH.md).

## include/versions.h: releases as numbers, and what differs

`tools/versions.py` writes `include/versions.h` from `config/versions.json` and `config/bytematch.json` (never edit it by
hand). Code that includes it can ask about the release in two ways, both plain `#if`:

- **By what differs** (prefer this): `#if REGION_PAL`, `#if REGION_US`, `#if REGION_JP`, `#if HAS_ONLINE` (the disc has
  the online programs). Each is 1 or 0 for every build. For one number that differs by region,
  `REGION_CONST(jp, us, pal)` is this build's region's value.
- **By release order**: `RELEASE` is the release's number, `RELEASE_F1_JP` (1) to `RELEASE_F2_PAL` (7) in the order of
  the table below, so `#if RELEASE >= RELEASE_F1_US_V2_00` reads "from File 1 US v2.00 on". Compare releases of one
  game only.

A build that defines a mix of names no release has (say `VERSION_F1_US` without a revision) stops with an error in the
header. The checks refuse `#ifdef REGION_PAL` or `defined(REGION_PAL)` (always true: the names are 1 or 0, never
undefined) and an `#if` on these names in a file that does not `#include "versions.h"` itself; they work out which
releases such an `#if` keeps for the markers, as they do for the `VERSION_` names. The old `VERSION_` names stay right
too: `#ifdef VERSION_F1_PAL` and `#if REGION_PAL && defined(VERSION_F1)` say the same.

Facts the repository cannot prove yet have no name: which releases are in English, and whether a PAL release runs at
50 Hz in a way that changes numbers in the code. Add them to `tools/versions.py` (`facts`) once the discs show them.

## How to mark your work

- New or moved file: run `python3 -I tools/signs.py`. Never type a sign by hand, and give a file one sign only.
- New function, new table under an `#if`, or a changed `#if`: run `python3 -I tools/game_lines.py --mark`, then
  `python3 -I tools/bugs.py --write` and `python3 -I tools/signs.py`.
- Code that differs by release: put both forms in one file under `#if defined(VERSION_F1_PAL)` / `#else` (or the other
  names above), next to each other, never in a copy of the file. Then run the tools above and
  `python3 -I tools/versions.py` to refresh the table below.
- `python3 -I tools/checks.py` fails when a sign or line is missing or wrong, a file has two signs, an `#if` asks about
  a version name no release defines, or this page is out of date.

## What is not known yet

- How US and PAL differ inside most functions: the regional discs have no splits, so only the parts the byte-match tools
  compare are checked.
- Some programs on the regional discs have no C for that release: File 1 US has a disc check installer (insdnas) and
  only File 2's is in `src/`; File 2 PAL's five language programs have no C at all (the table below marks them "no C").
- The languages of the US and PAL releases other than File 2 PAL's language programs.

<!-- Everything below is written by tools/versions.py. Do not edit it by hand. -->

## The releases

| Switch | Release | Executable | Serial | Disc measured | The build defines | Number in include/versions.h | Main code ends at (file offset) |
|---|---|---|---|---|---|---|---|
| `f1` | File 1 JP | SLPM_654.28 | SLPM-65428 | SLPM_654.28 | `VERSION_F1` | `RELEASE_F1_JP` (1) | 0xd9d00 |
| `f1us101` | File 1 US v1.01 | SLUS_207.65 | SLUS-20765 | SLUS_207.65_v1.01 | `VERSION_F1`, `VERSION_F1_US`, `VERSION_F1_US_V1_01` | `RELEASE_F1_US_V1_01` (2) | 0xf6e80 |
| `f1us200` | File 1 US v2.00 | SLUS_207.65 | SLUS-20765 | SLUS_207.65_v2.00 | `VERSION_F1`, `VERSION_F1_US`, `VERSION_F1_US_V2_00` | `RELEASE_F1_US_V2_00` (3) | 0xf7780 |
| `f1pal` | File 1 PAL | SLES_515.89 | SLES-51589 | SLES_515.89 | `VERSION_F1`, `VERSION_F1_PAL` | `RELEASE_F1_PAL` (4) | 0xc4880 |
| `f2` | File 2 JP | SLPM_656.92 | SLPM-65692 | SLPM_656.92 | `VERSION_F2` | `RELEASE_F2_JP` (5) | 0xddd80 |
| `f2us` | File 2 US | SLUS_209.84 | SLUS-20984 | SLUS_209.84 | `VERSION_F2`, `VERSION_F2_US`, `NETFRONT_REGIONAL` | `RELEASE_F2_US` (6) | 0xff200 |
| `f2pal` | File 2 PAL | SLES_533.19 | SLES-53319 | SLES_533.19 | `VERSION_F2`, `VERSION_F2_PAL`, `NETFRONT_REGIONAL` | `RELEASE_F2_PAL` (7) | 0xf7380 |

The serial is the executable's name written the way the disc's label writes it. A game's disc revisions are separate releases, because one build cannot match two discs whose programs differ.

## What differs, as include/versions.h names it

| Name | Says | 1 for |
|---|---|---|
| `REGION_JP` | A Japanese release (every revision). | File 1 JP, File 2 JP |
| `REGION_US` | A US release (every revision). | File 1 US v1.01, File 1 US v2.00, File 2 US |
| `REGION_PAL` | A PAL release (every revision). | File 1 PAL, File 2 PAL |
| `HAS_ONLINE` | The disc has the online programs (NETWK and the rest). | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL |

`REGION_CONST(jp, us, pal)` is one of its three values: this build's region's.

## Programs on each disc

Code bytes + data bytes. `-`: the disc does not have the program. A program no folder of `src/` builds has no C yet, for any release.

| Program | File 1 JP | File 1 US v1.01 | File 1 US v2.00 | File 1 PAL | File 2 JP | File 2 US | File 2 PAL |
|---|---|---|---|---|---|---|---|
| demo | 97,216 + 50,048 | 99,136 + 48,896 | 99,392 + 48,896 | 88,896 + 87,040 | 136,256 + 34,304 | 140,608 + 34,688 | 138,816 + 34,304 |
| game | 1,658,048 + 234,880 | 1,671,872 + 240,384 | 1,672,512 + 240,512 | 1,653,312 + 233,344 | 1,911,616 + 261,504 | 1,927,104 + 268,160 | 1,928,128 + 268,672 |
| insdnas | - | 171,200 + 32,256 | 171,200 + 32,256 | - | 171,072 + 32,256 | 171,200 + 32,256 | 171,200 + 32,256 |
| main | on the disc, size not recorded | 1,010,816 + 403,328 | 1,013,120 + 403,456 | 804,608 + 455,936 | on the disc, size not recorded | 1,044,480 + 436,608 | 1,011,968 + 411,392 |
| netaq | 17,728 + 3,712 | 18,240 + 3,200 | 18,240 + 3,200 | - | 20,160 + 1,920 | 20,800 + 1,664 | 16,576 + 1,280 |
| netdnas | 540,864 + 221,568 | 462,656 + 196,736 | 462,656 + 196,736 | - | 462,528 + 196,736 | 462,912 + 196,736 | 462,912 + 196,736 |
| nethttp | 347,328 + 44,928 | 346,816 + 44,928 | 346,816 + 44,928 | - | 347,328 + 44,928 | 346,688 + 44,928 | 346,688 + 44,928 |
| netwk | 614,464 + 166,784 | 631,104 + 163,968 | 631,104 + 163,968 | - | 593,984 + 168,704 | 615,488 + 159,488 | 574,528 + 376,704 |
| single | 100,288 + 12,160 | 100,672 + 12,288 | 100,800 + 12,288 | 100,928 + 12,288 | 115,136 + 18,944 | 115,392 + 18,944 | 115,264 + 19,072 |
| submain | 62,400 + 51,456 | 64,704 + 53,248 | 64,832 + 53,248 | 62,528 + 53,120 | 65,984 + 51,328 | 68,160 + 51,584 | 68,032 + 51,584 |
| english (no C) | - | - | - | - | - | - | 192 + 25,984 |
| france (no C) | - | - | - | - | - | - | 192 + 28,416 |
| german (no C) | - | - | - | - | - | - | 192 + 27,648 |
| italia (no C) | - | - | - | - | - | - | 192 + 25,856 |
| spain (no C) | - | - | - | - | - | - | 192 + 28,416 |

Where the gameplay program's code starts in memory: File 1 JP 0x540040, File 1 US v1.01 0x570040, File 1 US v2.00 0x570040, File 1 PAL 0x52c040, File 2 JP 0x543040, File 2 US 0x58d040, File 2 PAL 0x5ac340.

Languages the repository records: the Japanese releases are in Japanese (config/versions.json names a fan English patch for each). File 2 PAL has one program per language: english, france, german, italia, spain. Any other release's languages are not recorded here: unknown.

## Files by marker

| First line says | Files |
|---|---|
| `BOTH GAMES` | 2,863 |
| `FILE 1 JP/US + FILE 2 ONLY` | 1,605 |
| `FILE 1 JP/US ONLY` | 79 |
| `FILE 1 ONLY` | 896 |
| `FILE 2 ONLY` | 1,767 |

## Code that differs by region

Each `#if` in the games' own code that asks about one release (not only about File 1 or File 2), the releases it holds for, and the names it declares (struct fields, data, prototypes) or else its first line. For an `#elif`, the releases its own test holds for. A release with `?` depends on a name no release defines, such as `PAL_ENEMY_VER`.

| Where | Asks | Holds for | Inside |
|---|---|---|---|
| include/alpha_hunter_actions.h:54 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad550` |
| include/aq_leaf_decls.h:17 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `unk0`, `used`, `pad`, `AQSLOT` |
| include/aq_shop.h:6 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define MATCH_NAME_LEN 16` |
| include/character.h:33 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define PAL_CHARACTER` |
| include/character.h:241 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Character, 0x10F0);` |
| include/drawlist.h:26 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `start` |
| include/enemy.h:227 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `unk_B1C` |
| include/enemy.h:581 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkD7E` |
| include/enemy.h:600 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Enemy, 0xDB0);` |
| include/engine_files_and_disc_decls.h:39 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void load_online_overlay(s32 second);` |
| include/engine_movies_decls.h:44 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `void set_movie_speed_up(s32 on);` |
| include/engine_starting_up_decls.h:516 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `void add_language_to_file_name(char *name);` |
| include/engine_starting_up_decls.h:519 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gSpeechLanguageSuffixes` |
| include/font_decls.h:9 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `D_0029CE40` |
| include/game_enemies_leechman_types.h:12 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/game_phase_run_ending_f1.h:42 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `s32 count_pending_send_bytes(void);` |
| include/game_phase_run_ending_f1.h:46 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `void prepare_captions(void);` |
| include/game_phase_show_results_decls.h:51 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `void ErrorPicture_Draw(void);` |
| include/game_setup_from_select_decls.h:10 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define PROMPT_SIZE 64` |
| include/giant_spider.h:15 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/loading_text_show_f1.h:15 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gLoadTextMemory` |
| include/lobby_client_cnet_small_decls.h:8 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `a`, `NetBlock84` |
| include/localized_name.h:6 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `char *localize_file_name(char *name);` |
| include/map_floor_draw.h:15 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `gMapFile` |
| include/map_floor_draw.h:26 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define MAP_FILE_AT(at) ((at) + gMapFile[0])` |
| include/menu_open_f1.h:48 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 Scenario_HasNoMap(void);` |
| include/menu_ver.h:9 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `#define INVCELL_EXTRA 0x20` |
| include/menu_ver.h:20 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `#define MSGBLOCK_SIZE 0x1484` |
| include/menu_ver.h:28 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US)` | File 1 US v1.01, File 1 US v2.00, File 2 US | `#define JP_US(jp, us) (us)` |
| include/menu_ver.h:35 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define JP_WEST(jp, west) (west)` |
| include/menu_ver.h:42 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define JP_PAL_F1(jp, pal) (pal)` |
| include/menu_ver.h:49 | `#if defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define JP_US_PAL_F1(jp, us, pal) (us)` |
| include/menu_ver.h:51 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `#define JP_US_PAL_F1(jp, us, pal) (pal)` |
| include/menu_ver.h:58 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define JP_WEST_F2(jp, west) (west)` |
| include/menu_ver.h:65 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define JP_PAL_F2(jp, pal) (pal)` |
| include/menu_ver.h:72 | `#if defined(VERSION_F2_US)` | File 2 US | `#define JP_US_PAL_F2(jp, us, pal) (us)` |
| include/menu_ver.h:74 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `#define JP_US_PAL_F2(jp, us, pal) (pal)` |
| include/menu_ver.h:83 | `#if defined(VERSION_F1_PAL) \|\| defined(NETFRONT_REGIONAL)` | File 1 PAL, File 2 US, File 2 PAL | `#define PAD_OK 0x10` |
| include/menu_ver.h:86 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define PAD_OK 0x10` |
| include/menu_ver.h:96 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `#define PAD_THIRD 0x20` |
| include/menu_ver.h:104 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define SCREEN_MORE 8` |
| include/menus_collection_f2_decls.h:161 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gShopTextByLanguage`, `gPictureGroupNamesByLanguage` |
| include/menus_inventory_map_and_files_decls.h:287 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gMapFile` |
| include/menus_title_screen_types.h:202 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pal_unk8570` |
| include/menus_title_screen_types.h:227 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `language`, `unk15` |
| include/message_cue.h:136 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `palB38` |
| include/message_cue.h:168 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `padBB6` |
| include/netwk_f2.h:26 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `#define NETF2_TARGET_KEY(t) ((t).name)` |
| include/netwk_f2.h:146 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `unk13F4w` |
| include/netwk_f2.h:152 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `unk146C`, `mini`, `unk1F24` |
| include/netwk_front.h:241 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `unkD0`, `unkD2` |
| include/netwk_front.h:323 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `us8` |
| include/netwk_front.h:327 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define NET_RES_T NetResult *` |
| include/netwk_front.h:336 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void func_us_00580420(NetFrontWork *w);` |
| include/netwk_front.h:357 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `void ListRefresh_Tick(void *w);` |
| include/netwk_lobby_screens.h:48 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `unk0`, `used`, `pad`, `ObSlot30` |
| include/netwk_ver.h:16 | `#if defined(VERSION_F2) && !defined(NETFRONT_REGIONAL)` | File 2 JP | `#define LBS_CMD(file1, file2) (file2)` |
| include/netwk_ver.h:24 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `int measure_text_width();` |
| include/netwk_ver.h:33 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define NETFRONT_US(n) (n)` |
| include/netwk_ver.h:42 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define NFU(o) ((o) > 0x45C && (o) <= 0x982 ? (o) + 8 : (o) ` |
| include/netwk_ver.h:55 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `#define NF2_ROW(o, base, len) (((o) - (base)) / (len) * 8 + ` |
| include/netwk_ver.h:67 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `#define CNET_RES_IN(res) CNET_RES *res` |
| include/netwk_ver.h:74 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `#define F2_WEST(jp, west) (west)` |
| include/netwk_ver.h:81 | `#if defined(VERSION_F2_US)` | File 2 US | `#define F2_REG(jp, us, pal) (us)` |
| include/netwk_ver.h:83 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `#define F2_REG(jp, us, pal) (pal)` |
| include/netwk_ver.h:93 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define US_F1(us, other) (us)` |
| include/netwk_ver.h:101 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define F1_US(jp, us) (us)` |
| include/npc.h:17 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define PAL_CHARACTER` |
| include/npc.h:135 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Npc, 0x1180);` |
| include/online_connection_decls.h:89 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `DnsTicketResult` |
| include/online_lobby_menus_decls.h:27 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `void Lobby_RunFrontEnd(void);` |
| include/online_lobby_menus_decls.h:171 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `gOwnMatchIdentity` |
| include/options.h:108 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `unkB8`, `unkC9`, `unkCA`, `unkCE`, `unkCF`, `unkD0`, `setupState`, `setupStep` and 5 more |
| include/options.h:122 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fontBlock`, `unkF4` |
| include/options.h:126 | `#elif defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `unkB8`, `unkCE`, `unkCF` |
| include/options.h:130 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkD0`, `setupState`, `setupStep`, `setupPage`, `setupLine`, `setupTimer` |
| include/paired_grab_f1.h:66 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `padToPartner` |
| include/person_fields.h:3 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `unk_B1C_2`, `unkB1D`, `pad_grab_pal`, `unkB24`, `holder`, `unk_B40` |
| include/person_fields.h:137 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkBE4` |
| include/results_f1_decls.h:15 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `void register_unique_render_callback_up(void (*fn)(void));` |
| include/rusted_rods.h:20 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad44` |
| include/savedtarget.h:15 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad94`, `unkBA3`, `unkBBC` |
| include/script_args.h:9 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SCR_NEXT(p, n) (*(p)++)` |
| include/severed_arms.h:10 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/text_length.h:8 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 measure_text_width(const u8 *s);` |
| include/ver.h:9 | `#elif defined(VERSION_F1_PAL) && defined(PAL_ENEMY_VER)` | File 1 PAL? | `#define VER(f1, f2) ((f1) > 0xB1C && (f1) < 0xD90 ? (f1) + 0` |
| include/ver.h:19 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ENM(o) ((o) > 0xB1C && (o) < 0xD90 ? (o) + 0x18 : (o` |
| include/ver.h:32 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define ENEMY_SIZE 0xDB0` |
| include/ver.h:39 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ERROR_PICTURE 0x2600` |
| include/ver.h:55 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define CHR(o) ((o) <= 0xB1C ? (o) : (o) < 0xBE8 ? (o) + 0x1` |
| include/ver.h:63 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define WORK(o) ((o) + 0x100000)` |
| include/ver.h:70 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define NPC_SIZE 0x1180` |
| include/ver.h:79 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `#define CHARACTER_SIZE 0x10F0` |
| src/engine/controllers_and_keyboard/ctrl.c:160 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `right` |
| src/engine/controllers_and_keyboard/ctrl.c:174 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `apply_stick_dead_zone(i, 1, &sticks[1]);` |
| src/engine/controllers_and_keyboard/ctrl.c:210 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `act100`, `act200`, `act10`, `act20`, `ButtonType`, `gButtonTypes` |
| src/engine/controllers_and_keyboard/ctrl.c:237 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `act200` |
| src/engine/controllers_and_keyboard/ctrl.c:268 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `act100`, `act200`, `act10`, `act20` |
| src/engine/controllers_and_keyboard/ctrl.c:281 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `act200` |
| src/engine/controllers_and_keyboard/ctrl.c:313 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `v`, `t0`, `t3`, `t1`, `t2`, `pressed` |
| src/engine/controllers_and_keyboard/ctrl.c:348 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `t0`, `t3`, `t1`, `t2` |
| src/engine/controllers_and_keyboard/ctrl.c:363 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `t3` |
| src/engine/controllers_and_keyboard/padread.c:105 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `rad`, `rad`, `rad`, `kGpTwoPi`, `rad`, `angle`, `mag`, `mag` and 5 more |
| src/engine/controllers_and_keyboard/padread.c:419 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `b`, `map` |
| src/engine/controllers_and_keyboard/padread.c:426 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `btn` |
| src/engine/controllers_and_keyboard/padread.c:430 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (gPadRawData[port].buttons & map[i].mask) {` |
| src/engine/controllers_and_keyboard/padread.c:497 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `2`, `2` |
| src/engine/controllers_and_keyboard/usbkb.c:230 | `#if defined(VERSION_F2) && !defined(VERSION_F2_PAL)` | File 2 JP, File 2 US | `memset(gUsbKbLastRead, 0, sizeof(UsbKbData));` |
| src/engine/controllers_and_keyboard/usbkb.c:247 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `memcpy(gUsbKbLastRead, gUsbKbLastRead, sizeof(UsbKbData));` |
| src/engine/controllers_and_keyboard/usbkb.c:259 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `6` |
| src/engine/drawing/display.c:87 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (flPs2State.videoMode != 1)` |
| src/engine/drawing/display.c:93 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (D_0027E578 == 0)` |
| src/engine/drawing/dmaq.c:369 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `b` |
| src/engine/drawing/dmaq.c:384 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | - |
| src/engine/drawing/dmaq.c:406 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `D_0024AC1C` |
| src/engine/drawing/drawlist.c:63 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0xF0000000`, `0`, `0`, `0` |
| src/engine/drawing/drawlist.c:83 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `void DrawList_BuildSecond(void) {` |
| src/engine/drawing/drawlist.c:104 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `p`, `p`, `p`, `p`, `p` |
| src/engine/drawing/drawlist.c:129 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `l`, `p`, `return`, `bytesLeft`, `flip`, `return`, `return`, `p` and 16 more |
| src/engine/drawing/drawlist.c:234 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `l`, `TTE`, `TIE`, `1`, `ptr`, `lastCount`, `count`, `return` and 8 more |
| src/engine/drawing/gfxstate.c:557 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ud`, `uw`, `uw`, `ud`, `ud` |
| src/engine/drawing/gfxstate.c:1139 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `keep`, `p`, `keep`, `ud`, `uw`, `uw`, `ud`, `ud` and 2 more |
| src/engine/drawing/gs_setup.c:33 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define DRAW_ENV_WORDS 44` |
| src/engine/drawing/gs_setup.c:58 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `size` |
| src/engine/drawing/gs_setup.c:63 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `fbw` |
| src/engine/drawing/gs_setup.c:122 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `frameHeight`, `lines`, `dispX`, `dispY` |
| src/engine/drawing/gs_setup.c:143 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `flWidth`, `flHeight`, `fbWidth`, `fbLines` |
| src/engine/drawing/gs_setup.c:173 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0xFFFF`, `0xFFFF` |
| src/engine/drawing/gs_setup.c:255 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `firstEnv`, `firstEnv`, `secondEnv`, `secondEnv`, `clip`, `firstEnv`, `secondEnv`, `firstEnv` and 72 more |
| src/engine/drawing/gs_setup.c:509 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `} else if (flPs2State.oneCircuit == 0 && flPs2State.tvMode !` |
| src/engine/drawing/gsstate.c:10 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ud`, `uw`, `PktQw` |
| src/engine/drawing/gsstate.c:32 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `start`, `ud`, `uw`, `uw`, `ud`, `ud`, `ud` and 4 more |
| src/engine/drawing/gsstate.c:213 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `6` |
| src/engine/drawing/ingame.c:255 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define PLAYER_SIZE 0x10F0` |
| src/engine/drawing/ingame.c:274 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SKIN_WORK_AREA 0x3BF000` |
| src/engine/drawing/ingame.c:710 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define COLOR(o) ((o)->color + 8)` |
| src/engine/drawing/ingame.c:873 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `j`, `groupCount`, `part` |
| src/engine/drawing/ingame.c:1689 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0034363E` |
| src/engine/drawing/ingame.c:1749 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fbp`, `fbp`, `fbp` |
| src/engine/drawing/ingame.c:1835 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `points`, `part` |
| src/engine/drawing/ingame.c:1854 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `part`, `base`, `j`, `nstrips` |
| src/engine/drawing/ingame.c:1930 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `part` |
| src/engine/drawing/ingame.c:1964 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `part`, `k`, `j`, `nstrips` |
| src/engine/drawing/sprite2d.c:136 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define PACKET_POINTER u64 *word;` |
| src/engine/drawing/sprite2d.c:714 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define DRAWN_WIDTH flWidth` |
| src/engine/files_and_disc/archive_files.c:20 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void update_loading_screen(void);` |
| src/engine/files_and_disc/archive_files.c:27 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define ONLINE_CHECK 8` |
| src/engine/files_and_disc/archive_files.c:54 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `e` |
| src/engine/files_and_disc/archive_files.c:99 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `e` |
| src/engine/files_and_disc/archive_files.c:104 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `tmp` |
| src/engine/files_and_disc/archive_files.c:124 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `update_loading_screen();` |
| src/engine/files_and_disc/archive_files.c:134 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_822180();` |
| src/engine/files_and_disc/archive_files.c:292 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `return read_default_archive_member_by_number(name, buf);` |
| src/engine/files_and_disc/archives.c:5384 | `#if defined(VERSION_F2_US)` | File 2 US | `count` |
| src/engine/files_and_disc/archives.c:5386 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `count` |
| src/engine/files_and_disc/archives.c:5388 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `count` |
| src/engine/files_and_disc/archives.c:5390 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `count` |
| src/engine/files_and_disc/hdd_install.c:113 | `#ifdef VERSION_F2_US` | File 2 US | `dir`, `total`, `r`, `ent`, `limit`, `used`, `entSize`, `count` and 9 more |
| src/engine/files_and_disc/hdd_install.c:152 | `#ifdef VERSION_F2_US` | File 2 US | `r`, `max` |
| src/engine/files_and_disc/hdd_install.c:195 | `#ifdef VERSION_F2_US` | File 2 US | `count`, `last` |
| src/engine/files_and_disc/hdd_install.c:213 | `#ifdef VERSION_F2_US` | File 2 US | `last`, `k`, `count`, `q`, `sectors`, `limit`, `total` |
| src/engine/files_and_disc/hdd_install.c:346 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `play_bank_sound_default(0, 0);` |
| src/engine/files_and_disc/hdd_install.c:361 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `play_bank_sound_default(0, 0);` |
| src/engine/files_and_disc/hdd_install.c:444 | `#ifndef VERSION_F2_US` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 PAL | `gHddLargestPartition` |
| src/engine/files_and_disc/hdd_install.c:498 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `counts`, `i` |
| src/engine/files_and_disc/hdd_install.c:501 | `#elif defined(VERSION_F2_US)` | File 2 US | `counts`, `i` |
| src/engine/files_and_disc/hdd_install.c:513 | `#ifdef VERSION_F2_US` | File 2 US | `while (counts[i + 1] >= 0) {` |
| src/engine/files_and_disc/hdd_install.c:519 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `counts` |
| src/engine/files_and_disc/hdd_install.c:602 | `#ifdef VERSION_F2_US` | File 2 US | `2`, `1` |
| src/engine/files_and_disc/hdd_install.c:702 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US)` | File 1 US v1.01, File 1 US v2.00, File 2 US | `job`, `gHddPartitionState` |
| src/engine/files_and_disc/iop_modules.c:79 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ps2HddPowerOffSet();` |
| src/engine/files_and_disc/log_file.c:35 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `13`, `10`, `p` |
| src/engine/files_and_disc/overlay_patch.c:75 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ovl`, `dst`, `size` |
| src/engine/files_and_disc/overlays.c:36 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define OVL_NETWK 5` |
| src/engine/files_and_disc/overlays.c:44 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define OVL_NETWK 3` |
| src/engine/files_and_disc/overlays.c:52 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `#define OVL_NETWK 3` |
| src/engine/files_and_disc/overlays.c:80 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gOverlayLanguage` |
| src/engine/files_and_disc/overlays.c:151 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ovl82`, `gOverlayHigh` |
| src/engine/files_and_disc/overlays.c:170 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `return` |
| src/engine/files_and_disc/overlays.c:182 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `return` |
| src/engine/files_and_disc/overlays.c:195 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `slot`, `return`, `break` |
| src/engine/files_and_disc/power_off.c:31 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `#define SET_POWER_OFF_HANDLER scePowerOffHandler` |
| src/engine/files_and_disc/power_off.c:63 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `D_0023DFB8`, `D_0024ADD4`, `D_0024ADD4`, `break`, `break` |
| src/engine/files_and_disc/power_off.c:66 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gPowerOffRequested` |
| src/engine/files_and_disc/power_off.c:78 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gPowerOffRequested` |
| src/engine/maths/geom.c:793 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pz`, `az`, `dx`, `dz` |
| src/engine/maths/geom.c:806 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pz`, `pz` |
| src/engine/maths/geom.c:814 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `az`, `a`, `az` |
| src/engine/maths/geom.c:825 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dz`, `dx` |
| src/engine/maths/geom.c:839 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dz`, `dx` |
| src/engine/maths/geom.c:849 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dz`, `dx` |
| src/engine/memory/system_heap.c:96 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0024AC1C` |
| src/engine/memory/system_heap.c:110 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0024AC1C` |
| src/engine/memory_cards/card_jobs.c:511 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ADXM_Lock();` |
| src/engine/memory_cards/card_jobs.c:517 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ADXM_Unlock();` |
| src/engine/memory_cards/save_data.c:17 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define GAME_RECORDS_SIZE 0x241C` |
| src/engine/memory_cards/save_data.c:22 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SAVE_HALFWORDS 0x123D` |
| src/engine/memory_cards/save_data.c:39 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedGameUnk1B`, `gVersionStamp` |
| src/engine/memory_cards/save_data.c:47 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US)` | File 1 US v1.01, File 1 US v2.00, File 2 US | `#define SAVE_MAGIC 0x5963` |
| src/engine/memory_cards/save_data.c:49 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `#define SAVE_MAGIC 0x2164` |
| src/engine/memory_cards/save_data.c:94 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `p` |
| src/engine/memory_cards/save_data.c:103 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `memset(b, 0, sizeof(b));` |
| src/engine/memory_cards/save_data.c:116 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `head` |
| src/engine/memory_cards/save_data.c:121 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `memcpy(b + 0x17000, &gBootInfo, 0x30);` |
| src/engine/memory_cards/save_data.c:159 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedGameUnk1B` |
| src/engine/memory_cards/save_data.c:175 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `gLoadedSuspendedGame` |
| src/engine/memory_cards/save_data.c:184 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `info` |
| src/engine/memory_cards/save_data.c:191 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `8`, `break` |
| src/engine/memory_cards/save_data.c:230 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `memset(&gBootInfo, 0, 0x30);` |
| src/engine/memory_cards/save_data.c:249 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sum` |
| src/engine/memory_cards/save_data.c:255 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `SAVE_MAGIC`, `key`, `sum`, `0`, `0` |
| src/engine/memory_cards/save_data.c:296 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `key` |
| src/engine/memory_cards/save_data.c:303 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sum` |
| src/engine/memory_cards/save_screens.c:34 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `#define LOAD_LOST_SAVE_MSG CARD_MSG_LOAD_FAILED` |
| src/engine/memory_cards/save_screens.c:42 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedGameUnk1B` |
| src/engine/memory_cards/save_screens.c:47 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define SAVE_NAME 0xAF0` |
| src/engine/memory_cards/save_screens.c:51 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define CARD_TEXT_NO_SHADOW 0` |
| src/engine/memory_cards/save_screens.c:60 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define PATCH_TEXT_X 0x3A` |
| src/engine/memory_cards/save_screens.c:95 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `break`, `break`, `break` |
| src/engine/memory_cards/save_screens.c:217 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `writeBack`, `x`, `y`, `break` |
| src/engine/memory_cards/save_screens.c:227 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define SAVE_TEXT_X 0x50` |
| src/engine/memory_cards/save_screens.c:311 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `x`, `y`, `break` |
| src/engine/memory_cards/save_screens.c:866 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `state`, `break` |
| src/engine/memory_cards/save_screens.c:876 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `name`, `break`, `name`, `break`, `name`, `break` |
| src/engine/memory_cards/save_screens.c:993 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `end`, `break` |
| src/engine/memory_cards/save_screens.c:1339 | `#ifndef VERSION_F1_US_V2_00` | File 1 JP, File 1 US v1.01, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `case CARD_ERR_NO_SAVE:` |
| src/engine/memory_cards/save_screens.c:1346 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `msg`, `wait`, `yesNo`, `cursor`, `break` |
| src/engine/memory_cards/save_screens.c:1695 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `gLoadedSuspendedGame` |
| src/engine/memory_cards/save_screens.c:1748 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (gHasSuspendedGame[0] == 0) {` |
| src/engine/memory_cards/save_screens.c:1756 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedGameUnk1B` |
| src/engine/memory_cards/save_screens.c:1846 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `scenario` |
| src/engine/memory_cards/save_screens.c:1855 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `gLoadedSuspendedGame` |
| src/engine/memory_cards/save_screens.c:1903 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `scenario`, `scenario`, `scenario` |
| src/engine/memory_cards/save_screens.c:2283 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `if (SaveData_VerifyScenarioPart(w) < 0) {` |
| src/engine/memory_cards/save_screens.c:2344 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `restore_flag_sets_from_save(w);` |
| src/engine/memory_cards/save_screens.c:2548 | `#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `glyphEnd` |
| src/engine/memory_cards/save_screens.c:2554 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `end` |
| src/engine/memory_cards/save_screens.c:2561 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `name` |
| src/engine/memory_cards/save_screens.c:2573 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(CARD_TEXT_NO_SHADOW);` |
| src/engine/memory_cards/save_screens.c:2578 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `y`, `x`, `more` |
| src/engine/memory_cards/save_screens.c:2602 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `num` |
| src/engine/memory_cards/save_screens.c:2609 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `num` |
| src/engine/memory_cards/save_screens.c:2626 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `num` |
| src/engine/memory_cards/save_screens.c:2645 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `name`, `break`, `q`, `p` |
| src/engine/memory_cards/save_screens.c:2692 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/engine/memory_cards/save_screens.c:2872 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define CARD_TEXT_JAPANESE language` |
| src/engine/memory_cards/save_screens.c:2983 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `if (((u8 *)&gOptions)[3] == 2) {` |
| src/engine/models_and_animation/charload.c:20 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MODEL_WORK 0x3FF000` |
| src/engine/models_and_animation/chunk.c:1227 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `q` |
| src/engine/models_and_animation/chunk.c:1247 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `q` |
| src/engine/models_and_animation/chunk.c:1253 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/engine/models_and_animation/motionload.c:25 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MODEL_WORK 0x3FF000` |
| src/engine/models_and_animation/motionload.c:626 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define BONE_COUNT bp->count[r]` |
| src/engine/models_and_animation/motionload.c:673 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `boneCount`, `rootStart`, `rootId` |
| src/engine/models_and_animation/motionload.c:696 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define NEXT_BONE b` |
| src/engine/models_and_animation/motionload.c:723 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `c` |
| src/engine/models_and_animation/motionload.c:733 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `nroots`, `first`, `firstBone`, `first` |
| src/engine/models_and_animation/motionload.c:766 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `count` |
| src/engine/models_and_animation/motionload.c:774 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `pos` |
| src/engine/models_and_animation/motionload.c:779 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `flmatGetTrans((f32 *)D_00470090.pos[r], b);` |
| src/engine/models_and_animation/motionload.c:789 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_00470090.count[r]++;` |
| src/engine/models_and_animation/motionload.c:996 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `col1`, `col1`, `col1`, `col1`, `col2`, `col2`, `col2`, `col2` |
| src/engine/movies/movie.c:93 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `#define MOVIE_SPEED_UP(on) set_movie_speed_up(on);` |
| src/engine/movies/movie.c:98 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `gOptionsPictureRate` |
| src/engine/movies/movie.c:102 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `void func_00197A90(void);` |
| src/engine/movies/movie.c:105 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gOptionsLanguage`, `D_00206A50` |
| src/engine/movies/movie.c:153 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pal_movie_D_00281DBC` |
| src/engine/movies/movie.c:186 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#undef D_00281DBC` |
| src/engine/movies/movie.c:194 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `flPS2DmaWait();` |
| src/engine/movies/movie.c:212 | `#if !defined(VERSION_F1_PAL) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US | `Frame_RunSystemFrames(3);` |
| src/engine/movies/movie.c:215 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `flPS2DmaWait();` |
| src/engine/movies/movie.c:260 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `x`, `bh`, `bw`, `y`, `fbw`, `0x10000004`, `0`, `0` and 31 more |
| src/engine/movies/movie.c:404 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `0x400`, `p` |
| src/engine/movies/movie.c:424 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SPRITE_Y(y) (oy + (y))` |
| src/engine/movies/movie.c:448 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `oy`, `th2` |
| src/engine/movies/movie.c:475 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0xF000000A`, `0`, `0`, `0x5100000A`, `0xE`, `0x44`, `0x42`, `5` and 7 more |
| src/engine/movies/movie.c:526 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `oy`, `u`, `th2`, `th2`, `u` |
| src/engine/movies/movie.c:546 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0x116`, `16`, `p` |
| src/engine/movies/movie.c:578 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `h` |
| src/engine/movies/movie.c:587 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `h` |
| src/engine/movies/movie.c:615 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `flPS2DmaWait();` |
| src/engine/movies/movie.c:680 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `size` |
| src/engine/movies/movie.c:689 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `size` |
| src/engine/movies/movie.c:742 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `maxBps`, `nfrmPool` |
| src/engine/movies/movie.c:745 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `maxBps`, `nfrmPool`, `maxBps`, `nfrmPool` |
| src/engine/movies/movie.c:777 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `func_00197A90();` |
| src/engine/movies/movie.c:800 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `if (gOptionsPictureRate[0] == 1) {` |
| src/engine/movies/movie.c:916 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf((char *)gMovieFileName, D_0035BA50, D_00206A50[gOpti` |
| src/engine/movies/movie.c:1063 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `bufadr` |
| src/engine/movies/movie.c:1308 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `load_big_font();` |
| src/engine/movies/movie.c:1432 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (gOptionsPictureRate[0] == 1) {` |
| src/engine/movies/movie.c:1450 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `MOVIE_SPEED_UP(1)` |
| src/engine/movies/movie.c:1537 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `name` |
| src/engine/movies/movie.c:1551 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `fid` |
| src/engine/movies/movie.c:1578 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `name` |
| src/engine/movies/movie.c:1591 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `fid` |
| src/engine/movies/movie_f2.c:19 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gOptionsPictureRate`, `gOptionsLanguage`, `D_0034363F`, `D_007C4FE8`, `gRestartFrames`, `gMovieFileName` |
| src/engine/movies/movie_f2.c:41 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gOptionsMovieKind` |
| src/engine/movies/movie_f2.c:53 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fid` |
| src/engine/movies/movie_f2.c:78 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gOptionsMovieKind` |
| src/engine/movies/movie_f2.c:90 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fid` |
| src/engine/movies/movie_f2.c:113 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `name` |
| src/engine/movies/movie_f2.c:126 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fid` |
| src/engine/movies/movie_f2.c:309 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `create_movie_player(0x180, 0xF0);` |
| src/engine/movies/movie_f2.c:318 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `end` |
| src/engine/movies/movie_f2.c:369 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_007C4FE8`, `gRestartFrames` |
| src/engine/not_sorted_yet/archive_pictures_f2.c:20 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `char *localize_file_name(char *name);` |
| src/engine/not_sorted_yet/helpers_own1_f2.c:358 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `i`, `p` |
| src/engine/not_sorted_yet/helpers_own1_f2.c:672 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `score` |
| src/engine/not_sorted_yet/helpers_own1_f2.c:738 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `score` |
| src/engine/not_sorted_yet/helpers_own1_f2.c:1096 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define MY_CHARACTER gPlayers[gGame.playerNo].unkB98` |
| src/engine/not_sorted_yet/own1_f2.c:105 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `memset(&gOptions, 0, 0x108);` |
| src/engine/not_sorted_yet/own1_f2.c:186 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define TYPE_WANTED gWorldState.type[g]` |
| src/engine/not_sorted_yet/own1_f2.c:210 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `area` |
| src/engine/not_sorted_yet/own1_f2.c:214 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `type` |
| src/engine/not_sorted_yet/own1_f2.c:234 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `e`, `enemySetCount` |
| src/engine/not_sorted_yet/own1_f2.c:269 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `area` |
| src/engine/not_sorted_yet/own1_f2.c:301 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (gOptions.fontBlock != 0) {` |
| src/engine/not_sorted_yet/own1_f2.c:308 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `flCompact();` |
| src/engine/not_sorted_yet/own1_f2.c:311 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `gSecondFontMemory`, `fontLoaded` |
| src/engine/not_sorted_yet/own1_f2.c:316 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fontBlock`, `unkF4` |
| src/engine/not_sorted_yet/own1_f2.c:376 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define MESSAGE_SIZE 0x100` |
| src/engine/not_sorted_yet/own1_f2.c:423 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `load_overlay(gOptions.language + 9);` |
| src/engine/not_sorted_yet/own1_f2.c:461 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `records` |
| src/engine/not_sorted_yet/own1_f2.c:466 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `1`, `records` |
| src/engine/not_sorted_yet/own2_f2.c:86 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define TEXT_LIST_LEFT 0x3C` |
| src/engine/not_sorted_yet/own2_f2.c:118 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SAVE_FLAGS_1 0x235C` |
| src/engine/not_sorted_yet/own2_f2.c:341 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `release_assets_by_key_range(1, 7);` |
| src/engine/not_sorted_yet/own2_f2.c:467 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gTimedTextTimes`, `gTimedTexts` |
| src/engine/not_sorted_yet/own2_f2.c:476 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pad10` |
| src/engine/not_sorted_yet/own2_f2.c:514 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk8`, `unkC` |
| src/engine/not_sorted_yet/own2_f2.c:644 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `e`, `j`, `D_002493F8` |
| src/engine/not_sorted_yet/own2_f2.c:671 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `e`, `j`, `D_002493F8` |
| src/engine/not_sorted_yet/own2_f2.c:779 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `image`, `1`, `image`, `p` |
| src/engine/not_sorted_yet/own3_f2.c:52 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk8`, `unkA`, `unkC`, `unkE`, `F2MenuEntry` |
| src/engine/not_sorted_yet/own3_f2.c:72 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk118`, `thirdLine`, `unk218`, `unk21C`, `unk220` |
| src/engine/not_sorted_yet/own3_f2.c:298 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `return` |
| src/engine/not_sorted_yet/own3_f2.c:336 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `thirdLine` |
| src/engine/not_sorted_yet/own3_f2.c:344 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (m->unkC->unkA != -1) {` |
| src/engine/not_sorted_yet/own3_f2.c:363 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk220` |
| src/engine/not_sorted_yet/own3_f2.c:372 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk220` |
| src/engine/not_sorted_yet/own3_f2.c:379 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk220`, `break`, `unk218`, `unk21C`, `unk220` |
| src/engine/not_sorted_yet/own3_f2.c:427 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (m->thirdLine[0] != 0 && m->unk220 != 0) {` |
| src/engine/not_sorted_yet/own4_f2.c:70 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(path, localize_file_name(path));` |
| src/engine/not_sorted_yet/own4_f2.c:78 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(path, localize_file_name(path));` |
| src/engine/not_sorted_yet/own4_f2.c:90 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sSnapPicture` |
| src/engine/not_sorted_yet/own4_f2.c:92 | `#ifdef VERSION_F2_US` | File 2 US | `sEsrbPicture` |
| src/engine/not_sorted_yet/own4_f2.c:109 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `picture` |
| src/engine/not_sorted_yet/own4_f2.c:128 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `picture` |
| src/engine/not_sorted_yet/own4_f2.c:133 | `#ifdef VERSION_F2_US` | File 2 US | `if (Archive_ReadFile(sEsrbPicture, gOptionsWorkMemory[0], 1,` |
| src/engine/not_sorted_yet/own4_f2.c:218 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `flag`, `flag` |
| src/engine/not_sorted_yet/own4_f2.c:361 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:395 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:434 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:468 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:497 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:638 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `1` |
| src/engine/pictures_and_textures/tim2.c:199 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0` |
| src/engine/pictures_and_textures/tim2.c:286 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sizes` |
| src/engine/sound/enemysnd.c:39 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `name`, `p`, `r`, `type`, `tsbSize`, `file`, `tqSize`, `buf` |
| src/engine/sound/sdr.c:481 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `op`, `16`, `8`, `cmd` |
| src/engine/sound/sebank.c:190 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define VOICE_FILES 1865` |
| src/engine/sound/sebank.c:195 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SOUND_PARTITION_FILES 430` |
| src/engine/sound/sebank.c:197 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define SOUND_PARTITION_FILES 422` |
| src/engine/sound/sebank.c:1192 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `gLastRemappedSound` |
| src/engine/sound/sebank.c:1197 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `gLastRemappedSound` |
| src/engine/sound/sebank.c:1201 | `#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL) && !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 2 JP | `gLastRemappedSound` |
| src/engine/sound/sebank.c:1385 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `end` |
| src/engine/sound/sebank.c:1394 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `end`, `p` |
| src/engine/sound/sebank.c:1434 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define WAVE_BANK (*in)` |
| src/engine/sound/sebank.c:1469 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `in`, `cnt` |
| src/engine/sound/sebank.c:1585 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `in` |
| src/engine/sound/sebank.c:1589 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `cnt` |
| src/engine/sound/sebank.c:2216 | `#if defined(VERSION_F2_US)` | File 2 US | `#define ROOM_PART_FILES 1087` |
| src/engine/sound/sebank.c:2218 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `#define ROOM_PART_FILES 1122` |
| src/engine/starting_up/boot.c:304 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `sceGsResetGraph(0, 1, 3, 0);` |
| src/engine/starting_up/boot_f2.c:23 | `#ifdef VERSION_F2_US` | File 2 US | `#define FIRST_NOTICE 1` |
| src/engine/starting_up/bootinit.c:58 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define SHARED_TEXTURES 2` |
| src/engine/starting_up/bootinit.c:63 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define SHARED_TEXTURES 3` |
| src/engine/starting_up/bootinit.c:353 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gBackgroundColour`, `gBackgroundColour`, `gBackgroundColour` |
| src/engine/starting_up/bootinit.c:786 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `PatchInit();` |
| src/engine/starting_up/boottask.c:32 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define LAST_BOOT_STEP 12` |
| src/engine/starting_up/boottask.c:62 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `func_0019FEC0();` |
| src/engine/starting_up/boottask.c:69 | `#ifdef VERSION_F2_US` | File 2 US | `Tsk_Execute(run_vibration_task, 14);` |
| src/engine/starting_up/boottask.c:80 | `#if defined(VERSION_F2_PAL)` | File 2 PAL | `unkCE` |
| src/engine/starting_up/boottask.c:82 | `#elif defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `unkCE` |
| src/engine/starting_up/boottask.c:104 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `load_online_overlay(1);` |
| src/engine/starting_up/boottask.c:174 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `count`, `break`, `count`, `break`, `count`, `break`, `count`, `break` and 1 more |
| src/engine/starting_up/boottask.c:293 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `flSetRenderState(RS_BG_COLOR, 0xFF000000);` |
| src/engine/starting_up/frame.c:57 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SCREEN_WIDTH 512` |
| src/engine/starting_up/frame.c:80 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `unkCF` |
| src/engine/starting_up/frame.c:117 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `csr`, `vsync` |
| src/engine/starting_up/frame.c:212 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `D_0024AC1C` |
| src/engine/starting_up/gamedata.c:174 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `66` |
| src/engine/starting_up/gamedata.c:292 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `memset(&gGame, 0, 0xD4);` |
| src/engine/starting_up/gamedata.c:565 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define OVL_FRONT_END 5` |
| src/engine/starting_up/gamedata.c:598 | `#if !defined(VERSION_F1_US_V2_00) && !defined(VERSION_F1_PAL)` | File 1 JP, File 1 US v1.01, File 2 JP, File 2 US, File 2 PAL | `func_001B69B0();` |
| src/engine/starting_up/gamedata.c:922 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `66` |
| src/engine/starting_up/gameinit.c:53 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `memset(&gOptions, 0, 0xF4);` |
| src/engine/starting_up/gameinit.c:55 | `#elif defined(VERSION_F1_US_V2_00)` | File 1 US v2.00 | `memset(&gOptions, 0, 0xF0);` |
| src/engine/starting_up/gameinit.c:151 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `size`, `p`, `size`, `left` |
| src/engine/starting_up/gameinit.c:352 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gDictionaryBuffer` |
| src/engine/starting_up/gameinit.c:359 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `Build_MakeStamp();` |
| src/engine/starting_up/gameinit.c:363 | `#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `func_001AC0C0();` |
| src/engine/starting_up/gameinit.c:368 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MAIN_ARENA_SIZE 0x6C0000` |
| src/engine/starting_up/gameinit.c:417 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gSpareArena` |
| src/engine/starting_up/gameinit.c:430 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `Build_MakeStamp();` |
| src/engine/starting_up/gamestart.c:84 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `8` |
| src/engine/starting_up/gamestart.c:190 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#pragma opt_propagation off` |
| src/engine/starting_up/gamestart.c:199 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `buf`, `buf`, `0x7FFFFFFF` |
| src/engine/starting_up/gamestart.c:208 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `id` |
| src/engine/starting_up/gamestart.c:214 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (Archive_ReadFile(D_00216C20[n], buf, 1, 0) > 0) {` |
| src/engine/starting_up/gamestart.c:217 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `if (Archive_ReadFile(D_00216C20[0], buf, 1, 0) > 0) {` |
| src/engine/starting_up/main.c:23 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `i`, `argc`, `break` |
| src/engine/starting_up/main.c:41 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `init_boot_graphics_and_image();` |
| src/engine/starting_up/main.c:48 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `continue`, `continue`, `MyEtherInitMode` |
| src/engine/starting_up/options.c:40 | `#if defined(VERSION_F2_PAL)` | File 2 PAL | `#define LOAD_REGIONAL_OPTIONS() (gOptions.unkEC = gSavedOpti` |
| src/engine/starting_up/options.c:42 | `#elif defined(VERSION_F2_US)` | File 2 US | `#define LOAD_REGIONAL_OPTIONS() (gOptions.unkEC = gSavedOpti` |
| src/engine/starting_up/options.c:44 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `#define LOAD_REGIONAL_OPTIONS() (gOptions.language = gSavedO` |
| src/engine/starting_up/options.c:168 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `#define ADJUST_MAX 16` |
| src/engine/starting_up/options.c:357 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `o`, `language`, `unkF`, `halfRate`, `unkB5`, `o`, `language`, `unk3` and 31 more |
| src/engine/starting_up/options.c:423 | `#ifdef VERSION_F2_US` | File 2 US | `unkF`, `halfRate`, `unkB5`, `language`, `unk3`, `unk4` |
| src/engine/starting_up/options.c:430 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `unkB5`, `unkF`, `halfRate`, `unk3`, `unk4` |
| src/engine/starting_up/options.c:434 | `#ifndef VERSION_F1_US_V2_00` | File 1 JP, File 1 US v1.01, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `language` |
| src/engine/starting_up/options.c:439 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `unkB5`, `unkF`, `unk3`, `halfRate`, `unk4` |
| src/engine/starting_up/options.c:466 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `language` |
| src/engine/starting_up/options.c:501 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_001B6990(0x54);` |
| src/engine/starting_up/options.c:577 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define STREAM_CHANNELS gAdxStreams[k].nch` |
| src/engine/starting_up/options.c:590 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `3`, `D_0029B050` |
| src/engine/starting_up/options.c:610 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `nch` |
| src/engine/starting_up/options.c:906 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00820860(to, msg, kind, a3);` |
| src/engine/starting_up/options.c:925 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_008212F0(player, 0, 0);` |
| src/engine/starting_up/options.c:942 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1` |
| src/engine/starting_up/options.c:962 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1` |
| src/engine/starting_up/options.c:983 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0` |
| src/engine/starting_up/options.c:1004 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00821B50(a);` |
| src/engine/starting_up/options.c:1029 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00821D60();` |
| src/engine/starting_up/options.c:1054 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00822760();` |
| src/engine/starting_up/options.c:1068 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `get_session_mode_byte();` |
| src/engine/starting_up/options.c:1087 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00821130(player, 0, 0);` |
| src/engine/starting_up/options.c:1108 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_008229C0();` |
| src/engine/starting_up/options.c:1619 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00821400(player, 0, 0);` |
| src/engine/starting_up/options.c:1638 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1` |
| src/engine/starting_up/options.c:1658 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0` |
| src/engine/starting_up/options.c:1689 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gSavedOptions` |
| src/engine/starting_up/roomdata.c:26 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gLanguageBinSuffixes` |
| src/engine/starting_up/roomdata.c:50 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define COPY1 copy[1]` |
| src/engine/starting_up/roomdata.c:79 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `copy1` |
| src/engine/starting_up/roomdata.c:94 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `copy1` |
| src/engine/starting_up/roomdata.c:160 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_00238728, o->scenario, gLanguageBinSuffixes[` |
| src/engine/starting_up/roomdata.c:167 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_00238748, o->scenario, gLanguageBinSuffixes[` |
| src/engine/starting_up/scenario.c:175 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `kMovieArchiveName`, `name` |
| src/engine/starting_up/scenario.c:413 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_002386C8, opt->scenario, gLanguageBinSuffixe` |
| src/engine/starting_up/scenario.c:420 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(name, localize_file_name(name));` |
| src/engine/starting_up/scenario.c:429 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_00238708, opt->scenario, gLanguageBinSuffixe` |
| src/engine/starting_up/scenario.c:436 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(name, localize_file_name(name));` |
| src/engine/starting_up/scenario.c:494 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `read`, `read`, `break`, `read`, `break` |
| src/engine/starting_up/scenario.c:593 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SPEECH_LANGUAGE , gSpeechLanguageSuffixes[o->languag` |
| src/engine/starting_up/scenario.c:600 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define CLEAR_SPEECH(buf, size) memset((void *)(buf), 0, siz` |
| src/engine/starting_up/scenario.c:687 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SPEECH_PTR u8 *` |
| src/engine/starting_up/sys.c:18 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define WORK_MEMORY_SIZE 0x01700000` |
| src/engine/starting_up/sys.c:24 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define WORK_MEMORY_ADDRESS 0x00880000` |
| src/engine/starting_up/sys.c:66 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define VOICE_MODULE 10` |
| src/engine/starting_up/sys.c:153 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `set_up_hdd_driver_stack();` |
| src/engine/starting_up/sys.c:155 | `#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `flPS2IopModuleLoad(D_00231A90, 0, NULL, 0);` |
| src/engine/starting_up/sys.c:190 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `clearColor` |
| src/engine/starting_up/sys.c:213 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `D_0024AC1C` |
| src/engine/starting_up/sys.c:291 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0024AC1C` |
| src/engine/starting_up/sys.c:294 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `Gs_SetupDisplay(4, 4, 1, 1, 1);` |
| src/engine/starting_up/task.c:14 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define OVL_ONLINE 9` |
| src/engine/starting_up/task.c:17 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define OVL_ONLINE 8` |
| src/engine/text/font.c:52 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 US v2.00, File 1 PAL, File 2 PAL | `static s32 is_glyph_in_range(DrawList *dl, u32 glyph);` |
| src/engine/text/font.c:60 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `#define PACKET_BYTES 0x48170` |
| src/engine/text/font.c:67 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `#define TEXT_LENGTH(s) measure_text_width((const u8 *)((u8 *` |
| src/engine/text/font.c:78 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk2A`, `b` |
| src/engine/text/font.c:82 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `unk2A`, `b` |
| src/engine/text/font.c:143 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `nibbles`, `qwc`, `f`, `f`, `nibbles`, `nibbles`, `nibbles` and 26 more |
| src/engine/text/font.c:263 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `m`, `0x10000003`, `0`, `0`, `0x51000003`, `q`, `0xE` and 4 more |
| src/engine/text/font.c:358 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `sendNow` |
| src/engine/text/font.c:362 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `noShadow`, `unkA0` |
| src/engine/text/font.c:376 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 US v2.00, File 1 PAL, File 2 PAL | `glyphCount`, `unk90`, `unicode` |
| src/engine/text/font.c:406 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `start` |
| src/engine/text/font.c:449 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `glyphCount`, `unk90`, `unicode` |
| src/engine/text/font.c:507 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `sendNow` |
| src/engine/text/font.c:511 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `noShadow`, `unkA0` |
| src/engine/text/font.c:525 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `glyphCount`, `unk90`, `unicode` |
| src/engine/text/font.c:559 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `start` |
| src/engine/text/font.c:573 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_active_font_no_shadow(1);` |
| src/engine/text/font.c:579 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `buf`, `fontReady`, `buf`, `fontLoaded`, `fontReady` |
| src/engine/text/font.c:633 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `mode` |
| src/engine/text/font.c:849 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `return` |
| src/engine/text/font.c:1055 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `c`, `arg`, `buf`, `tag`, `done`, `o`, `shift`, `centre` and 57 more |
| src/engine/text/font.c:1070 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `tagArg` |
| src/engine/text/font.c:1133 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `tagArg` |
| src/engine/text/font.c:1366 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `src` |
| src/engine/text/font.c:1377 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `src` |
| src/engine/text/font.c:1455 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `ox`, `oy`, `x`, `x0`, `y0`, `y`, `h` and 44 more |
| src/engine/text/font.c:1585 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dl`, `return` |
| src/engine/text/font.c:1604 | `#ifdef VERSION_F2_US` | File 2 US | `x` |
| src/engine/text/font.c:1625 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `return` |
| src/engine/text/font.c:1646 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `1`, `continue` |
| src/engine/text/font.c:1652 | `#ifdef VERSION_F2_US` | File 2 US | `x`, `x`, `2` |
| src/engine/text/font.c:1698 | `#ifdef VERSION_F2_US` | File 2 US | `x` |
| src/engine/text/font.c:1751 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `x0`, `g`, `p`, `half`, `dl`, `head`, `glyph`, `c` and 30 more |
| src/engine/text/font.c:1860 | `#ifdef VERSION_F2_US` | File 2 US | `1`, `continue` |
| src/engine/text/font.c:1913 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 US v2.00, File 1 PAL, File 2 PAL | `static` |
| src/engine/text/font.c:2042 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dl`, `return`, `return` |
| src/engine/text/font.c:2153 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `end`, `0xF0000000`, `0`, `0`, `0`, `p` |
| src/engine/text/font.c:2325 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `u`, `v`, `x0`, `y0`, `x1`, `y1`, `p` |
| src/engine/text/text.c:133 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define DESCRIPTION_SIZE 0x100` |
| src/engine/text/text.c:160 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `NULL`, `gExtraNamesByLanguage` |
| src/engine/text/textwidth_f2.c:36 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1`, `continue` |
| src/engine/text/utf8_to_unicode.c:33 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `if (code > 0xBF) {` |
| src/game/combat/hit_shapes/actor_pushing.c:299 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `obj`, `weight`, `partnerWeights` |
| src/game/combat/hit_sweeps_f1.c:117 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `center`, `t`, `nearest`, `ball`, `attacker`, `pos`, `i`, `strength` and 10 more |
| src/game/combat/hit_sweeps_f1.c:238 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `center`, `t`, `nearest`, `ball`, `attacker`, `wall`, `pos`, `i` and 9 more |
| src/game/effects/effect_spawn_character_splashes_f1.c:27 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `d`, `st` |
| src/game/enemies/common/motion_change.c:39 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad`, `left`, `PalThing`, `p` |
| src/game/enemies/crow/crow.c:55 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `D_00239D7C` |
| src/game/enemies/leechman/leechman_steps_f1.c:873 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad0`, `seen`, `last`, `LeechmanTracker` |
| src/game/enemies/low_detail_zombie_f1.c:57 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `c` |
| src/game/enemies/low_detail_zombie_f1.c:78 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `n`, `6`, `c`, `key`, `frame`, `frame` |
| src/game/game_flow/game_setup/event_message_cues.c:247 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (tab[gMsgCaption.index * 2] != 0) {` |
| src/game/game_flow/game_setup/event_message_cues.c:265 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pp`, `i`, `n` |
| src/game/game_flow/game_setup/event_messages.c:356 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `D_0023BD70`, `D_0023BD64`, `D_0023BD60`, `D_0023BD5C`, `D_0023BD58`, `D_0023BD54`, `gBackdropColourKey`, `unk14` and 6 more |
| src/game/game_flow/game_setup/game_setup.c:136 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `memset(&gGame, 0, 0xD4);` |
| src/game/game_flow/game_setup/game_setup.c:197 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `func_006BA8C0();` |
| src/game/game_flow/game_setup/game_setup.c:212 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US_V2_00)` | File 1 US v2.00, File 1 PAL | `set_background_colour(0);` |
| src/game/game_flow/game_setup/game_setup.c:368 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `func_006BA8C0();` |
| src/game/game_flow/game_setup/game_setup.c:376 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `void register_unique_render_callback_up(void (*fn)(void));` |
| src/game/game_flow/game_setup/game_setup.c:433 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `register_unique_render_callback_up(draw_queued_messages);` |
| src/game/game_flow/game_setup/game_setup_from_select.c:43 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define PROMPT_SIZE 0x40` |
| src/game/game_flow/game_setup/game_setup_from_select.c:72 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `j`, `i`, `src`, `n` |
| src/game/game_flow/game_setup/game_setup_from_select.c:200 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define GRID_CELL_WIDTH 12` |
| src/game/game_flow/game_setup/game_start.c:49 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `opt`, `g`, `sel` |
| src/game/game_flow/game_setup/game_start.c:61 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `return`, `opt`, `g`, `sel` |
| src/game/game_flow/game_setup/game_start.c:140 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `gStartRoomsByPlayer`, `mode`, `ids`, `D_0023BD84`, `unk36`, `D_0023BD85`, `mode`, `D_0048AEA4` and 3 more |
| src/game/game_flow/room_change/game_phase_play_message_f1.c:18 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 Session_GetModeByJump(void);` |
| src/game/game_flow/room_change/game_phase_play_message_f1.c:171 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `Session_GetModeByJump();` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:40 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `no_map` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:59 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `play`, `mapOpen` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:98 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `return` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:127 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `Session_End();` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:143 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `Session_End();` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:14 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `set_background_colour(0);` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:26 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `scenario`, `file` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:31 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `Session_End();` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:172 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `prepare_captions();` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:193 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `start_captions();` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:201 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3C`, `timer`, `step`, `unk3C`, `timer`, `step` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:243 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `break` |
| src/game/game_flow/room_change/game_phase_scenario_intro_f1.c:162 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `break` |
| src/game/game_flow/room_change/game_phase_scenario_intro_f1.c:209 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `i`, `4`, `1`, `0` |
| src/game/game_flow/room_change/game_phase_show_results.c:5 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SAVE_NOTICE_DRAW() ErrorPicture_Draw()` |
| src/game/game_flow/room_change/game_phase_show_results.c:30 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `return` |
| src/game/game_flow/room_change/game_phase_show_results.c:107 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `Frame_RunSystemFrames(3);` |
| src/game/game_flow/room_change/game_phases_f1.c:24 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gBootInfoRecord` |
| src/game/game_flow/room_change/game_phases_f1.c:39 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `o`, `i`, `slot`, `scenario` |
| src/game/game_flow/room_change/game_phases_f1.c:48 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `D_002F88D0` |
| src/game/game_flow/room_change/game_phases_f1.c:55 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `SuspendedGame_Restore();` |
| src/game/game_flow/room_change/game_phases_f1.c:63 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `playerCount`, `difficulty`, `scenario`, `scenario`, `playerCharacter`, `playerCostume`, `playerModel`, `o` and 9 more |
| src/game/game_flow/room_change/game_phases_f1.c:102 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `timer`, `return`, `unkB` |
| src/game/game_flow/room_change/game_phases_f1.c:119 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `clr_shell_work();` |
| src/game/game_flow/room_change/game_task.c:26 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gPhaseRanTwice` |
| src/game/game_flow/room_change/game_task.c:54 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gPhaseRanTwice` |
| src/game/game_flow/room_change/game_task.c:138 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gPhaseRanTwice`, `again` |
| src/game/game_flow/room_change/game_task.c:171 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `timer` |
| src/game/game_flow/room_change/game_task.c:187 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `D_0023BE98`, `unk19` |
| src/game/game_flow/room_change/game_task_f1.c:27 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkB` |
| src/game/game_flow/room_change/game_task_f1.c:36 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_00306659` |
| src/game/game_flow/room_change/result_screen_draw_event_list.c:11 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `pos`, `item`, `i`, `x`, `y`, `end`, `name`, `text` and 1 more |
| src/game/game_flow/room_change/result_screen_draw_stats_page.c:39 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `ScreenSprites_Draw(D_006D9C50, 5, 0xFFB712FF, 0);` |
| src/game/game_flow/room_change/result_screen_draw_stats_page.c:148 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (i < 6) {` |
| src/game/game_flow/room_change/results_f1.c:105 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `ScreenSprites_Draw(D_006D96A0, 8, -1, 0);` |
| src/game/game_flow/room_change/results_players_f1.c:22 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define RESULT_OK 0x10` |
| src/game/game_flow/room_change/results_players_f1.c:45 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `set_active_font_no_shadow(1);` |
| src/game/game_flow/room_change/results_players_f1.c:110 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `lineB`, `i`, `3`, `nameA` |
| src/game/game_flow/room_change/results_players_f1.c:245 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `set_active_font_no_shadow(0);` |
| src/game/game_flow/room_change/results_players_f1.c:397 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `9` |
| src/game/game_flow/room_change/results_players_f1.c:633 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `9` |
| src/game/items/inventory/inventory.c:435 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 disabled_feature_query_zero(s32 id);` |
| src/game/items/inventory/inventory.c:457 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (disabled_feature_query_zero(0x4E) != 0) {` |
| src/game/items/inventory/item_swap_and_health_effects.c:172 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `0x40` |
| src/game/items/inventory/item_swap_and_health_effects.c:178 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `0x40` |
| src/game/items/inventory/item_swap_and_health_effects.c:190 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (disabled_feature_query_zero(0x4E) != 0) {` |
| src/game/items/inventory/item_swap_and_health_effects.c:258 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (disabled_feature_query_zero(0x4E) != 0) {` |
| src/game/not_sorted_yet/actor_model_works_and_particles.c:162 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `x`, `yz` |
| src/game/not_sorted_yet/camera_view_and_small_jobs.c:92 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gChoiceCursorWidths` |
| src/game/not_sorted_yet/camera_view_and_small_jobs.c:107 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `width` |
| src/game/not_sorted_yet/camera_view_and_small_jobs.c:112 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `width`, `width` |
| src/game/not_sorted_yet/character_common_work.c:161 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `return` |
| src/game/not_sorted_yet/item_use_and_interaction_jobs.c:331 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0` |
| src/game/not_sorted_yet/job_claim_spot_and_queue_reaction_f1.c:107 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `Actor_QueueReaction(p, 0);` |
| src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c:1188 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `sprintf(text, (char *)D_00709CB0, get_interaction_prompt_str` |
| src/game/not_sorted_yet/place_actor_from_scene_record.c:453 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SHARED_MOTIONS(o) FIELD(o, u8, CHR(0xB99))` |
| src/game/not_sorted_yet/pose_works_rise_and_fall.c:30 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gFallingPoseAccel` |
| src/game/not_sorted_yet/pose_works_rise_and_fall.c:121 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `out`, `out`, `out` |
| src/game/not_sorted_yet/prompt_jobs_and_helpers.c:967 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `Actor_QueueReaction(p, 0);` |
| src/game/not_sorted_yet/task_pool_room_sound_and_camera_control.c:810 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `unkBD` |
| src/game/not_sorted_yet/trigger_zones.c:288 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `on` |
| src/game/other_characters/command_steps/command_steps_f1.c:260 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (n->demoTimer == 0x12) {` |
| src/game/partner_ai/choosing_a_goal.c:688 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define LEFT_STICK 0xFA8` |
| src/game/partner_ai/fighting_plans_f2.c:78 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `py`, `pz` |
| src/game/partner_ai/fighting_plans_f2.c:85 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define py (&at.y)` |
| src/game/partner_ai/finding_the_way.c:30 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `LinkId` |
| src/game/partner_ai/finding_the_way.c:392 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `rv` |
| src/game/partner_ai/finding_the_way.c:424 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define rv (&gWorldState.roomVariant[id])` |
| src/game/partner_ai/finding_the_way.c:936 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r` |
| src/game/partner_ai/finding_the_way.c:1169 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `k`, `128` |
| src/game/partner_ai/going_to_other_rooms.c:421 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `type` |
| src/game/partner_ai/picking_up_items.c:110 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `#define CARRIED_ITEMS 8` |
| src/game/partner_ai/places_and_zones.c:179 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `rv`, `np` |
| src/game/partner_ai/places_and_zones.c:207 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define rv (&gWorldState.roomVariant[room])` |
| src/game/partner_ai/places_and_zones.c:295 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `pl` |
| src/game/partner_ai/places_and_zones.c:348 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define pl (&gPartnerRooms[room].places)` |
| src/game/partner_ai/weapons.c:945 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `i`, `n`, `best`, `rank`, `dist`, `c`, `slots` |
| src/game/player/char_update_hanging_bones_f1.c:35 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `ids`, `ids` |
| src/game/player/face_update_eyes.c:45 | `#if !defined(VERSION_F1_PAL) && !defined(VERSION_F1_US)` | File 1 JP, File 2 JP, File 2 US, File 2 PAL | `k` |
| src/game/player/face_update_eyes.c:56 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `k` |
| src/game/player/held_by_gamma_hunter.c:27 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `kOneTenth` |
| src/game/player/hurt/hurt_blown_away.c:89 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `by`, `break`, `by`, `break` |
| src/game/player/movement/action_checks.c:609 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `if (o->type == ACTOR_TYPE_PLAYER && !o->isNpc) {` |
| src/game/player/player.c:1306 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `nv` |
| src/game/player/player.c:1309 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `0` |
| src/game/player/player.c:1568 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `nv`, `virus` |
| src/game/player/player.c:2720 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `if (o->unkBD0 \|\| D_0048C01D[0]) {` |
| src/game/player/player.c:3319 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `if (gGame.msgPlaying != 0 \|\| gGame.unkBD != 0) {` |
| src/game/player/player.c:3438 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `memset((u8 *)o + 0xB34, 0, 0x18);` |
| src/game/player/player.c:4357 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define PICK_UP_TIME_IS_UP(o) ((o)->timer1 == 0 \|\| (u32)(o)-` |
| src/game/player/player_3.c:1100 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define PLAYERS_HELD_FROM_MAP (gGame.unkBD != 0)` |
| src/game/player/player_4.c:951 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `state`, `operation`, `targetRoom`, `delaySeconds` |
| src/game/player/player_become_zombie.c:50 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `if (!(o->status & 4) && !(o->flags & 0x20000000)) {` |
| src/game/player/player_npc_pool.c:202 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_006E7C50` |
| src/game/player/player_npc_pool.c:278 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad`, `drift`, `PalNpcEyes`, `drift`, `drift`, `drift` |
| src/game/player/player_npc_pool.c:701 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0`, `0` |
| src/game/player/player_room_start.c:611 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0x400000`, `0xFFBFFFFF` |
| src/game/rooms/collision/collision.c:1013 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `out`, `v`, `k`, `face`, `edge`, `kind`, `res`, `nface` and 11 more |
| src/game/rooms/objects/grid_constrain_move_f1.c:38 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `i`, `cell`, `dir`, `p`, `q`, `e`, `d0`, `lim` and 25 more |
| src/game/scripts/scripts.c:258 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `n`, `v`, `0` |
| src/game/scripts/scripts.c:1349 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define FIND_PLAYER(p, i)` |
| src/game/scripts/scripts_11_f2.c:398 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `z`, `v`, `b`, `z` and 4 more |
| src/game/scripts/scripts_11_f2.c:1035 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `z`, `v`, `b`, `z` and 4 more |
| src/game/scripts/scripts_2.c:941 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a0`, `a1`, `a2`, `D_0048B5B0` and 1 more |
| src/game/scripts/scripts_f2.c:1028 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a0`, `a1`, `a2`, `0` |
| src/game/scripts/scripts_f2.c:1056 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a0`, `a1`, `a2`, `0` |
| src/game/scripts/scripts_room_script_online.c:370 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `kind`, `n`, `on`, `break` and 3 more |
| src/game/scripts/scripts_room_script_online.c:430 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `shared`, `n`, `on`, `0` |
| src/game/scripts/scripts_room_script_online.c:560 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a`, `k`, `p`, `0` and 12 more |
| src/game/scripts/scripts_room_script_online.c:779 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a0`, `a1`, `a2`, `0` |
| src/game/talk/speech/speech.c:503 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (gGame.playerNo != gPlayers[j].kind && gPlayers[j].active` |
| src/game/talk/speech/speech.c:992 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SPEECH_TWO_BYTES(p) ((classify_font_char_span(p) & 3` |
| src/game/talk/speech/speech_update_f1.c:18 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SPEECH_TWO_BYTES(p) ((classify_font_char_span(p) & 3` |
| src/game/talk/speech/speech_update_f1.c:86 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `3` |
| src/game/talk/speech/spk_text_and_history.c:93 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `remove_text_bank_messages(t->unkE, t->unk12);` |
| src/menus/character_select/scores_stats_and_restore.c:673 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SCORE_OFFLINE 0` |
| src/menus/character_select/scores_stats_and_restore.c:1341 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `memcpy(gEnemyGroupsOn, gSuspendedGame.unkF28, 0x20);` |
| src/menus/character_select/scores_stats_and_restore.c:1447 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define LATE(x) ((x) + 0x10)` |
| src/menus/character_select/scores_stats_and_restore.c:1555 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `bits` |
| src/menus/character_select/scores_stats_and_restore.c:1560 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (g->unk117A[i] & (1 << j)) {` |
| src/menus/character_select/scores_stats_and_restore.c:1666 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `g->unk117A[i] \|= (u16)(1 << j);` |
| src/menus/character_select/scores_stats_and_restore.c:1689 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `o`, `3` |
| src/menus/character_select/scores_stats_and_restore.c:1747 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `}` |
| src/menus/collection/collection_f1.c:46 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_0054D5A0`, `D_0054D660`, `D_0054D680`, `D_0054D560`, `D_0054D580`, `D_0054D5A0`, `D_0054D5C0`, `D_0054D5E0` and 5 more |
| src/menus/collection/collection_f1.c:353 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `create_text_message_unless_suppressed(0, 0x140, 0x2A, 1, 0x1` |
| src/menus/collection/collection_f1.c:686 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `char **get_records_page_labels(void);` |
| src/menus/collection/collection_f1.c:709 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:723 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:745 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `set_active_font_cursor_xy(gRecordsTextPlaces[6].x, gRecordsT` |
| src/menus/collection/collection_f1.c:751 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gUsRecordLabelPlaces`, `gUsRecordLabels` |
| src/menus/collection/collection_f1.c:769 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text`, `x` |
| src/menus/collection/collection_f1.c:803 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:811 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `n` |
| src/menus/collection/collection_f1.c:842 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `5` |
| src/menus/collection/collection_f1.c:850 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text`, `i`, `5`, `x`, `y`, `n` |
| src/menus/collection/collection_f1.c:2115 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `Title_DrawColourGrid();` |
| src/menus/collection/collection_f1.c:2146 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `Title_DrawColourGrid();` |
| src/menus/collection/collection_f1.c:2369 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void PatchLoadinDNAS_Init(void);` |
| src/menus/collection/collection_f1.c:2474 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step` |
| src/menus/collection/collection_f1.c:2495 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step`, `break` |
| src/menus/collection/collection_f1.c:2546 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 10:` |
| src/menus/collection/collection_f1.c:2568 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `set_active_font_no_shadow(1);` |
| src/menus/collection/collection_f1.c:2611 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `set_active_font_no_shadow(0);` |
| src/menus/collection/collection_f1.c:3786 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:3802 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4181 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4283 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4312 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r`, `y`, `r`, `y` |
| src/menus/collection/collection_f1.c:4348 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4437 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `page`, `scroll`, `step`, `break` |
| src/menus/collection/collection_f1.c:4491 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `break` |
| src/menus/collection/collection_f1.c:4621 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4625 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4935 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4966 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4984 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `id` |
| src/menus/collection/collection_f1.c:4999 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:5351 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk0`, `bought`, `unk239C`, `PalSave` |
| src/menus/collection/collection_f1.c:5365 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `i` |
| src/menus/collection/collection_f1.c:5371 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `PAL_SAVE->bought[(u32)bit >> 5] \|= 1 << (bit & 0x1F);` |
| src/menus/collection/collection_f2.c:128 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `name` |
| src/menus/collection/collection_f2.c:144 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `queue`, `queue`, `name`, `buf`, `listFile`, `size` |
| src/menus/collection/collection_f2.c:384 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `waitFrames`, `w`, `break` |
| src/menus/collection/collection_f2.c:431 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `return` |
| src/menus/collection/collection_f2.c:436 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Font_FreeSecond();` |
| src/menus/collection/collection_f2.c:487 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `break`, `break`, `break` |
| src/menus/collection/collection_f2.c:662 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (i + 1 >= 97 && i + 1 < 117) {` |
| src/menus/collection/collection_f2.c:1019 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `lines` |
| src/menus/collection/collection_f2.c:1027 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `lines` |
| src/menus/collection/collection_f2.c:1580 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0x10000008`, `0`, `0`, `0x51000008`, `0xE`, `0`, `0x3F`, `6` and 11 more |
| src/menus/collection/collection_subtitles_f2.c:22 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define WORK_MEMORY gOptionsWorkMemory[0]` |
| src/menus/collection/collection_subtitles_f2.c:51 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SUB_ENTRY entry[-1]` |
| src/menus/collection/collection_subtitles_f2.c:232 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0x20`, `length`, `n` |
| src/menus/collection/collection_subtitles_f2.c:254 | `#ifdef VERSION_F2_US` | File 2 US | `void MovieSubtitles_RunFrame(void) {` |
| src/menus/collection/collection_subtitles_f2.c:307 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `entry` |
| src/menus/collection/collection_subtitles_f2.c:343 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0034363F`, `note`, `note`, `halfRate`, `0`, `0`, `halfRate`, `0` and 1 more |
| src/menus/collection/lists_f2.c:14 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `#define RECORDS_NEXT PAD_OK` |
| src/menus/collection/lists_f2.c:782 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `draw_text_at_cursor(func_001C1EC0(s->file[s->cur]));` |
| src/menus/collection/lists_f2.c:795 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_font_square_size(0x16);` |
| src/menus/collection/lists_f2.c:813 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(1);` |
| src/menus/collection/lists_f2.c:818 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/collection/lists_f2.c:855 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_active_font_packed_rgba(D_00569FC8[0]);` |
| src/menus/collection/lists_f2.c:1385 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `draw_text_at_cursor(func_001C1EC0(s->file[s->cur]));` |
| src/menus/collection/lists_f2.c:1398 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_font_square_size(0x16);` |
| src/menus/collection/lists_f2.c:1416 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(1);` |
| src/menus/collection/lists_f2.c:1421 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/collection/lists_f2.c:1570 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/collection/lists_f2.c:1578 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/collection/lists_f2.c:1588 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `px`, `py`, `2` |
| src/menus/collection/lists_f2.c:1685 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (s->f2_unk8B64 == 0) {` |
| src/menus/collection/lists_f2.c:1736 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `draw_text_at_cursor(func_001C1EC0(s->file[s->cur]));` |
| src/menus/collection/lists_f2.c:1749 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_font_square_size(0x16);` |
| src/menus/collection/lists_f2.c:1767 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(1);` |
| src/menus/collection/lists_f2.c:1772 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/collection/lists_f2.c:1887 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `lines`, `px`, `k`, `py`, `who` |
| src/menus/collection/lists_f2.c:1901 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/collection/lists_f2.c:1908 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/collection/lists_f2.c:1917 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `px`, `py`, `2` |
| src/menus/collection/lists_f2.c:1957 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `ty`, `tx` |
| src/menus/collection/lists_f2.c:2470 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `o` |
| src/menus/collection/lists_f2.c:2624 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `unk190` |
| src/menus/collection/lists_f2.c:2631 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `if (D_003137B1[0] >= 2)` |
| src/menus/collection/lists_f2.c:2638 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `itemCount`, `extended` |
| src/menus/collection/lists_f2.c:2660 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sub` |
| src/menus/collection/lists_f2.c:2673 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `release_assets_by_key_range(0, 10);` |
| src/menus/collection/lists_f2.c:2683 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `break` |
| src/menus/collection/lists_f2.c:2722 | `#ifdef VERSION_F2_US` | File 2 US | `set_text_no_shadow(1);` |
| src/menus/collection/lists_f2.c:2770 | `#ifdef VERSION_F2_US` | File 2 US | `set_text_no_shadow(0);` |
| src/menus/collection/lists_f2.c:2894 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `break`, `break`, `break`, `break`, `break`, `break`, `break` |
| src/menus/collection/lists_f2.c:3108 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define ADJUST_MAX 16` |
| src/menus/collection/lists_f2.c:3449 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `void draw_menu_pictures_at_depth(Item12 *t, s32 n, u32 color` |
| src/menus/collection/lists_f2.c:3477 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pw`, `px`, `part`, `white` |
| src/menus/collection/lists_f2.c:3487 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `continue` |
| src/menus/collection/lists_f2.c:3496 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `part`, `id`, `0x10`, `w`, `id`, `0x10`, `w`, `id` and 2 more |
| src/menus/collection/lists_f2.c:3521 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (k >= 0x18 && k < 0x1C) {` |
| src/menus/collection/lists_f2.c:3531 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `k`, `40`, `part`, `id`, `pw`, `pw`, `white`, `h` and 8 more |
| src/menus/collection/lists_f2.c:3622 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SHOWN_X(v) (-((v) / 2))` |
| src/menus/collection/lists_f2.c:3870 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `Title_DrawColourGrid();` |
| src/menus/collection/lists_f2.c:3900 | `#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `Title_DrawColourGrid();` |
| src/menus/collection/lists_f2.c:4042 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `unk190` |
| src/menus/collection/lists_f2.c:4071 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `x`, `y`, `i`, `box`, `w`, `size`, `msg`, `p` and 41 more |
| src/menus/collection/lists_f2.c:4584 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gRestartLanguageLetters`, `gOptionsLanguage` |
| src/menus/collection/lists_f2.c:4613 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gRestartWords`, `gRestartWords` |
| src/menus/collection/lists_f2.c:5713 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line + 8], D_0056C750, get_character_firs` |
| src/menus/collection/lists_f2.c:5720 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line + 9], D_0056C790, get_character_firs` |
| src/menus/collection/lists_f2.c:5728 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line], D_0056C7D0, get_character_first_na` |
| src/menus/collection/lists_f2.c:5736 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line + 8], D_0056C800, get_character_firs` |
| src/menus/collection/lists_f2.c:5743 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line + 9], D_0056C840, get_character_firs` |
| src/menus/collection/lists_f2.c:5751 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line], D_0056C880, get_character_first_na` |
| src/menus/collection/lists_f2.c:5760 | `#ifdef VERSION_F2_US` | File 2 US | `dist` |
| src/menus/collection/lists_f2.c:5822 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[1], D_0056C8D8, func_001C1EC0(scenario));` |
| src/menus/collection/lists_f2.c:5835 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[6], D_0056C900, get_character_first_name(` |
| src/menus/collection/lists_f2.c:5842 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[7], D_0056C930, get_character_first_name(` |
| src/menus/collection/lists_f2.c:5849 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[8], D_0056C960, get_character_first_name(` |
| src/menus/collection/lists_f2.c:5902 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[n], D_0056C9F0, a, func_00350CE0(scenario` |
| src/menus/collection/lists_f2.c:5948 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CB90, D_0056C8D8, a);` |
| src/menus/collection/lists_f2.c:6766 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define TMP_FIELD(ptr, field) tmp.field` |
| src/menus/collection/lists_f2.c:6818 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `5` |
| src/menus/collection/lists_f2.c:6835 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `17` |
| src/menus/collection/lists_f2.c:6843 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `vis` |
| src/menus/collection/lists_f2.c:6850 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `vis` |
| src/menus/collection/lists_f2.c:7092 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `y`, `w`, `i`, `tmp`, `color`, `d`, `page`, `x` and 7 more |
| src/menus/collection/lists_f2.c:7146 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `5` |
| src/menus/collection/lists_f2.c:7167 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `17` |
| src/menus/collection/lists_f2.c:7175 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `vis` |
| src/menus/collection/lists_f2.c:7182 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `vis` |
| src/menus/collection/listscreen_f2.c:73 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define PICTURE_GROUP_NAMES gPictureGroupNamesByLanguage[gOp` |
| src/menus/collection/listscreen_f2.c:420 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(buf, localize_file_name(D_0056BC40));` |
| src/menus/collection/listscreen_f2.c:1130 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `2` |
| src/menus/collection/listscreen_f2.c:1192 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `2` |
| src/menus/collection/listscreen_f2.c:1343 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `conv` |
| src/menus/collection/listscreen_f2.c:1399 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `Text_WidenToDoubleByte(text, conv);` |
| src/menus/collection/listscreen_f2.c:1989 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sprintf(buf, gShopTwoTexts, SHOP_TEXT(kShopBgmPlaying, 18)[0` |
| src/menus/collection/listscreen_f2.c:2241 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sprintf(buf, gShopTwoTexts, SHOP_TEXT(kShopPlaying, 9)[0], S` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:41 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `line`, `ty`, `dst`, `start`, `len`, `entry`, `i`, `end` and 32 more |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:50 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `chars` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:66 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `pos` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:112 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `src`, `line`, `dst`, `chars`, `pos`, `chars` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:527 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0xFF` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:635 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gListTabPlaces`, `gListTabLabelWidths` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:645 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `s`, `q`, `id`, `count`, `k`, `i`, `j`, `ys` and 1 more |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:667 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pw`, `px`, `x`, `lang`, `place` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:679 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `i`, `pw`, `px`, `count`, `s`, `k`, `lang`, `place` and 6 more |
| src/menus/inventory_map_and_files/files_and_map.c:3 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MAP_LISTS_PARTS (Scenario_HasNoMap() == 0)` |
| src/menus/inventory_map_and_files/files_and_map.c:127 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `bg`, `vtbp`, `b`, `q`, `e`, `w`, `ofs`, `h` and 12 more |
| src/menus/inventory_map_and_files/files_and_map.c:287 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataEntries`, `gMapPictureMemory` |
| src/menus/inventory_map_and_files/files_and_map.c:303 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `r` |
| src/menus/inventory_map_and_files/files_and_map.c:314 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r` |
| src/menus/inventory_map_and_files/files_and_map.c:333 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r2`, `old`, `old`, `old`, `hdr`, `file` |
| src/menus/inventory_map_and_files/files_and_map.c:381 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r2` |
| src/menus/inventory_map_and_files/files_and_map.c:434 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r2` |
| src/menus/inventory_map_and_files/files_and_map.c:696 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataEnd`, `gScreenDataFree` |
| src/menus/inventory_map_and_files/files_and_map.c:706 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataFree` |
| src/menus/inventory_map_and_files/files_and_map.c:731 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataSizes`, `gLoadTextMemory`, `D_0023BFCC`, `D_0023BFC8`, `D_0023BFC8`, `D_0023BFC8`, `D_0023BFC8` |
| src/menus/inventory_map_and_files/files_and_map.c:819 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gMenuInputPad` |
| src/menus/inventory_map_and_files/files_and_map.c:822 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `c`, `m`, `m`, `c`, `gMenuInputPad`, `held`, `held`, `repeat` and 6 more |
| src/menus/inventory_map_and_files/files_and_map.c:936 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define OPTIONS_PAGE_ALLOWED (disabled_feature_query_zero(0x` |
| src/menus/inventory_map_and_files/files_and_map_2.c:167 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `offsetY` |
| src/menus/inventory_map_and_files/files_and_map_3.c:633 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `text`, `letter`, `buttons`, `line`, `label`, `x`, `y`, `lit` and 52 more |
| src/menus/inventory_map_and_files/files_and_map_3.c:1183 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ADJUST_LIMIT 16` |
| src/menus/inventory_map_and_files/files_and_map_3.c:1547 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedFile` |
| src/menus/inventory_map_and_files/files_and_map_3.c:1586 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedFile` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:32 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `#define V200_RECORD 0x31E728` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:124 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `src0`, `src1`, `src2` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:132 | `#elif defined(VERSION_F1_US_V2_00)` | File 1 US v2.00 | `src0`, `src1`, `src2`, `src2` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:151 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `map`, `r`, `other`, `other`, `r`, `map`, `src0`, `src1` and 1 more |
| src/menus/inventory_map_and_files/files_and_map_f1.c:178 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `h`, `base` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:194 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 measure_text_width();` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:234 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (text[0] ==    ) {` |
| src/menus/inventory_map_and_files/gameplay_ui_update_dispatch_f2.c:38 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (disabled_feature_query_zero(0x54) == 0 && get_session_mo` |
| src/menus/inventory_map_and_files/item_icon_uploads.c:90 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define HAS_ROOM_MAPS (Scenario_HasNoMap() == 0)` |
| src/menus/inventory_map_and_files/item_icon_uploads.c:135 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `room` |
| src/menus/inventory_map_and_files/item_icon_uploads.c:259 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `room` |
| src/menus/inventory_map_and_files/item_menu_control.c:629 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `sel`, `p` |
| src/menus/inventory_map_and_files/item_menu_control.c:656 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gItemModelShownFlag` |
| src/menus/inventory_map_and_files/item_menu_control.c:896 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gItemModelShownFlag`, `return`, `gItemModelShownFlag` |
| src/menus/inventory_map_and_files/item_menu_control.c:970 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gItemCellA`, `unk306B` |
| src/menus/inventory_map_and_files/item_menu_fill_cells.c:23 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `p`, `i`, `cell`, `items`, `hidden`, `p`, `cell`, `hidden` and 11 more |
| src/menus/inventory_map_and_files/item_menu_fill_cells.c:35 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `more` |
| src/menus/inventory_map_and_files/item_menu_fill_cells.c:53 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `more`, `itemCount` |
| src/menus/inventory_map_and_files/item_message_files_f1.c:52 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0`, `0` |
| src/menus/inventory_map_and_files/item_message_files_f1.c:67 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `which`, `panX`, `panY` |
| src/menus/inventory_map_and_files/item_message_files_f1.c:279 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `room` |
| src/menus/inventory_map_and_files/item_notice_f1.c:211 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gItemNoticeNameFormat`, `gItemNoticeItemFormat` |
| src/menus/inventory_map_and_files/item_notice_f1.c:215 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gItemNoticeTag`, `gItemNoticeItemTag`, `gItemNoticeLineFormat` |
| src/menus/inventory_map_and_files/item_notice_f1.c:230 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `labelBuf`, `itemName`, `fitBuf`, `playerName` |
| src/menus/inventory_map_and_files/item_notice_f1.c:338 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `len`, `textX` |
| src/menus/inventory_map_and_files/item_notice_f1.c:351 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `len`, `textX` |
| src/menus/inventory_map_and_files/item_notice_f1.c:377 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `len`, `textX` |
| src/menus/inventory_map_and_files/item_notice_f1.c:390 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `len`, `textX` |
| src/menus/inventory_map_and_files/item_screen_control.c:325 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `close` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:115 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataEntries` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:138 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_00720AA4`, `D_00720AAC`, `D_00720AB0`, `D_00720AB4`, `D_00720AE4`, `aligned`, `gImagePacketBase`, `aligned` and 1 more |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:178 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `end` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:213 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0x3F` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:235 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_00720B34`, `D_00720B38`, `D_00720B3C`, `D_00720B40`, `aligned`, `D_00720B44`, `aligned`, `D_00720B48` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:273 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `end` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:303 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0x3F` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:572 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `label`, `len` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:611 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `label`, `label`, `len` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:710 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3077` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:722 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3077` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:735 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3077` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:782 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3077` |
| src/menus/inventory_map_and_files/loading_text_show_f1.c:16 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gLoadTextMemory` |
| src/menus/inventory_map_and_files/loading_text_show_f1.c:46 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `speakerGlyphs` |
| src/menus/inventory_map_and_files/loading_text_show_f1.c:75 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `expand_glyph_pictures(w->speaker, (u8 *)w->speakerGlyphs);` |
| src/menus/inventory_map_and_files/loading_text_show_f1.c:102 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `expand_glyph_pictures(w->speaker, (u8 *)w->speakerGlyphs);` |
| src/menus/inventory_map_and_files/map_doors_draw.c:75 | `#if !defined(VERSION_F2) && !defined(VERSION_F1_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00 | `continue` |
| src/menus/inventory_map_and_files/map_screen_control.c:42 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MAP_CLOSE_BUTTON 0x200` |
| src/menus/inventory_map_and_files/map_screen_draw.c:96 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MAP_NAME_WIDTH 248` |
| src/menus/inventory_map_and_files/map_screen_draw.c:137 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `legendX`, `legendW`, `word`, `wide`, `col` |
| src/menus/inventory_map_and_files/map_screen_draw.c:280 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `n` |
| src/menus/inventory_map_and_files/map_screen_draw.c:294 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `legendX`, `legendW`, `10`, `ui`, `legendX`, `col`, `legendW`, `wide` and 3 more |
| src/menus/inventory_map_and_files/menu_border_f1.c:75 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gItemUseLineFormatUs` |
| src/menus/inventory_map_and_files/menu_border_f1.c:107 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `sprintf(D_00720890, gItemUseLineFormatUs, get_inventory_acti` |
| src/menus/inventory_map_and_files/menu_draw_item_page_text_f1.c:16 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define PAL_INFO_TEXT_X 0x98` |
| src/menus/inventory_map_and_files/menu_draw_item_page_text_f1.c:137 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `if (test_same_content_inventory_pair((InvEntry *)sel, (InvEn` |
| src/menus/inventory_map_and_files/menu_draw_item_page_text_f1.c:163 | `#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)` | File 1 JP, File 2 JP, File 2 US, File 2 PAL | `set_active_font_cursor_xy(0x9A, y + 20);` |
| src/menus/inventory_map_and_files/menu_draw_item_page_text_f1.c:180 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `#endif` |
| src/menus/inventory_map_and_files/menu_draw_item_page_text_f1.c:181 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `draw_text_at_cursor(D_0070DDB8);` |
| src/menus/inventory_map_and_files/menu_draw_player_items_f1.c:18 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `i`, `o`, `p`, `light`, `e`, `s`, `color` |
| src/menus/inventory_map_and_files/menu_open_f1.c:79 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `return` |
| src/menus/inventory_map_and_files/menu_setup_and_item_actions.c:100 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `flSetRenderState(RS_TEX_FILTER, 0);` |
| src/menus/inventory_map_and_files/menu_setup_and_item_actions.c:143 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `flSetRenderState(RS_TEX_FILTER, 0x10000);` |
| src/menus/results/offline_screens_f2.c:45 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `char *localize_file_name(char *name);` |
| src/menus/results/results_f1.c:244 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `#define SHOW_PAGE(draw) register_unique_render_callback_up(d` |
| src/menus/results/results_f1.c:271 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `set_active_font_no_shadow(1);` |
| src/menus/results/results_f1.c:329 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `1800`, `seconds` |
| src/menus/results/results_f1.c:482 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `set_active_font_no_shadow(0);` |
| src/menus/results/results_f2.c:116 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `color`, `factPlace` |
| src/menus/results/results_f2.c:180 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `k`, `8`, `x`, `y`, `x`, `8`, `x0`, `y0` and 3 more |
| src/menus/results/results_f2.c:225 | `#ifndef NETFRONT_REGIONAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `w` |
| src/menus/results/results_f2.c:235 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `#define PAGE_BUTTON 0x20` |
| src/menus/results/results_f2.c:254 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `set_text_no_shadow(1);` |
| src/menus/results/results_f2.c:291 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `1800`, `seconds` |
| src/menus/results/results_f2.c:424 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Frame_RunSystemFrames(3);` |
| src/menus/results/results_f2.c:429 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/results/results_f2.c:581 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `6` |
| src/menus/results/results_f2.c:595 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p8` |
| src/menus/results/results_f2.c:610 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_active_font_cursor_xy(pos->x, pos->y);` |
| src/menus/results/results_f2.c:714 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sprintf(text, gResultsPointsFmt, gResultsPointsTotal[0], ((c` |
| src/menus/results/results_f2.c:744 | `#ifndef NETFRONT_REGIONAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `w` |
| src/menus/results/sgltext.c:30 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gOptionsLanguage`, `D_00206A50`, `p`, `SpritePairs`, `D_0072B320`, `D_0072B32C`, `D_0072B340`, `D_0072B360` |
| src/menus/results/sgltext.c:454 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `name` |
| src/menus/results/sgltext.c:465 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_0083B600, D_00206A50[gOptionsLanguage[0]]);` |
| src/menus/results/sgltext.c:476 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `func_006AF590();` |
| src/menus/results/sgltext.c:499 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text`, `n`, `notes`, `unk90` |
| src/menus/results/sgltext.c:538 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `texts` |
| src/menus/results/sgltext.c:560 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `texts` |
| src/menus/results/sgltext.c:637 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `title`, `v` |
| src/menus/results/sgltext.c:648 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `w`, `title`, `v`, `w`, `v`, `x` |
| src/menus/results/sgltext.c:724 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `qp`, `w`, `w`, `tex` |
| src/menus/title_screen/objmot_f2.c:166 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `inv` |
| src/menus/title_screen/objmot_f2.c:733 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `data` |
| src/menus/title_screen/objmot_f2.c:756 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `data` |
| src/menus/title_screen/objmot_f2.c:773 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `decode_motion_groups_20(head, o->motions[0], data, size, 0);` |
| src/menus/title_screen/objmot_f2.c:782 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0x28` |
| src/menus/title_screen/objmot_f2.c:1091 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `break` |
| src/menus/title_screen/objmot_f2.c:1099 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `failed` |
| src/menus/title_screen/objmot_f2.c:1121 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0`, `1` |
| src/menus/title_screen/objmot_f2.c:1435 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SHOWN_MOTION gCollectionWork->motion` |
| src/menus/title_screen/objmot_f2.c:1471 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `m` |
| src/menus/title_screen/own1_f2.c:34 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `unk0` |
| src/menus/title_screen/own1_f2.c:132 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SHOP_TEXT(first, n) (&gShopTextByLanguage[gOptions.l` |
| src/menus/title_screen/own1_f2.c:228 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `unregister_render_callback(draw_scrolling_menu_background);` |
| src/menus/title_screen/own1_f2.c:469 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `y0`, `x1`, `y1`, `p0`, `p1`, `p2`, `p3` |
| src/menus/title_screen/own1_f2.c:479 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `n` |
| src/menus/title_screen/own1_f2.c:486 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c`, `c`, `c`, `c` |
| src/menus/title_screen/own1_f2.c:526 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `y0`, `x1`, `y1`, `c` |
| src/menus/title_screen/own1_f2.c:536 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `n` |
| src/menus/title_screen/own1_f2.c:580 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own1_f2.c:612 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `y0`, `x1`, `y1`, `c` |
| src/menus/title_screen/own1_f2.c:619 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `n` |
| src/menus/title_screen/own1_f2.c:661 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own1_f2.c:680 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own1_f2.c:709 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `y0`, `x1`, `y1`, `c` |
| src/menus/title_screen/own1_f2.c:716 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `n` |
| src/menus/title_screen/own1_f2.c:758 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own1_f2.c:777 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own2_f2.c:82 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define PACKET_WORD(at) *p++` |
| src/menus/title_screen/own2_f2.c:93 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/own2_f2.c:128 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/own2_f2.c:145 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/own2_f2.c:176 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/own2_f2.c:180 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `p`, `right`, `8`, `p`, `p` |
| src/menus/title_screen/stubs_f2.c:67 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Frame_RunSystemFrames(3);` |
| src/menus/title_screen/title.c:18 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define SCREEN_MORE 8` |
| src/menus/title_screen/title.c:83 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define START_SOUND 0x20` |
| src/menus/title_screen/title.c:88 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define MENU_LEAVE_TIME 0x32` |
| src/menus/title_screen/title.c:134 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `void reserve_image_buffer(void);` |
| src/menus/title_screen/title.c:150 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `reserve_image_buffer();` |
| src/menus/title_screen/title.c:155 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `load_online_overlay(1);` |
| src/menus/title_screen/title.c:160 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `load_start_sound_bank();` |
| src/menus/title_screen/title.c:211 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/title_screen/title.c:428 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s`, `color`, `x` |
| src/menus/title_screen/title.c:533 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `DrawPicCentred(w->tex[gPressStartTexId[0]], &s, &gTitleSprit` |
| src/menus/title_screen/title.c:664 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `Title_CheckButtonCode(w);` |
| src/menus/title_screen/title.c:739 | `#if defined(VERSION_F2_PAL) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 PAL | `timer`, `gPictureAt50Hz` |
| src/menus/title_screen/title.c:988 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `step` |
| src/menus/title_screen/title.c:1213 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `void draw_menu_caption(void);` |
| src/menus/title_screen/title.c:1248 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `color`, `visible`, `color`, `visible`, `x` |
| src/menus/title_screen/title.c:1321 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `color`, `visible`, `color`, `visible` |
| src/menus/title_screen/title.c:1366 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `break` |
| src/menus/title_screen/title.c:1375 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `draw_menu_caption();` |
| src/menus/title_screen/title.c:1652 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `x` |
| src/menus/title_screen/title.c:1660 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `x` |
| src/menus/title_screen/title.c:1697 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `draw_menu_caption();` |
| src/menus/title_screen/title.c:1860 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gOptionsScenario`, `gSuspendedScenario` |
| src/menus/title_screen/title.c:1960 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `static void go_to_character_step(SelectWork *s);` |
| src/menus/title_screen/title.c:1970 | `#if defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `gOptionsScenario` |
| src/menus/title_screen/title.c:1978 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `files` |
| src/menus/title_screen/title.c:1986 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gOptionsScenario` |
| src/menus/title_screen/title.c:1989 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `buf`, `files`, `i` |
| src/menus/title_screen/title.c:2000 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_00556B90, *files);` |
| src/menus/title_screen/title.c:2009 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `files++;` |
| src/menus/title_screen/title.c:2195 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void PatchLoadinDNAS_Init(void);` |
| src/menus/title_screen/title.c:2223 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `buf`, `y`, `i`, `text`, `s`, `s` |
| src/menus/title_screen/title.c:2234 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `y` |
| src/menus/title_screen/title.c:2264 | `#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)` | File 1 JP, File 2 JP, File 2 US, File 2 PAL | `gHasSuspendedGame`, `resume` |
| src/menus/title_screen/title.c:2274 | `#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)` | File 1 JP, File 2 JP, File 2 US, File 2 PAL | `gHasSuspendedGame` |
| src/menus/title_screen/title.c:2285 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pal_unk8570`, `gHasSuspendedGame` |
| src/menus/title_screen/title.c:2294 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `state` |
| src/menus/title_screen/title.c:2300 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `gOptionsScenario`, `gOptionsScenario`, `gHasSuspendedGame`, `suspended`, `sel`, `state`, `sel`, `timer` and 3 more |
| src/menus/title_screen/title.c:2340 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gHasSuspendedGame`, `resume`, `suspended`, `state`, `timer`, `sel`, `sel`, `sel` and 6 more |
| src/menus/title_screen/title.c:2388 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `resume`, `suspended`, `resume`, `resume`, `suspended`, `state`, `sel`, `timer` |
| src/menus/title_screen/title.c:2410 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `y`, `text`, `i`, `5`, `0x14`, `break` |
| src/menus/title_screen/title.c:2505 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `scenario`, `file` |
| src/menus/title_screen/title.c:2585 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `suspended`, `state`, `sel`, `state`, `sel`, `timer`, `state`, `sel` and 2 more |
| src/menus/title_screen/title.c:2633 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if ((s->state > 0 && s->state < 6) \|\| s->state == 20) {` |
| src/menus/title_screen/title.c:2654 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `clear_frame_callbacks();` |
| src/menus/title_screen/title.c:2834 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad0`, `eventBits`, `pad4F0`, `file`, `pad964`, `fileBits` |
| src/menus/title_screen/title.c:3019 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `cur` |
| src/menus/title_screen/title.c:3065 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void go_to_character_step(SelectWork *s);` |
| src/menus/title_screen/title.c:3071 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void draw_scenario_step(SelectWork *s);` |
| src/menus/title_screen/title.c:3259 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `register_unique_render_callback_up(draw_scenario_step);` |
| src/menus/title_screen/title.c:3364 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_scenario_step);` |
| src/menus/title_screen/title.c:3393 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `static` |
| src/menus/title_screen/title.c:3598 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | - |
| src/menus/title_screen/title.c:3600 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `t`, `tmp`, `buf`, `e`, `lines`, `file`, `s`, `i` and 2 more |
| src/menus/title_screen/title.c:3681 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `itemCount`, `break`, `return` |
| src/menus/title_screen/title.c:3708 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `i`, `itemCount`, `break`, `return` |
| src/menus/title_screen/title.c:3755 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `lines`, `NULL` |
| src/menus/title_screen/title.c:3764 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `func_1B5090(gDebugStartRooms[s->file[s->cur]]);` |
| src/menus/title_screen/title.c:3786 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/title.c:3821 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `p`, `c`, `p`, `p`, `p`, `p` |
| src/menus/title_screen/title.c:3902 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `sp`, `v0p`, `r`, `tri`, `tex`, `yp`, `cp` and 67 more |
| src/menus/title_screen/title.c:4167 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void draw_character_step(TitleWork *w, SelectWork *s);` |
| src/menus/title_screen/title.c:4435 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `last`, `e`, `n` |
| src/menus/title_screen/title.c:4579 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_difficulty_step);` |
| src/menus/title_screen/title.c:4674 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `n` |
| src/menus/title_screen/title.c:4732 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `e`, `128`, `visible`, `break`, `visible`, `break` |
| src/menus/title_screen/title.c:4780 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `e`, `128`, `visible`, `break`, `visible`, `break` |
| src/menus/title_screen/title.c:4809 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_character_step);` |
| src/menus/title_screen/title.c:4845 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `e`, `128`, `visible`, `break`, `visible`, `break`, `break` |
| src/menus/title_screen/title.c:5003 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `j`, `x`, `buf`, `e`, `size`, `many`, `n`, `i` and 8 more |
| src/menus/title_screen/title.c:5075 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `itemCount`, `break` |
| src/menus/title_screen/title.c:5099 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `i`, `itemCount`, `break` |
| src/menus/title_screen/title.c:5138 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `i`, `8`, `many`, `break`, `many` |
| src/menus/title_screen/title.c:5167 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if ((s->cancelled != 1 && s->sel >= 3) \|\| s->state != 9) {` |
| src/menus/title_screen/title.c:5232 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/title_screen/title.c:5306 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void draw_partner_step(TitleWork *w, SelectWork *s);` |
| src/menus/title_screen/title.c:5538 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_character_step);` |
| src/menus/title_screen/title.c:5621 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `static` |
| src/menus/title_screen/title.c:5631 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void draw_difficulty_step(TitleWork *w, SelectWork *s);` |
| src/menus/title_screen/title.c:5747 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_partner_step);` |
| src/menus/title_screen/title.c:5862 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_difficulty_step);` |
| src/menus/title_screen/title.c:5866 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (w->rowSel == 2 && w->rows == 3 && (*(u8 *)D_00301D83 & 8` |
| src/menus/title_screen/title.c:5934 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `x`, `i`, `an`, `e`, `text`, `s`, `w`, `len` and 6 more |
| src/menus/title_screen/title.c:5957 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `e`, `color`, `bw`, `len`, `page`, `tmp`, `i`, `x` and 1 more |
| src/menus/title_screen/title.c:6059 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text`, `len`, `x`, `len`, `x` |
| src/menus/title_screen/title.c:6093 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s`, `w` |
| src/menus/title_screen/title.c:6121 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `names` |
| src/menus/title_screen/title.c:6199 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `names` |
| src/menus/title_screen/title.c:6208 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `len` |
| src/menus/title_screen/title.c:6218 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `func_1B5090(names[i]);` |
| src/menus/title_screen/title.c:6241 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Font_FreeSecond();` |
| src/menus/title_screen/title.c:6244 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `D_003065C2`, `D_0023BB98` |
| src/menus/title_screen/title.c:6265 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ADJUST_MAX 16` |
| src/menus/title_screen/title.c:6283 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `memcpy(gSavedOptions, (u8 *)D_0023BE40 + 0xC, 9);` |
| src/menus/title_screen/title.c:6286 | `#elif defined(VERSION_F1_US_V2_00)` | File 1 US v2.00 | `memcpy(gSavedOptions, (u8 *)D_0023BE40 + 0xC, 8);` |
| src/menus/title_screen/title.c:6654 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `language` |
| src/menus/title_screen/title.c:6694 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `language` |
| src/menus/title_screen/title.c:6746 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `load_font_and_start_text_list(1);` |
| src/menus/title_screen/title.c:6819 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `n`, `half` |
| src/menus/title_screen/title.c:7147 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `q`, `id`, `tex`, `i`, `u`, `j`, `x`, `y` and 3 more |
| src/menus/title_screen/title_f2.c:78 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `clear_frame_callbacks();` |
| src/offline_mode/single.c:430 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/offline_mode/single.c:447 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `type`, `len`, `i`, `0` |
| src/offline_mode/single.c:975 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `rb`, `rb`, `rb`, `rb` |
| src/offline_mode/single.c:1542 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad` |
| src/offline_mode/single.c:1637 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p++;` |
| src/online/connection/ave_rpc_bind.c:47 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `int Ave_SifCallRpc(int cmd, void *send, int ssize, void *rec` |
| src/online/connection/ave_rpc_receive.c:13 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `r`, `p`, `n`, `l`, `l`, `0`, `len`, `l` and 8 more |
| src/online/connection/ave_rpc_semaphore.c:33 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `r`, `sock`, `r`, `r` |
| src/online/connection/ave_tcp_send.c:15 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `r`, `p`, `n`, `wait`, `p`, `r`, `sock`, `n` and 11 more |
| src/online/connection/ave_wrap.c:42 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `callResult`, `callResult`, `callResult`, `callResult`, `callResult`, `callResult`, `payload`, `callResult` and 119 more |
| src/online/connection/ave_wrap_results.c:20 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `callResult`, `out`, `callResult`, `callResult`, `callResult`, `out`, `callResult`, `callResult` and 41 more |
| src/online/connection/cpinet_dns_ticket.c:22 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `case AVE_ERR_RPC:` |
| src/online/connection/cpinet_dns_ticket.c:41 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `case AVE_ERR_RPC:` |
| src/online/connection/cpinet_tcp_and_ppp.c:15 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `r`, `Initialized_flags`, `Inet_interface_status`, `r` |
| src/online/connection/net_if.c:76 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `result`, `1`, `buf`, `0` |
| src/online/connection/net_interface_ave.c:104 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define NET_IF_ERR_NO_LINK 3` |
| src/online/connection/net_interface_ave.c:121 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `linked` |
| src/online/connection/net_interface_ave.c:141 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Inet_interface_problem_status`, `break`, `Inet_interface_problem_status`, `break` |
| src/online/connection/net_interface_ave.c:218 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `case AVE_ERR_RPC:` |
| src/online/connection/net_interface_ave.c:240 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `case AVE_ERR_RPC:` |
| src/online/connection/net_interface_ave.c:264 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `result`, `break` |
| src/online/connection/net_interface_ave.c:310 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `chats`, `chats`, `0` |
| src/online/connection/net_interface_ave.c:487 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `result`, `Inet_device_change_flag`, `Inet_device_change_num`, `result`, `deviceId`, `result` |
| src/online/connection/netppp.c:12 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `dialType`, `lineMode`, `v`, `dialType`, `break`, `dialType`, `break`, `lineMode` and 9 more |
| src/online/game_session/aq09.c:115 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gRandomByte`, `gRandomSeed`, `unkC5` |
| src/online/game_session/aq_leaf.c:50 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `s8 get_language_byte(u16 id);` |
| src/online/game_session/aq_leaf.c:130 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `e` |
| src/online/game_session/aq_leaf.c:424 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `n += get_language_byte(*(u16 *)(e + 4));` |
| src/online/game_session/aq_leaf.c:923 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `1` |
| src/online/game_session/aq_msg.c:341 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q` |
| src/online/game_session/aq_msg.c:351 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `m`, `m`, `q`, `i`, `0` |
| src/online/game_session/aq_msg.c:420 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `b`, `b`, `b`, `b` |
| src/online/game_session/aq_msg.c:750 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gSessionEndKind` |
| src/online/game_session/aq_msg.c:769 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gSessionEndKind` |
| src/online/game_session/aq_msg.c:786 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ip`, `ip`, `ip`, `ip` |
| src/online/game_session/aq_msg.c:1040 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gSessionEndKind`, `gSessionEndKind` |
| src/online/game_session/aq_msg.c:1312 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk_0x3C`, `unk_0x1C`, `j`, `4`, `unk_0x0`, `unk_0x8` |
| src/online/game_session/aq_msg.c:1453 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Result_FormatRecordLines(p, first, second, third);` |
| src/online/game_session/lb_by89_f1.c:20 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `memset(&lbShop, 0, 0xB0);` |
| src/online/game_session/own1_f2.c:56 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `gMatchClearedRoom` |
| src/online/lobby/accounts_and_records/account_screens.c:528 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `D_008B90A3`, `unk450`, `wait` |
| src/online/lobby/accounts_and_records/online_results_and_rankings_short.c:320 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `ListRefresh_Start(gNetFront, 1);` |
| src/online/lobby/accounts_and_records/online_results_and_rankings_short.c:789 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define SHOWN_NAME handle` |
| src/online/lobby/accounts_and_records/online_results_and_rankings_short.c:1148 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `num` |
| src/online/lobby/accounts_and_records/online_results_and_rankings_short.c:1330 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `ListRefresh_Stop(w);` |
| src/online/lobby/chat/pl78.c:32 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `unk2`, `label` |
| src/online/lobby/friends_and_mail/friend_list_screens.c:338 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `sprintf(buf, D_005FA808, line[0].text, (s8)D_0062EB05[0], (s` |
| src/online/lobby/friends_and_mail/friend_list_screens_f1.c:48 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `k`, `sel` |
| src/online/lobby/friends_and_mail/friend_list_screens_f1.c:186 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `draw_lobby_text(D_005E9C00[1][0], D_005E9C00[1][1] + 2, 0, (` |
| src/online/lobby/friends_and_mail/friend_list_screens_f1.c:251 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `y` |
| src/online/lobby/friends_and_mail/friend_timers_f2.c:37 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `memcpy(&gFriendTimers[i], ((NetF2Friend *)tmp_friend_data)[i` |
| src/online/lobby/friends_and_mail/member_list.c:68 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define CHAT_KEY(i) log->name[i]` |
| src/online/lobby/friends_and_mail/member_list.c:226 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `handle`, `m`, `added` |
| src/online/lobby/friends_and_mail/member_lookup_screens_f1.c:96 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `screen`, `step`, `sub`, `break` |
| src/online/lobby/friends_and_mail/member_lookup_screens_f1.c:482 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `wait` |
| src/online/lobby/friends_and_mail/message_dialogs_f2.c:139 | `#if !defined(NETFRONT_REGIONAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `cursor_nav_byte(d->unkE, 1, 3);` |
| src/online/lobby/friends_and_mail/player_list_f2.c:26 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `name`, `id` |
| src/online/lobby/friends_and_mail/player_list_f2.c:67 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `id` |
| src/online/lobby/friends_and_mail/player_list_f2.c:82 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `id` |
| src/online/lobby/friends_and_mail/player_list_f2.c:389 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `ui_draw_set_color(0x10);` |
| src/online/lobby/friends_and_mail/player_list_f2.c:426 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `memset(e->name, 0, 0x14);` |
| src/online/lobby/friends_and_mail/write_mail_f2.c:354 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `SoftKeyboard_set(1, 0, 0xF, to->name);` |
| src/online/lobby/friends_and_mail/write_mail_f2.c:368 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `state`, `step` |
| src/online/lobby/japanese_typing/kana_conversion.c:28 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `comkan_init();` |
| src/online/lobby/japanese_typing/kanji_candidates.c:145 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `return` |
| src/online/lobby/keyboard/f_hk.c:227 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `n` |
| src/online/lobby/keyboard/f_sk.c:427 | `#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `comkan_init();` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:368 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `lpSKey->textPos++;` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:426 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `lpSKey->textPos--;` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:824 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `first` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:843 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `strlen(shown);` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:873 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `off`, `shown` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:900 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `off`, `shown` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:918 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `off`, `shown` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:1138 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `return` |
| src/online/lobby/keyboard/palettes_and_boards.c:183 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `break` |
| src/online/lobby/keyboard/palettes_and_boards.c:322 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `s`, `n` |
| src/online/lobby/keyboard/palettes_and_boards.c:331 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `t`, `t`, `textPos` |
| src/online/lobby/keyboard/palettes_and_boards.c:484 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `layout` |
| src/online/lobby/keyboard/palettes_and_boards.c:537 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `r`, `r`, `r`, `r`, `r`, `r`, `break`, `r` and 2 more |
| src/online/lobby/keyboard/usb_keys.c:207 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `if (lpSKey->converting == 0) {` |
| src/online/lobby/keyboard/usb_keys.c:231 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `if (lpSKey->converting == 0) {` |
| src/online/lobby/menus/character_select_f1.c:470 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `subSel` |
| src/online/lobby/menus/character_select_f1.c:479 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `subSel` |
| src/online/lobby/menus/character_select_f1.c:483 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `subSel` |
| src/online/lobby/menus/end_of_netwk_short.c:39 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `int UsLobby_CloseRoom(int property, void (*cb)());` |
| src/online/lobby/menus/end_of_netwk_short.c:94 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `UsLobby_CloseRoom(0, 0);` |
| src/online/lobby/menus/end_of_netwk_short.c:111 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `clear_overlay_callback_pool();` |
| src/online/lobby/menus/end_of_netwk_short.c:247 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `name`, `pass`, `pick`, `NetRoomMakeUsF1` |
| src/online/lobby/menus/end_of_netwk_short.c:337 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `unkD0` |
| src/online/lobby/menus/end_of_netwk_short.c:656 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define PLAZA_SUB res.unk1[0]` |
| src/online/lobby/menus/end_of_netwk_short.c:724 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define ROOMS_SUB res.unk1[0]` |
| src/online/lobby/menus/end_of_netwk_short.c:749 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `counts` |
| src/online/lobby/menus/end_of_netwk_short.c:754 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `Lobby_ReadRoomJoinedUsers(i + 1, counts);` |
| src/online/lobby/menus/end_of_netwk_short.c:760 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `Lobby_ReadRoomJoinedUsers(i + 1, counts);` |
| src/online/lobby/menus/end_of_netwk_short.c:905 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (gNetFront[0] != 6 && gNetFront[0] == 0xD) {` |
| src/online/lobby/menus/end_of_netwk_short.c:925 | `#if !defined(VERSION_F2) \|\| !defined(NETFRONT_REGIONAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `n`, `n`, `unk0` |
| src/online/lobby/menus/end_of_netwk_short.c:938 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetFrontStep3[0]++;` |
| src/online/lobby/menus/end_of_netwk_short.c:958 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `num` |
| src/online/lobby/menus/end_of_netwk_short.c:1417 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `key` |
| src/online/lobby/menus/end_of_netwk_short.c:1426 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `FriendList_CountName(tmp_friend_data, key);` |
| src/online/lobby/menus/end_of_netwk_short.c:1451 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `key` |
| src/online/lobby/menus/end_of_netwk_short.c:1459 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `FriendList_CountName(tmp_friend_data, key);` |
| src/online/lobby/menus/end_of_netwk_short.c:1475 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define OWN_MATCH_IDENTITY gOwnMatchIdentity` |
| src/online/lobby/menus/end_of_netwk_short.c:1674 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `w` |
| src/online/lobby/menus/end_of_netwk_small.c:97 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step2`, `step`, `unk970`, `step3` |
| src/online/lobby/menus/front_end_setup_f2.c:115 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `{ void FrontTexts_Setup(void); FrontTexts_Setup(); }` |
| src/online/lobby/menus/front_end_setup_f2.c:141 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `{ void FrontTexts_Setup(void); FrontTexts_Setup(); }` |
| src/online/lobby/menus/front_end_setup_f2.c:162 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `gLobbyScreen`, `gLobbyScreenStep` |
| src/online/lobby/menus/front_end_setup_f2.c:204 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `void Lobby_RunFrontEnd(void) {` |
| src/online/lobby/menus/front_end_setup_f2.c:286 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `{ void Font_FreeSecond(void); Font_FreeSecond(); }` |
| src/online/lobby/menus/menu_page_lines.c:45 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `case 13:` |
| src/online/lobby/menus/online_front_end_short.c:25 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void load_big_font(void);` |
| src/online/lobby/menus/online_front_end_short.c:39 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `load_big_font();` |
| src/online/lobby/menus/online_front_end_short.c:69 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `load_big_font();` |
| src/online/lobby/menus/online_front_end_small.c:135 | `#if (defined(NETFRONT_REGIONAL) && defined(VERSION_F2)) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `head`, `h`, `rest`, `ChatBin` |
| src/online/lobby/menus/online_front_end_small.c:159 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_008A6550`, `gUsWrongVersionCode`, `D_us_008A6550`, `gUsWrongVersionCode` |
| src/online/lobby/menus/online_front_end_small.c:262 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetFront`, `gNetFront` |
| src/online/lobby/menus/online_front_end_small.c:629 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `ConnEnded_Open(4);` |
| src/online/lobby/menus/online_front_end_small.c:916 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `set_active_font_render_flag(1);` |
| src/online/lobby/menus/online_front_end_small.c:1062 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 2:` |
| src/online/lobby/menus/online_front_end_small.c:1310 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `step2` |
| src/online/lobby/menus/online_front_end_small.c:1314 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `Movie_EndAndLoadFont();` |
| src/online/lobby/menus/online_front_end_small.c:1324 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step2`, `countdown` |
| src/online/lobby/menus/online_front_end_small.c:1340 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (--w->countdown < 0)` |
| src/online/lobby/menus/online_front_end_small.c:2041 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gUsWrongVersion`, `gUsWrongVersionTries` |
| src/online/lobby/menus/online_front_end_small.c:2081 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (gUsWrongVersion != 0) {` |
| src/online/lobby/menus/online_front_end_small.c:3083 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `case 0x35:` |
| src/online/lobby/menus/online_front_end_small.c:5415 | `#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `unk_0xA87C` |
| src/online/lobby/menus/online_front_end_small.c:5513 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `Lb_mix_init_member();` |
| src/online/lobby/menus/online_front_end_small.c:6900 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `strcpy((char *)e + 0x14, u.id);` |
| src/online/lobby/menus/online_front_end_small.c:7088 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `pad8C`, `mostQueued`, `sessionPeaks`, `pad94` |
| src/online/lobby/menus/online_front_end_small.c:7121 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gMostQueued`, `gSessionPeaks`, `gOwnMatchIdentity` |
| src/online/lobby/menus/online_front_end_small.c:7139 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `id`, `handle` |
| src/online/lobby/menus/online_front_end_small.c:7167 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `mostQueued`, `sessionPeaks` |
| src/online/lobby/menus/online_front_end_small.c:7176 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (handle[0] != 0 && strcmp(handle, gOwnMatchIdentity) != 0` |
| src/online/lobby/menus/online_front_end_small.c:8990 | `#if !defined(NETFRONT_REGIONAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `break` |
| src/online/lobby/menus/online_front_end_small.c:9051 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `break` |
| src/online/lobby/menus/screen_widgets_f2.c:94 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `f2_D_006354A0` |
| src/online/lobby/network_settings/network_front_end.c:357 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetFrontPadHeld` |
| src/online/lobby/network_settings/network_front_end.c:392 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetCommonStep` |
| src/online/lobby/network_settings/network_front_end.c:408 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `result`, `break`, `result`, `break` |
| src/online/lobby/network_settings/network_front_end.c:436 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `begin_immediate_text_list();` |
| src/online/lobby/network_settings/network_front_end.c:443 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#undef gMenuPadHeld` |
| src/online/lobby/network_settings/network_front_end.c:477 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `begin_immediate_text_list();` |
| src/online/lobby/network_settings/network_front_end.c:855 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (rescache_lookup_current(id) == 0) {` |
| src/online/lobby/network_settings/network_front_end.c:905 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void release_big_font(void);` |
| src/online/lobby/network_settings/network_front_end.c:936 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `release_big_font();` |
| src/online/lobby/network_settings/network_save_dialog.c:222 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case -251:` |
| src/online/lobby/network_settings/network_screens.c:585 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (net_common_w.cursor != 2) {` |
| src/online/lobby/network_settings/network_screens.c:716 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `memcpy(keep_mmbb_id, settings + 0xAF0, 0xB);` |
| src/online/lobby/network_settings/network_screens.c:743 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `memcpy(settings + 0xAF0, keep_mmbb_id, 0x10);` |
| src/online/lobby/network_settings/network_screens.c:2154 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `pressed2` |
| src/online/lobby/network_settings/network_screens.c:2506 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `case 0x99:` |
| src/online/lobby/network_settings/network_screens.c:2509 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 0x9A: case 0x9B: case 0x9C: case 0xA1: case 0xA2: case ` |
| src/online/lobby/network_settings/network_screens.c:2522 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 0x9D: case 0x9E: case 0x9F: case 0xA0:` |
| src/online/lobby/network_settings/network_screens.c:2554 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `case 14:` |
| src/online/lobby/network_settings/network_screens.c:2576 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 PAL | `case 13:` |
| src/online/lobby/network_settings/network_screens.c:2596 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `case 15:` |
| src/online/lobby/network_settings/network_screens.c:2623 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 12:` |
| src/online/lobby/network_settings/network_screens.c:2630 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `case 12:` |
| src/online/lobby/network_settings/network_screens.c:2701 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `s32 SoftKeyboard_alive_check(void);` |
| src/online/lobby/network_settings/network_screens.c:2745 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (NET_WORK.parts & 0x8000000) {` |
| src/online/lobby/network_settings/network_screens.c:2794 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (NET_WORK.parts & 0x10000000) {` |
| src/online/lobby/network_settings/network_screens.c:2855 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (SoftKeyboard_alive_check() != 0) {` |
| src/online/lobby/network_settings/network_screens_start_and_close_f1.c:63 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gUsWrongVersionTries` |
| src/online/lobby/network_settings/network_screens_start_and_close_f1.c:104 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gUsWrongVersionTries` |
| src/online/lobby/network_settings/saved_settings_block.c:66 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_00323AF7` |
| src/online/lobby/network_settings/saved_settings_block.c:93 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_00323AF7` |
| src/online/lobby/network_settings/settings_drawing.c:546 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `Yn_CopyForPrint(name, (u8 *)found, 0x2C);` |
| src/online/lobby/network_settings/settings_drawing.c:776 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `Yn_CopyForPrint(text, src, len);` |
| src/online/lobby/network_settings/settings_drawing.c:1342 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `to_half_width(*(u8 **)((u8 *)gNetSettingsWork + 0x54), (u8 *` |
| src/online/lobby/network_settings/settings_files.c:315 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_00625E70`, `D_us_00625E80` |
| src/online/lobby/network_settings/settings_files.c:338 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `kind`, `kind` |
| src/online/lobby/network_settings/settings_files.c:681 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `2` |
| src/online/lobby/network_settings/settings_list.c:327 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `if (W->unk27 >= 4) {` |
| src/online/lobby/rooms_and_floors/connection_lost_steps.c:45 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 8:` |
| src/online/lobby/rooms_and_floors/connection_lost_steps.c:71 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 8:` |
| src/online/lobby/rooms_and_floors/connection_lost_steps.c:458 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `case 6:` |
| src/online/lobby/rooms_and_floors/connection_lost_steps.c:465 | `#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `leaveStep`, `break` |
| src/online/lobby/rooms_and_floors/game_start.c:325 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `step2` |
| src/online/lobby/rooms_and_floors/game_start.c:353 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `func_00821B50(0);` |
| src/online/lobby/rooms_and_floors/game_start.c:412 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `step2` |
| src/online/lobby/rooms_and_floors/game_start.c:437 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `func_00821B50(0);` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:753 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (l->picked.handle[0] == 0) {` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:957 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `strcpy(p->name + 0x10, l->rec[l->cur].id);` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:1296 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `o` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:1305 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `o` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:1958 | `#if !(defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL))` | File 1 JP, File 1 PAL, File 2 JP | `ui_draw_set_color(0x10);` |
| src/online/lobby/rooms_and_floors/joined_room_screens_f1.c:209 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define SHOWN_NAME handle` |
| src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c:84 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `{` |
| src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c:105 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `ListRefresh_Start(w, 0);` |
| src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c:278 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `ListRefresh_Start(gNetFront, 1);` |
| src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c:475 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `unk4AF`, `unk998`, `unk1045` |
| src/online/lobby/rooms_and_floors/plaza_menu_f2.c:52 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `break`, `break`, `break`, `break` |
| src/online/lobby/rooms_and_floors/plaza_menu_f2.c:170 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `sprintf(buf, f2_D_005F8DF8, l[0].text, counts[0], l[1].text,` |
| src/online/lobby/rooms_and_floors/plaza_table_f2.c:27 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `unk1C`, `name` |
| src/online/lobby/rooms_and_floors/room_header_f2.c:59 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `sprintf(buf, f2_D_005F1360, *D_005DCEE0[0], D_0062E6D5[0]);` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:173 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `break` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:230 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `w->step++;` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:443 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `s32 Chat_CanSend_RoomSearch(char *);` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:508 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#undef Chat_CanSend` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:541 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `unkD0`, `unkD2` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:589 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `name`, `pass`, `pick`, `make` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:612 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `unkD0`, `unkD2` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:618 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step3`, `awaitedRequest`, `attr`, `20`, `break`, `step3`, `awaitedRequest`, `i` and 3 more |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1127 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `case -1:` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1133 | `#if defined(VERSION_F1) && !defined(VERSION_F1_US)` | File 1 JP, File 1 PAL | `case -1:` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1237 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `unkD0`, `unkD2` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1332 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `unkD0`, `unkD2` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1797 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `alloc_room_browser_rows();` |
| src/online/lobby/rooms_and_floors/room_list_and_entry_widgets.c:318 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define BROWSE_SUB res.unk1[0]` |
| src/online/lobby/rooms_and_floors/room_list_and_entry_widgets.c:362 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetFrontAwaitedRequest` |
| src/online/lobby/rooms_and_floors/room_make_and_enter_f2.c:93 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `UsLobby_CloseRoom(0, 0);` |
| src/online/lobby/rooms_and_floors/room_page_f2.c:272 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `strcpy((char *)row + 0x14, slot->rec[0].id);` |
| src/online/lobby/rooms_and_floors/room_steps_f2.c:26 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `void Lobby_AskRoomTimeLeft(s32, void *);` |
| src/online/lobby/rooms_and_floors/room_steps_f2.c:320 | `#if !defined(NETFRONT_REGIONAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `func_005D2B90();` |
| src/online/lobby/rooms_and_floors/room_steps_f2.c:410 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `D_0062E682`, `gRoomMembers`, `gRoomRestTime`, `D_0062E76C`, `D_0062E770`, `D_0062E767`, `n` |
| src/online/lobby/talking_to_the_server/automatic_room_choice.c:32 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `ListRefresh_Take(w, 1);` |
| src/online/lobby/talking_to_the_server/cnf_work_f2.c:388 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `D_us_006E9458`, `D_us_006E9458` |
| src/online/lobby/talking_to_the_server/cnlbs.c:352 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `0` |
| src/online/lobby/talking_to_the_server/cnlbs.c:2161 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `buf`, `id`, `id`, `8` |
| src/online/lobby/talking_to_the_server/cnlbs.c:2239 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `buf`, `id`, `id`, `8` |
| src/online/lobby/talking_to_the_server/cnlbs.c:2302 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `buf`, `id`, `id`, `8` |
| src/online/lobby/talking_to_the_server/cnlbsg.c:362 | `#if defined(VERSION_F1_US) \|\| defined(CNET_WEST_F2)` | File 1 JP?, File 1 US v1.01, File 1 US v2.00, File 1 PAL?, File 2 JP?, File 2 US?, File 2 PAL? | `res`, `slot`, `128`, `state`, `x19`, `rcmd`, `slot`, `state` and 3 more |
| src/online/lobby/talking_to_the_server/lobby_events_f1.c:169 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `x` |
| src/online/lobby/talking_to_the_server/lobby_events_f1.c:175 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `0xC` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:64 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `mode`, `name`, `return`, `i`, `4`, `show`, `return`, `members` and 3 more |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:161 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `host` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:169 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `d` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:175 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `d`, `host` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:201 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `D_us_0063BFF0`, `gNetFront`, `return` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:227 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `name` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:242 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `strncpy(name, r->name, 0x10);` |
| src/online/lobby/talking_to_the_server/lobby_net.c:61 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `((void (*)(NetMsg *, NetMsg *))gNetHandlers[(u16)route])(&ms` |
| src/online/lobby/talking_to_the_server/net_downloads.c:126 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `x21` |
| src/online/lobby/web_pages/browser_steps/changing_step.c:91 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void load_online_overlay(s32 which);` |
| src/online/lobby/web_pages/browser_steps/changing_step.c:112 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `break`, `break` |
| src/online/lobby/web_pages/browser_steps/leaving.c:102 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/browser_steps/page_steps.c:126 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `strncpy((char *)gBrowserState->loginId, gDefaultLoginId, 0x1` |
| src/online/lobby/web_pages/browser_steps/starting.c:26 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `us_D_002B8480` |
| src/online/lobby/web_pages/browser_steps/starting.c:65 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `us_D_002B8480` |
| src/online/lobby/web_pages/browser_steps/watching_the_connection.c:44 | `#if defined(VERSION_F2) && !defined(NETFRONT_REGIONAL)` | File 2 JP | `f2_D_0024B324` |
| src/online/lobby/web_pages/dialogs/dialog_steps.c:142 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/dialogs/dialog_steps.c:174 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/dialogs/dialog_steps.c:205 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/dialogs/opening_and_running.c:60 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `D_us_008A6950`, `return`, `menuReached` |
| src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c:310 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `SoftKeyboard_pos_set(66.0f, 0x12C);` |
| src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c:324 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `D_us_00300880`, `r` |
| src/online/lobby/web_pages/input_and_focus/back_forward_and_reload.c:376 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `return`, `break`, `return`, `url`, `dlgMenuState`, `dlgMode`, `listCount` |
| src/online/lobby/web_pages/input_and_focus/links_and_forms.c:473 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/input_and_focus/links_and_forms.c:692 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/input_and_focus/list_cursor_and_entries.c:37 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `cur`, `base`, `pad` |
| src/online/lobby/web_pages/loading_and_cache/setting_up_the_lists.c:11 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_0067C230` |
| src/online/lobby/web_pages/loading_and_cache/setting_up_the_lists.c:68 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_0067C230` |
| src/online/lobby/web_pages/page_layout/inputs_and_lists.c:64 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `break` |
| src/online/lobby/web_pages/reading_html/entities_in_text.c:11 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define ENTITY_COUNT 9` |
| src/online/lobby/web_pages/reading_html/entities_in_text.c:20 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `,       ,        ,       ,` |
| src/online/secure_web/cp_http.c:50 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gHttpLanguageHeader`, `gHttpLanguages`, `gHttpAcceptLanguage`, `gAppLanguage` |
| src/online/secure_web/cp_http.c:183 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gHttpLanguageHeader` |
| src/online/secure_web/cp_http.c:301 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (gHttpLanguageHeader != 0) {` |
| src/online/secure_web/cp_http.c:310 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gHttpLanguageHeader` |
| src/online/secure_web/cp_http.c:447 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (gHttpLanguageHeader != 0) {` |
| src/online/secure_web/cp_http.c:456 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gHttpLanguageHeader` |
| src/online/secure_web/cp_http.c:502 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `strncpy(path, http->url + 7, 0xFF);` |
| src/online/secure_web/cp_http.c:521 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `if (!is_sjis(http, http->buf, size)) {` |
| src/online/secure_web/cp_http.c:553 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `if (!is_sjis(http, http->buf, size)) {` |
| src/online/secure_web/cp_http.c:950 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `return`, `return` |
| src/online/secure_web/lb_dr2.c:60 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `if (is_sjis(http, http->buf, size) == 0) {` |

## Functions and tables for some regions only

- `File 1 JP/US only.` (4): `D_00824640` (src/online/game_session/aq_leaf.c:42), `moji_tbl_kata_h` (src/online/lobby/keyboard/f_sk_p.c:214), `moji_tbl_abn_h` (src/online/lobby/keyboard/f_sk_p.c:374), `moji_tbl_abn_sh` (src/online/lobby/keyboard/f_sk_p.c:492)

Made by `tools/versions.py`.
