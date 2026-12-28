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
| `BOTH GAMES` | 3,225 |
| `FILE 1 JP/US + FILE 2 ONLY` | 1,630 |
| `FILE 1 JP/US ONLY` | 79 |
| `FILE 1 ONLY` | 786 |
| `FILE 2 ONLY` | 1,773 |

## Code that differs by region

Each `#if` in the games' own code that asks about one release (not only about File 1 or File 2), the releases it holds for, and the names it declares (struct fields, data, prototypes) or else its first line. For an `#elif`, the releases its own test holds for. A release with `?` depends on a name no release defines, such as `PAL_ENEMY_VER`.

| Where | Asks | Holds for | Inside |
|---|---|---|---|
| include/alpha_hunter_actions.h:54 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad550` |
| include/aq_shop.h:6 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define MATCH_NAME_LEN 16` |
| include/character.h:33 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define PAL_CHARACTER` |
| include/character.h:238 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Character, 0x10F0);` |
| include/drawlist.h:26 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `start` |
| include/enemy.h:226 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `unk_B1C` |
| include/enemy.h:573 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkD7E` |
| include/enemy.h:592 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Enemy, 0xDB0);` |
| include/game_enemies_leechman_types.h:12 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/game_phase_run_ending_f1.h:42 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `s32 count_pending_send_bytes(void);` |
| include/game_phase_run_ending_f1.h:46 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `void prepare_captions(void);` |
| include/giant_spider.h:15 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/loading_text_show_f1.h:15 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gLoadTextMemory` |
| include/map_floor_draw.h:15 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `gMapFile` |
| include/map_floor_draw.h:26 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define MAP_FILE_AT(at) ((at) + gMapFile[0])` |
| include/menu_open_f1.h:48 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 scenario_silences_map_close(void);` |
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
| include/menus_title_screen_types.h:202 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pal_unk8570` |
| include/menus_title_screen_types.h:227 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `language`, `unk15` |
| include/message_cue.h:136 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `palB38` |
| include/message_cue.h:168 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `padBB6` |
| include/netwk_f2.h:19 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `#define NETF2_TARGET_KEY(t) ((t).name)` |
| include/netwk_f2.h:138 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `unk13F4w` |
| include/netwk_f2.h:144 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `unk146C`, `mini`, `unk1F24` |
| include/netwk_front.h:240 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `unkD0`, `unkD2` |
| include/netwk_front.h:322 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `us8` |
| include/netwk_front.h:326 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define NET_RES_T NetResult *` |
| include/netwk_front.h:351 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `void ListRefresh_Tick(void *w);` |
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
| include/npc.h:129 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Npc, 0x1180);` |
| include/online_lobby_menus_decls.h:27 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `void Lobby_RunFrontEnd(void);` |
| include/options.h:107 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `unkB8`, `unkC9`, `unkCA`, `unkCE`, `unkCF`, `unkD0`, `setupState`, `setupStep` and 5 more |
| include/options.h:121 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fontBlock`, `unkF4` |
| include/options.h:125 | `#elif defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `unkB8`, `unkCE`, `unkCF` |
| include/options.h:129 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkD0`, `setupState`, `setupStep`, `setupPage`, `setupLine`, `setupTimer` |
| include/paired_grab_f1.h:66 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `padToPartner` |
| include/person_fields.h:3 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `unk_B1C_2`, `unkB1D`, `pad_grab_pal`, `unkB24`, `holder`, `unk_B40` |
| include/person_fields.h:117 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkBE4` |
| include/rusted_rods.h:20 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad44` |
| include/script_args.h:9 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SCR_NEXT(p, n) (*(p)++)` |
| include/severed_arms.h:10 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/ver.h:9 | `#elif defined(VERSION_F1_PAL) && defined(PAL_ENEMY_VER)` | File 1 PAL? | `#define VER(f1, f2) ((f1) > 0xB1C && (f1) < 0xD90 ? (f1) + 0` |
| include/ver.h:19 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ENM(o) ((o) > 0xB1C && (o) < 0xD90 ? (o) + 0x18 : (o` |
| include/ver.h:32 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define ENEMY_SIZE 0xDB0` |
| include/ver.h:39 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ERROR_PICTURE 0x2600` |
| include/ver.h:55 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define CHR(o) ((o) <= 0xB1C ? (o) : (o) < 0xBE8 ? (o) + 0x1` |
| include/ver.h:63 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define WORK(o) ((o) + 0x100000)` |
| include/ver.h:70 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define NPC_SIZE 0x1180` |
| include/ver.h:77 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `#define CHARACTER_SIZE 0x10F0` |
| src/engine/controllers_and_keyboard/ctrl.c:175 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `left` |
| src/engine/controllers_and_keyboard/ctrl.c:189 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `apply_stick_dead_zone(i, 1, &sticks[1]);` |
| src/engine/controllers_and_keyboard/ctrl.c:228 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `act100`, `act200`, `act10`, `act20`, `ButtonType`, `gButtonTypes` |
| src/engine/controllers_and_keyboard/ctrl.c:257 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `act200` |
| src/engine/controllers_and_keyboard/ctrl.c:288 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `act100`, `act200`, `act10`, `act20` |
| src/engine/controllers_and_keyboard/ctrl.c:301 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `act200` |
| src/engine/controllers_and_keyboard/ctrl.c:335 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `v`, `t0`, `t3`, `t1`, `t2`, `pressed` |
| src/engine/controllers_and_keyboard/ctrl.c:370 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `t0`, `t3`, `t1`, `t2` |
| src/engine/controllers_and_keyboard/ctrl.c:385 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `t3` |
| src/engine/controllers_and_keyboard/padread.c:117 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `rad`, `rad`, `rad`, `kGpTwoPi`, `rad`, `angle`, `mag`, `mag` and 5 more |
| src/engine/controllers_and_keyboard/padread.c:446 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `b`, `map` |
| src/engine/controllers_and_keyboard/padread.c:453 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `btn` |
| src/engine/controllers_and_keyboard/padread.c:457 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (gPadRawData[port].buttons & map[i].mask) {` |
| src/engine/controllers_and_keyboard/padread.c:533 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `2`, `2` |
| src/engine/controllers_and_keyboard/usbkb.c:248 | `#if defined(VERSION_F2) && !defined(VERSION_F2_PAL)` | File 2 JP, File 2 US | `memset(gUsbKbLastRead, 0, sizeof(UsbKbData));` |
| src/engine/controllers_and_keyboard/usbkb.c:265 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `memcpy(gUsbKbLastRead, gUsbKbLastRead, sizeof(UsbKbData));` |
| src/engine/controllers_and_keyboard/usbkb.c:277 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `6` |
| src/engine/drawing/display.c:96 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (flPs2State.videoMode != 1)` |
| src/engine/drawing/display.c:102 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (D_0027E578 == 0)` |
| src/engine/drawing/dmaq.c:390 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `b` |
| src/engine/drawing/dmaq.c:405 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | - |
| src/engine/drawing/dmaq.c:430 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `D_0024AC1C` |
| src/engine/drawing/drawlist.c:73 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0xF0000000`, `0`, `0`, `0` |
| src/engine/drawing/drawlist.c:93 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `void DrawList_BuildSecond(void) {` |
| src/engine/drawing/drawlist.c:119 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `p`, `p`, `p`, `p`, `p` |
| src/engine/drawing/drawlist.c:144 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `l`, `p`, `return`, `bytesLeft`, `flip`, `return`, `return`, `p` and 16 more |
| src/engine/drawing/drawlist.c:254 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `l`, `TTE`, `TIE`, `1`, `ptr`, `lastCount`, `count`, `return` and 8 more |
| src/engine/drawing/gfxstate.c:573 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ud`, `uw`, `uw`, `ud`, `ud` |
| src/engine/drawing/gfxstate.c:1165 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `keep`, `p`, `keep`, `ud`, `uw`, `uw`, `ud`, `ud` and 2 more |
| src/engine/drawing/gs_setup.c:35 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define DRAW_ENV_WORDS 44` |
| src/engine/drawing/gs_setup.c:63 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `size` |
| src/engine/drawing/gs_setup.c:68 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `fbw` |
| src/engine/drawing/gs_setup.c:127 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `frameHeight`, `lines`, `dispX`, `dispY` |
| src/engine/drawing/gs_setup.c:148 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `flWidth`, `flHeight`, `fbWidth`, `fbLines` |
| src/engine/drawing/gs_setup.c:178 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0xFFFF`, `0xFFFF` |
| src/engine/drawing/gs_setup.c:260 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `firstEnv`, `firstEnv`, `secondEnv`, `secondEnv`, `clip`, `firstEnv`, `secondEnv`, `firstEnv` and 72 more |
| src/engine/drawing/gs_setup.c:516 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `} else if (flPs2State.oneCircuit == 0 && flPs2State.tvMode !` |
| src/engine/drawing/gsstate.c:12 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ud`, `uw`, `PktQw` |
| src/engine/drawing/gsstate.c:38 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `start`, `ud`, `uw`, `uw`, `ud`, `ud`, `ud` and 4 more |
| src/engine/drawing/gsstate.c:226 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `6` |
| src/engine/drawing/ingame.c:288 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define PLAYER_SIZE 0x10F0` |
| src/engine/drawing/ingame.c:307 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SKIN_WORK_AREA 0x3BF000` |
| src/engine/drawing/ingame.c:764 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define COLOR(o) ((o)->color + 8)` |
| src/engine/drawing/ingame.c:940 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `j`, `groupCount`, `part` |
| src/engine/drawing/ingame.c:1792 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0034363E` |
| src/engine/drawing/ingame.c:1856 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fbp`, `fbp`, `fbp` |
| src/engine/drawing/ingame.c:1946 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `points`, `part` |
| src/engine/drawing/ingame.c:1965 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `part`, `base`, `j`, `nstrips` |
| src/engine/drawing/ingame.c:2045 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `part` |
| src/engine/drawing/ingame.c:2079 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `part`, `k`, `j`, `nstrips` |
| src/engine/drawing/sprite2d.c:138 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define PACKET_POINTER u64 *word;` |
| src/engine/drawing/sprite2d.c:744 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define DRAWN_WIDTH flWidth` |
| src/engine/files_and_disc/archive_files.c:22 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void update_loading_screen(void);` |
| src/engine/files_and_disc/archive_files.c:29 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define ONLINE_CHECK 8` |
| src/engine/files_and_disc/archive_files.c:58 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `e` |
| src/engine/files_and_disc/archive_files.c:103 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `e` |
| src/engine/files_and_disc/archive_files.c:108 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `tmp` |
| src/engine/files_and_disc/archive_files.c:131 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `update_loading_screen();` |
| src/engine/files_and_disc/archive_files.c:141 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_822180();` |
| src/engine/files_and_disc/archive_files.c:320 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `return read_default_archive_member_by_number(name, buf);` |
| src/engine/files_and_disc/archives.c:5403 | `#if defined(VERSION_F2_US)` | File 2 US | `count` |
| src/engine/files_and_disc/archives.c:5405 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `count` |
| src/engine/files_and_disc/archives.c:5407 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `count` |
| src/engine/files_and_disc/archives.c:5409 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `count` |
| src/engine/files_and_disc/hdd_install.c:121 | `#ifdef VERSION_F2_US` | File 2 US | `dir`, `total`, `r`, `ent`, `limit`, `used`, `entSize`, `count` and 9 more |
| src/engine/files_and_disc/hdd_install.c:160 | `#ifdef VERSION_F2_US` | File 2 US | `r`, `max` |
| src/engine/files_and_disc/hdd_install.c:203 | `#ifdef VERSION_F2_US` | File 2 US | `count`, `last` |
| src/engine/files_and_disc/hdd_install.c:221 | `#ifdef VERSION_F2_US` | File 2 US | `last`, `k`, `count`, `q`, `sectors`, `limit`, `total` |
| src/engine/files_and_disc/hdd_install.c:366 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `play_bank_sound_default(0, 0);` |
| src/engine/files_and_disc/hdd_install.c:381 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `play_bank_sound_default(0, 0);` |
| src/engine/files_and_disc/hdd_install.c:473 | `#ifndef VERSION_F2_US` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 PAL | `gHddLargestPartition` |
| src/engine/files_and_disc/hdd_install.c:532 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `counts`, `i` |
| src/engine/files_and_disc/hdd_install.c:535 | `#elif defined(VERSION_F2_US)` | File 2 US | `counts`, `i` |
| src/engine/files_and_disc/hdd_install.c:547 | `#ifdef VERSION_F2_US` | File 2 US | `while (counts[i + 1] >= 0) {` |
| src/engine/files_and_disc/hdd_install.c:553 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `counts` |
| src/engine/files_and_disc/hdd_install.c:640 | `#ifdef VERSION_F2_US` | File 2 US | `2`, `1` |
| src/engine/files_and_disc/hdd_install.c:746 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US)` | File 1 US v1.01, File 1 US v2.00, File 2 US | `job`, `gHddPartitionState` |
| src/engine/files_and_disc/iop_modules.c:87 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ps2HddPowerOffSet();` |
| src/engine/files_and_disc/log_file.c:40 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `13`, `10`, `p` |
| src/engine/files_and_disc/overlay_patch.c:81 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ovl`, `dst`, `size` |
| src/engine/files_and_disc/overlays.c:39 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define OVL_GAME 5` |
| src/engine/files_and_disc/overlays.c:47 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define OVL_GAME 3` |
| src/engine/files_and_disc/overlays.c:55 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `#define OVL_GAME 3` |
| src/engine/files_and_disc/overlays.c:83 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gOverlayLanguage` |
| src/engine/files_and_disc/overlays.c:161 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ovl82`, `gOverlayHigh` |
| src/engine/files_and_disc/overlays.c:180 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `return` |
| src/engine/files_and_disc/overlays.c:192 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `return` |
| src/engine/files_and_disc/overlays.c:205 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `slot`, `return`, `break` |
| src/engine/files_and_disc/power_off.c:34 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `#define SET_POWER_OFF_HANDLER scePowerOffHandler` |
| src/engine/files_and_disc/power_off.c:68 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `D_0023DFB8`, `D_0024ADD4`, `D_0024ADD4`, `break`, `break` |
| src/engine/files_and_disc/power_off.c:71 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gPowerOffRequested` |
| src/engine/files_and_disc/power_off.c:83 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gPowerOffRequested` |
| src/engine/maths/geom.c:907 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pz`, `az`, `dx`, `dz` |
| src/engine/maths/geom.c:920 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pz`, `pz` |
| src/engine/maths/geom.c:928 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `az`, `a`, `az` |
| src/engine/maths/geom.c:939 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dz`, `dx` |
| src/engine/maths/geom.c:953 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dz`, `dx` |
| src/engine/maths/geom.c:963 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dz`, `dx` |
| src/engine/memory/system_heap.c:112 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0024AC1C` |
| src/engine/memory/system_heap.c:128 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0024AC1C` |
| src/engine/memory_cards/card_jobs.c:544 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ADXM_Lock();` |
| src/engine/memory_cards/card_jobs.c:550 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ADXM_Unlock();` |
| src/engine/memory_cards/save_data.c:20 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define GAME_RECORDS_SIZE 0x241C` |
| src/engine/memory_cards/save_data.c:25 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SAVE_HALFWORDS 0x123D` |
| src/engine/memory_cards/save_data.c:42 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedGameUnk1B`, `gVersionStamp` |
| src/engine/memory_cards/save_data.c:50 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US)` | File 1 US v1.01, File 1 US v2.00, File 2 US | `#define SAVE_MAGIC 0x5963` |
| src/engine/memory_cards/save_data.c:52 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `#define SAVE_MAGIC 0x2164` |
| src/engine/memory_cards/save_data.c:106 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `p` |
| src/engine/memory_cards/save_data.c:118 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `memset(b, 0, sizeof(b));` |
| src/engine/memory_cards/save_data.c:134 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `head` |
| src/engine/memory_cards/save_data.c:139 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `memcpy(b + 0x17000, &gBootInfo, 0x30);` |
| src/engine/memory_cards/save_data.c:183 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedGameUnk1B` |
| src/engine/memory_cards/save_data.c:204 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `gLoadedSuspendedGame` |
| src/engine/memory_cards/save_data.c:216 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `info` |
| src/engine/memory_cards/save_data.c:223 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `8`, `break` |
| src/engine/memory_cards/save_data.c:268 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `memset(&gBootInfo, 0, 0x30);` |
| src/engine/memory_cards/save_data.c:289 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sum` |
| src/engine/memory_cards/save_data.c:295 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `SAVE_MAGIC`, `key`, `sum`, `0`, `0` |
| src/engine/memory_cards/save_data.c:338 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `key` |
| src/engine/memory_cards/save_data.c:345 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sum` |
| src/engine/memory_cards/save_screens.c:36 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `#define LOAD_LOST_SAVE_MSG CARD_MSG_LOAD_FAILED` |
| src/engine/memory_cards/save_screens.c:44 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedGameUnk1B` |
| src/engine/memory_cards/save_screens.c:49 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define SAVE_NAME 0xAF0` |
| src/engine/memory_cards/save_screens.c:53 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define CARD_TEXT_NO_SHADOW 0` |
| src/engine/memory_cards/save_screens.c:62 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define PATCH_TEXT_X 0x3A` |
| src/engine/memory_cards/save_screens.c:100 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `break`, `break`, `break` |
| src/engine/memory_cards/save_screens.c:222 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `writeBack`, `x`, `y`, `break` |
| src/engine/memory_cards/save_screens.c:232 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define SAVE_TEXT_X 0x50` |
| src/engine/memory_cards/save_screens.c:319 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `x`, `y`, `break` |
| src/engine/memory_cards/save_screens.c:884 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `state`, `break` |
| src/engine/memory_cards/save_screens.c:894 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `name`, `break`, `name`, `break`, `name`, `break` |
| src/engine/memory_cards/save_screens.c:1011 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `end`, `break` |
| src/engine/memory_cards/save_screens.c:1365 | `#ifndef VERSION_F1_US_V2_00` | File 1 JP, File 1 US v1.01, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `case CARD_ERR_NO_SAVE:` |
| src/engine/memory_cards/save_screens.c:1372 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `msg`, `wait`, `yesNo`, `cursor`, `break` |
| src/engine/memory_cards/save_screens.c:1728 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `gLoadedSuspendedGame` |
| src/engine/memory_cards/save_screens.c:1781 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (gHasSuspendedGame[0] == 0) {` |
| src/engine/memory_cards/save_screens.c:1789 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedGameUnk1B` |
| src/engine/memory_cards/save_screens.c:1882 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `scenario` |
| src/engine/memory_cards/save_screens.c:1891 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `gLoadedSuspendedGame` |
| src/engine/memory_cards/save_screens.c:1939 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `scenario`, `scenario`, `scenario` |
| src/engine/memory_cards/save_screens.c:2325 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `if (SaveData_VerifyScenarioPart(w) < 0) {` |
| src/engine/memory_cards/save_screens.c:2389 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `restore_flag_sets_from_save(w);` |
| src/engine/memory_cards/save_screens.c:2599 | `#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `glyphEnd` |
| src/engine/memory_cards/save_screens.c:2605 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `end` |
| src/engine/memory_cards/save_screens.c:2612 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `name` |
| src/engine/memory_cards/save_screens.c:2624 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(CARD_TEXT_NO_SHADOW);` |
| src/engine/memory_cards/save_screens.c:2629 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `y`, `x`, `more` |
| src/engine/memory_cards/save_screens.c:2653 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `num` |
| src/engine/memory_cards/save_screens.c:2660 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `num` |
| src/engine/memory_cards/save_screens.c:2677 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `num` |
| src/engine/memory_cards/save_screens.c:2696 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `name`, `break`, `q`, `p` |
| src/engine/memory_cards/save_screens.c:2743 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/engine/memory_cards/save_screens.c:2932 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define CARD_TEXT_JAPANESE language` |
| src/engine/memory_cards/save_screens.c:3049 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `if (((u8 *)&gOptions)[3] == 2) {` |
| src/engine/models_and_animation/charload.c:22 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MODEL_WORK 0x3FF000` |
| src/engine/models_and_animation/chunk.c:1330 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `q` |
| src/engine/models_and_animation/chunk.c:1350 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `q` |
| src/engine/models_and_animation/chunk.c:1356 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/engine/models_and_animation/motionload.c:27 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MODEL_WORK 0x3FF000` |
| src/engine/models_and_animation/motionload.c:671 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define BONE_COUNT bp->count[r]` |
| src/engine/models_and_animation/motionload.c:721 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `boneCount`, `rootStart`, `rootId` |
| src/engine/models_and_animation/motionload.c:744 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define NEXT_BONE b` |
| src/engine/models_and_animation/motionload.c:775 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `c` |
| src/engine/models_and_animation/motionload.c:785 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `nroots`, `first`, `firstBone`, `first` |
| src/engine/models_and_animation/motionload.c:818 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `count` |
| src/engine/models_and_animation/motionload.c:826 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `pos` |
| src/engine/models_and_animation/motionload.c:831 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `flmatGetTrans((f32 *)D_00470090.pos[r], b);` |
| src/engine/models_and_animation/motionload.c:841 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_00470090.count[r]++;` |
| src/engine/models_and_animation/motionload.c:1069 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `col1`, `col1`, `col1`, `col1`, `col2`, `col2`, `col2`, `col2` |
| src/engine/movies/movie.c:95 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `gOptionsPictureRate` |
| src/engine/movies/movie.c:99 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `void func_00197A90(void);` |
| src/engine/movies/movie.c:102 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gOptionsLanguage`, `D_00206A50` |
| src/engine/movies/movie.c:156 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pal_movie_D_00281DBC` |
| src/engine/movies/movie.c:193 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#undef D_00281DBC` |
| src/engine/movies/movie.c:204 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `flPS2DmaWait();` |
| src/engine/movies/movie.c:226 | `#if !defined(VERSION_F1_PAL) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US | `Frame_RunSystemFrames(3);` |
| src/engine/movies/movie.c:229 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `flPS2DmaWait();` |
| src/engine/movies/movie.c:278 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `x`, `bh`, `bw`, `y`, `fbw`, `0x10000004`, `0`, `0` and 31 more |
| src/engine/movies/movie.c:428 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `0x400`, `p` |
| src/engine/movies/movie.c:451 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SPRITE_Y(y) (oy + (y))` |
| src/engine/movies/movie.c:479 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `oy`, `th2` |
| src/engine/movies/movie.c:506 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0xF000000A`, `0`, `0`, `0x5100000A`, `0xE`, `0x44`, `0x42`, `5` and 7 more |
| src/engine/movies/movie.c:557 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `oy`, `u`, `th2`, `th2`, `u` |
| src/engine/movies/movie.c:577 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0x116`, `16`, `p` |
| src/engine/movies/movie.c:612 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `h` |
| src/engine/movies/movie.c:621 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `h` |
| src/engine/movies/movie.c:651 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `flPS2DmaWait();` |
| src/engine/movies/movie.c:725 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `size` |
| src/engine/movies/movie.c:734 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `size` |
| src/engine/movies/movie.c:790 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `maxBps`, `nfrmPool` |
| src/engine/movies/movie.c:793 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `maxBps`, `nfrmPool`, `maxBps`, `nfrmPool` |
| src/engine/movies/movie.c:825 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `func_00197A90();` |
| src/engine/movies/movie.c:848 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `if (gOptionsPictureRate[0] == 1) {` |
| src/engine/movies/movie.c:988 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf((char *)gMovieFileName, D_0035BA50, D_00206A50[gOpti` |
| src/engine/movies/movie.c:1147 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `bufadr` |
| src/engine/movies/movie.c:1419 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `load_big_font();` |
| src/engine/movies/movie.c:1555 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (gOptionsPictureRate[0] == 1) {` |
| src/engine/movies/movie.c:1667 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `name` |
| src/engine/movies/movie.c:1681 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `fid` |
| src/engine/movies/movie.c:1711 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `name` |
| src/engine/movies/movie.c:1724 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `fid` |
| src/engine/movies/movie_f2.c:20 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gOptionsPictureRate`, `gOptionsLanguage`, `D_0034363F`, `D_007C4FE8`, `gRestartFrames`, `gMovieFileName` |
| src/engine/movies/movie_f2.c:45 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gOptionsMovieKind` |
| src/engine/movies/movie_f2.c:57 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fid` |
| src/engine/movies/movie_f2.c:85 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gOptionsMovieKind` |
| src/engine/movies/movie_f2.c:97 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fid` |
| src/engine/movies/movie_f2.c:123 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `name` |
| src/engine/movies/movie_f2.c:136 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fid` |
| src/engine/movies/movie_f2.c:334 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `create_movie_player(0x180, 0xF0);` |
| src/engine/movies/movie_f2.c:343 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `end` |
| src/engine/movies/movie_f2.c:394 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_007C4FE8`, `gRestartFrames` |
| src/engine/not_sorted_yet/archive_pictures_f2.c:24 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `char *localize_file_name(char *name);` |
| src/engine/not_sorted_yet/helpers_own1_f2.c:411 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `i`, `p` |
| src/engine/not_sorted_yet/helpers_own1_f2.c:730 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `score` |
| src/engine/not_sorted_yet/helpers_own1_f2.c:799 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `score` |
| src/engine/not_sorted_yet/helpers_own1_f2.c:1178 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define MY_CHARACTER gPlayers[gGame.playerNo].unkB98` |
| src/engine/not_sorted_yet/own1_f2.c:124 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `memset(&gOptions, 0, 0x108);` |
| src/engine/not_sorted_yet/own1_f2.c:218 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define TYPE_WANTED gWorldState.type[g]` |
| src/engine/not_sorted_yet/own1_f2.c:245 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `area` |
| src/engine/not_sorted_yet/own1_f2.c:249 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `type` |
| src/engine/not_sorted_yet/own1_f2.c:269 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `e`, `enemySetCount` |
| src/engine/not_sorted_yet/own1_f2.c:304 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `area` |
| src/engine/not_sorted_yet/own1_f2.c:341 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (gOptions.fontBlock != 0) {` |
| src/engine/not_sorted_yet/own1_f2.c:348 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `flCompact();` |
| src/engine/not_sorted_yet/own1_f2.c:351 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `D_0024AD48`, `fontLoaded` |
| src/engine/not_sorted_yet/own1_f2.c:356 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `fontBlock`, `unkF4` |
| src/engine/not_sorted_yet/own1_f2.c:431 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define MESSAGE_SIZE 0x100` |
| src/engine/not_sorted_yet/own1_f2.c:492 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `load_overlay(gOptions.language + 9);` |
| src/engine/not_sorted_yet/own1_f2.c:543 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `records` |
| src/engine/not_sorted_yet/own1_f2.c:548 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `1`, `records` |
| src/engine/not_sorted_yet/own2_f2.c:102 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define TEXT_LIST_LEFT 0x3C` |
| src/engine/not_sorted_yet/own2_f2.c:137 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SAVE_FLAGS_1 0x235C` |
| src/engine/not_sorted_yet/own2_f2.c:405 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `release_assets_by_key_range(1, 7);` |
| src/engine/not_sorted_yet/own2_f2.c:543 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gTimedTextTimes`, `gTimedTexts` |
| src/engine/not_sorted_yet/own2_f2.c:552 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pad10` |
| src/engine/not_sorted_yet/own2_f2.c:599 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk8`, `unkC` |
| src/engine/not_sorted_yet/own2_f2.c:741 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `e`, `j`, `D_002493F8` |
| src/engine/not_sorted_yet/own2_f2.c:771 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `e`, `j`, `D_002493F8` |
| src/engine/not_sorted_yet/own2_f2.c:894 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `image`, `1`, `image`, `p` |
| src/engine/not_sorted_yet/own3_f2.c:58 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk8`, `unkA`, `unkC`, `unkE`, `F2MenuEntry` |
| src/engine/not_sorted_yet/own3_f2.c:78 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk118`, `thirdLine`, `unk218`, `unk21C`, `unk220` |
| src/engine/not_sorted_yet/own3_f2.c:318 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `return` |
| src/engine/not_sorted_yet/own3_f2.c:359 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `thirdLine` |
| src/engine/not_sorted_yet/own3_f2.c:367 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (m->unkC->unkA != -1) {` |
| src/engine/not_sorted_yet/own3_f2.c:386 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk220` |
| src/engine/not_sorted_yet/own3_f2.c:395 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk220` |
| src/engine/not_sorted_yet/own3_f2.c:402 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk220`, `break`, `unk218`, `unk21C`, `unk220` |
| src/engine/not_sorted_yet/own3_f2.c:453 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (m->thirdLine[0] != 0 && m->unk220 != 0) {` |
| src/engine/not_sorted_yet/own4_f2.c:76 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(path, localize_file_name(path));` |
| src/engine/not_sorted_yet/own4_f2.c:84 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(path, localize_file_name(path));` |
| src/engine/not_sorted_yet/own4_f2.c:96 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sSnapPicture` |
| src/engine/not_sorted_yet/own4_f2.c:98 | `#ifdef VERSION_F2_US` | File 2 US | `sEsrbPicture` |
| src/engine/not_sorted_yet/own4_f2.c:118 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `picture` |
| src/engine/not_sorted_yet/own4_f2.c:137 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `picture` |
| src/engine/not_sorted_yet/own4_f2.c:142 | `#ifdef VERSION_F2_US` | File 2 US | `if (gfx_decode_image_dispatch(sEsrbPicture, gOptionsWorkMemo` |
| src/engine/not_sorted_yet/own4_f2.c:236 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `flag`, `flag` |
| src/engine/not_sorted_yet/own4_f2.c:392 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:426 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:467 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:501 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:530 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `mid` |
| src/engine/not_sorted_yet/own4_f2.c:678 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `1` |
| src/engine/pictures_and_textures/tim2.c:213 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0` |
| src/engine/pictures_and_textures/tim2.c:307 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sizes` |
| src/engine/sound/enemysnd.c:48 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `name`, `p`, `r`, `type`, `tsbSize`, `file`, `tqSize`, `buf` |
| src/engine/sound/sdr.c:526 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `op`, `16`, `8`, `cmd` |
| src/engine/sound/sebank.c:198 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define VOICE_FILES 1865` |
| src/engine/sound/sebank.c:203 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SOUND_PARTITION_FILES 430` |
| src/engine/sound/sebank.c:205 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define SOUND_PARTITION_FILES 422` |
| src/engine/sound/sebank.c:1300 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `gLastRemappedSound` |
| src/engine/sound/sebank.c:1305 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `gLastRemappedSound` |
| src/engine/sound/sebank.c:1309 | `#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL) && !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 2 JP | `gLastRemappedSound` |
| src/engine/sound/sebank.c:1554 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define WAVE_BANK (*in)` |
| src/engine/sound/sebank.c:1591 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `in`, `cnt` |
| src/engine/sound/sebank.c:1707 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `in` |
| src/engine/sound/sebank.c:1711 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `cnt` |
| src/engine/sound/sebank.c:2377 | `#if defined(VERSION_F2_US)` | File 2 US | `#define ROOM_PART_FILES 1087` |
| src/engine/sound/sebank.c:2379 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `#define ROOM_PART_FILES 1122` |
| src/engine/starting_up/boot.c:308 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `sceGsResetGraph(0, 1, 3, 0);` |
| src/engine/starting_up/boot_f2.c:25 | `#ifdef VERSION_F2_US` | File 2 US | `#define FIRST_NOTICE 1` |
| src/engine/starting_up/bootinit.c:59 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define SHARED_TEXTURES 2` |
| src/engine/starting_up/bootinit.c:64 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define SHARED_TEXTURES 3` |
| src/engine/starting_up/bootinit.c:834 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `PatchInit();` |
| src/engine/starting_up/boottask.c:34 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define LAST_BOOT_STEP 12` |
| src/engine/starting_up/boottask.c:72 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `func_0019FEC0();` |
| src/engine/starting_up/boottask.c:87 | `#if defined(VERSION_F2_PAL)` | File 2 PAL | `unkCE` |
| src/engine/starting_up/boottask.c:89 | `#elif defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `unkCE` |
| src/engine/starting_up/boottask.c:188 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `count`, `break`, `count`, `break`, `count`, `break`, `count`, `break` and 1 more |
| src/engine/starting_up/boottask.c:307 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `flSetRenderState(RS_BG_COLOR, 0xFF000000);` |
| src/engine/starting_up/frame.c:59 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SCREEN_WIDTH 512` |
| src/engine/starting_up/frame.c:85 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `unkCF` |
| src/engine/starting_up/frame.c:126 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `csr`, `vsync` |
| src/engine/starting_up/frame.c:233 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `D_0024AC1C` |
| src/engine/starting_up/gamedata.c:196 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `66` |
| src/engine/starting_up/gamedata.c:333 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `memset(&gGame, 0, 0xD4);` |
| src/engine/starting_up/gamedata.c:654 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define OVL_FRONT_END 5` |
| src/engine/starting_up/gamedata.c:690 | `#if !defined(VERSION_F1_US_V2_00) && !defined(VERSION_F1_PAL)` | File 1 JP, File 1 US v1.01, File 2 JP, File 2 US, File 2 PAL | `func_001B69B0();` |
| src/engine/starting_up/gamedata.c:1052 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `66` |
| src/engine/starting_up/gameinit.c:60 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `memset(&gOptions, 0, 0xF4);` |
| src/engine/starting_up/gameinit.c:62 | `#elif defined(VERSION_F1_US_V2_00)` | File 1 US v2.00 | `memset(&gOptions, 0, 0xF0);` |
| src/engine/starting_up/gameinit.c:172 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `size`, `p`, `size`, `left` |
| src/engine/starting_up/gameinit.c:390 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gDictionaryBuffer` |
| src/engine/starting_up/gameinit.c:397 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `Build_MakeStamp();` |
| src/engine/starting_up/gameinit.c:401 | `#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `func_001AC0C0();` |
| src/engine/starting_up/gameinit.c:406 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MAIN_ARENA_SIZE 0x6C0000` |
| src/engine/starting_up/gameinit.c:457 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gSpareArena` |
| src/engine/starting_up/gameinit.c:470 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `Build_MakeStamp();` |
| src/engine/starting_up/gamestart.c:97 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `8` |
| src/engine/starting_up/gamestart.c:231 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#pragma opt_propagation off` |
| src/engine/starting_up/gamestart.c:243 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `buf`, `buf`, `0x7FFFFFFF` |
| src/engine/starting_up/gamestart.c:252 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `id` |
| src/engine/starting_up/gamestart.c:258 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (gfx_decode_image_dispatch(D_00216C20[n], buf, 1, 0) > 0)` |
| src/engine/starting_up/gamestart.c:261 | `#elif defined(VERSION_F2_PAL)` | File 2 PAL | `if (gfx_decode_image_dispatch(D_00216C20[0], buf, 1, 0) > 0)` |
| src/engine/starting_up/main.c:27 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `i`, `argc`, `break` |
| src/engine/starting_up/main.c:45 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `init_boot_graphics_and_image();` |
| src/engine/starting_up/main.c:52 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `continue`, `continue`, `MyEtherInitMode` |
| src/engine/starting_up/options.c:42 | `#if defined(VERSION_F2_PAL)` | File 2 PAL | `#define LOAD_REGIONAL_OPTIONS() (gOptions.unkEC = gSavedOpti` |
| src/engine/starting_up/options.c:44 | `#elif defined(VERSION_F2_US)` | File 2 US | `#define LOAD_REGIONAL_OPTIONS() (gOptions.unkEC = gSavedOpti` |
| src/engine/starting_up/options.c:46 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `#define LOAD_REGIONAL_OPTIONS() (gOptions.language = gSavedO` |
| src/engine/starting_up/options.c:173 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `#define ADJUST_MAX 16` |
| src/engine/starting_up/options.c:406 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `o`, `language`, `unkF`, `halfRate`, `unkB5`, `o`, `language`, `unk3` and 31 more |
| src/engine/starting_up/options.c:478 | `#ifdef VERSION_F2_US` | File 2 US | `unkF`, `halfRate`, `unkB5`, `language`, `unk3`, `unk4` |
| src/engine/starting_up/options.c:485 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `unkB5`, `unkF`, `halfRate`, `unk3`, `unk4` |
| src/engine/starting_up/options.c:489 | `#ifndef VERSION_F1_US_V2_00` | File 1 JP, File 1 US v1.01, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `language` |
| src/engine/starting_up/options.c:494 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `unkB5`, `unkF`, `unk3`, `halfRate`, `unk4` |
| src/engine/starting_up/options.c:521 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `language` |
| src/engine/starting_up/options.c:555 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_001B6990(0x54);` |
| src/engine/starting_up/options.c:999 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00820860(to, msg, kind, a3);` |
| src/engine/starting_up/options.c:1021 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_008212F0(player, 0, 0);` |
| src/engine/starting_up/options.c:1041 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1` |
| src/engine/starting_up/options.c:1064 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1` |
| src/engine/starting_up/options.c:1087 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0` |
| src/engine/starting_up/options.c:1111 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00821B50(a);` |
| src/engine/starting_up/options.c:1138 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00821D60();` |
| src/engine/starting_up/options.c:1165 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00822760();` |
| src/engine/starting_up/options.c:1181 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `get_session_mode_byte();` |
| src/engine/starting_up/options.c:1202 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00821130(player, 0, 0);` |
| src/engine/starting_up/options.c:1225 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_008229C0();` |
| src/engine/starting_up/options.c:1776 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `func_00821400(player, 0, 0);` |
| src/engine/starting_up/options.c:1797 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1` |
| src/engine/starting_up/options.c:1820 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0` |
| src/engine/starting_up/options.c:1854 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gSavedOptions` |
| src/engine/starting_up/roomdata.c:27 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `char *localize_file_name(char *name);` |
| src/engine/starting_up/roomdata.c:33 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gLanguageBinSuffixes` |
| src/engine/starting_up/roomdata.c:59 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define COPY1 copy[1]` |
| src/engine/starting_up/roomdata.c:91 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `copy1` |
| src/engine/starting_up/roomdata.c:106 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `copy1` |
| src/engine/starting_up/roomdata.c:174 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_00238728, o->scenario, gLanguageBinSuffixes[` |
| src/engine/starting_up/roomdata.c:181 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_00238748, o->scenario, gLanguageBinSuffixes[` |
| src/engine/starting_up/scenario.c:192 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `kMovieArchiveName`, `name` |
| src/engine/starting_up/scenario.c:451 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_002386C8, opt->scenario, gLanguageBinSuffixe` |
| src/engine/starting_up/scenario.c:458 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(name, localize_file_name(name));` |
| src/engine/starting_up/scenario.c:467 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_00238708, opt->scenario, gLanguageBinSuffixe` |
| src/engine/starting_up/scenario.c:474 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(name, localize_file_name(name));` |
| src/engine/starting_up/scenario.c:538 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `read`, `read`, `break`, `read`, `break` |
| src/engine/starting_up/scenario.c:731 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SPEECH_PTR u8 *` |
| src/engine/starting_up/sys.c:20 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define WORK_MEMORY_SIZE 0x01700000` |
| src/engine/starting_up/sys.c:26 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define WORK_MEMORY_ADDRESS 0x00880000` |
| src/engine/starting_up/sys.c:68 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define VOICE_MODULE 10` |
| src/engine/starting_up/sys.c:159 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `set_up_hdd_driver_stack();` |
| src/engine/starting_up/sys.c:161 | `#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `flPS2IopModuleLoad(D_00231A90, 0, NULL, 0);` |
| src/engine/starting_up/sys.c:200 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `clearColor` |
| src/engine/starting_up/sys.c:223 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `D_0024AC1C` |
| src/engine/starting_up/sys.c:309 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0024AC1C` |
| src/engine/starting_up/sys.c:312 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `Gs_SetupDisplay(4, 4, 1, 1, 1);` |
| src/engine/starting_up/task.c:16 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define OVL_ONLINE 9` |
| src/engine/starting_up/task.c:19 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define OVL_ONLINE 8` |
| src/engine/text/font.c:54 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 US v2.00, File 1 PAL, File 2 PAL | `static s32 is_glyph_in_range(DrawList *dl, u32 glyph);` |
| src/engine/text/font.c:62 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `#define PACKET_BYTES 0x48170` |
| src/engine/text/font.c:69 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `#define TEXT_LENGTH(s) measure_text_width((const u8 *)((u8 *` |
| src/engine/text/font.c:83 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk2A`, `b` |
| src/engine/text/font.c:87 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `unk2A`, `b` |
| src/engine/text/font.c:167 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `nibbles`, `qwc`, `f`, `f`, `nibbles`, `nibbles`, `nibbles` and 26 more |
| src/engine/text/font.c:291 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `m`, `0x10000003`, `0`, `0`, `0x51000003`, `q`, `0xE` and 4 more |
| src/engine/text/font.c:397 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `sendNow` |
| src/engine/text/font.c:401 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `noShadow`, `unkA0` |
| src/engine/text/font.c:415 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 US v2.00, File 1 PAL, File 2 PAL | `glyphCount`, `unk90`, `unicode` |
| src/engine/text/font.c:445 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `start` |
| src/engine/text/font.c:491 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `glyphCount`, `unk90`, `unicode` |
| src/engine/text/font.c:552 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `sendNow` |
| src/engine/text/font.c:556 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `noShadow`, `unkA0` |
| src/engine/text/font.c:570 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `glyphCount`, `unk90`, `unicode` |
| src/engine/text/font.c:604 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `start` |
| src/engine/text/font.c:618 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_active_font_no_shadow(1);` |
| src/engine/text/font.c:624 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `buf`, `fontReady`, `buf`, `fontLoaded`, `fontReady` |
| src/engine/text/font.c:686 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `mode` |
| src/engine/text/font.c:934 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `return` |
| src/engine/text/font.c:1153 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 PAL, File 2 PAL | `c`, `arg`, `buf`, `tag`, `done`, `o`, `shift`, `centre` and 57 more |
| src/engine/text/font.c:1168 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `tagArg` |
| src/engine/text/font.c:1231 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `tagArg` |
| src/engine/text/font.c:1476 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `src` |
| src/engine/text/font.c:1487 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `src` |
| src/engine/text/font.c:1568 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `ox`, `oy`, `x`, `x0`, `y0`, `y`, `h` and 44 more |
| src/engine/text/font.c:1702 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dl`, `return` |
| src/engine/text/font.c:1726 | `#ifdef VERSION_F2_US` | File 2 US | `x` |
| src/engine/text/font.c:1747 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL)` | File 1 US v2.00, File 1 PAL | `return` |
| src/engine/text/font.c:1768 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `1`, `continue` |
| src/engine/text/font.c:1774 | `#ifdef VERSION_F2_US` | File 2 US | `x`, `x`, `2` |
| src/engine/text/font.c:1820 | `#ifdef VERSION_F2_US` | File 2 US | `x` |
| src/engine/text/font.c:1876 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `x0`, `g`, `p`, `half`, `dl`, `head`, `glyph`, `c` and 30 more |
| src/engine/text/font.c:1990 | `#ifdef VERSION_F2_US` | File 2 US | `1`, `continue` |
| src/engine/text/font.c:2045 | `#if defined(VERSION_F1_US_V2_00) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_PAL)` | File 1 US v2.00, File 1 PAL, File 2 PAL | `static` |
| src/engine/text/font.c:2205 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `dl`, `return`, `return` |
| src/engine/text/font.c:2326 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `end`, `0xF0000000`, `0`, `0`, `0`, `p` |
| src/engine/text/font.c:2508 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `u`, `v`, `x0`, `y0`, `x1`, `y1`, `p` |
| src/engine/text/text.c:159 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define DESCRIPTION_SIZE 0x100` |
| src/engine/text/text.c:191 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `NULL`, `gExtraNamesByLanguage` |
| src/engine/text/textwidth_f2.c:40 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1`, `continue` |
| src/engine/text/utf8_to_unicode.c:38 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `if (code > 0xBF) {` |
| src/game/combat/hit_shapes/actor_pushing.c:311 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `obj`, `weight`, `partnerWeights` |
| src/game/combat/hit_sweeps_f1.c:113 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `center`, `t`, `nearest`, `ball`, `attacker`, `pos`, `i`, `strength` and 10 more |
| src/game/combat/hit_sweeps_f1.c:233 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `center`, `t`, `nearest`, `ball`, `attacker`, `wall`, `pos`, `i` and 9 more |
| src/game/effects/effect_spawn_character_splashes_f1.c:29 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `d`, `st` |
| src/game/enemies/common/motion_change.c:42 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad`, `left`, `PalThing`, `p` |
| src/game/enemies/crow/crow.c:58 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `D_00239D7C` |
| src/game/enemies/leechman/leechman_steps_f1.c:964 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad0`, `seen`, `last`, `LeechmanTracker` |
| src/game/enemies/low_detail_zombie_f1.c:71 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `c` |
| src/game/enemies/low_detail_zombie_f1.c:92 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `n`, `6`, `c`, `key`, `frame`, `frame` |
| src/game/game_flow/game_setup/event_message_cues.c:265 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (tab[gMsgCueFx.index * 2] != 0) {` |
| src/game/game_flow/game_setup/event_message_cues.c:283 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pp`, `i`, `n` |
| src/game/game_flow/game_setup/event_messages.c:379 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `D_0023BD70`, `D_0023BD64`, `D_0023BD60`, `D_0023BD5C`, `D_0023BD58`, `D_0023BD54`, `gBackdropColourKey`, `unk14` and 6 more |
| src/game/game_flow/game_setup/game_setup.c:142 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `memset(&gGame, 0, 0xD4);` |
| src/game/game_flow/game_setup/game_setup.c:209 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `func_006BA8C0();` |
| src/game/game_flow/game_setup/game_setup.c:227 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US_V2_00)` | File 1 US v2.00, File 1 PAL | `set_background_colour(0);` |
| src/game/game_flow/game_setup/game_setup.c:398 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `func_006BA8C0();` |
| src/game/game_flow/game_setup/game_setup.c:406 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `void register_unique_render_callback_up(void (*fn)(void));` |
| src/game/game_flow/game_setup/game_setup.c:466 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `register_unique_render_callback_up(draw_queued_messages);` |
| src/game/game_flow/game_setup/game_setup_from_select.c:45 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define PROMPT_SIZE 0x40` |
| src/game/game_flow/game_setup/game_setup_from_select.c:78 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `j`, `i`, `src`, `n` |
| src/game/game_flow/game_setup/game_setup_from_select.c:220 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `#define GRID_CELL_WIDTH 12` |
| src/game/game_flow/game_setup/game_start.c:132 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `gStartRoomsByPlayer`, `mode`, `ids`, `D_0023BD84`, `unk36`, `D_0023BD85`, `mode`, `D_0048AEA4` and 3 more |
| src/game/game_flow/room_change/game_phase_play_message_f1.c:20 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 Session_GetModeByJump(void);` |
| src/game/game_flow/room_change/game_phase_play_message_f1.c:176 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `Session_GetModeByJump();` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:45 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `no_map` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:64 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `play`, `mapOpen` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:103 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `return` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:132 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `route_session_op_810AC0_or_812B80();` |
| src/game/game_flow/room_change/game_phase_playing_f1.c:148 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `route_session_op_810AC0_or_812B80();` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:16 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `set_background_colour(0);` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:28 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `scenario`, `file` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:33 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `route_session_op_810AC0_or_812B80();` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:174 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `prepare_captions();` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:195 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `start_captions();` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:203 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3C`, `timer`, `step`, `unk3C`, `timer`, `step` |
| src/game/game_flow/room_change/game_phase_run_ending_f1.c:247 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `break` |
| src/game/game_flow/room_change/game_phase_scenario_intro_f1.c:167 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `break` |
| src/game/game_flow/room_change/game_phase_scenario_intro_f1.c:217 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `i`, `4`, `1`, `0` |
| src/game/game_flow/room_change/game_phase_show_results.c:28 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `return` |
| src/game/game_flow/room_change/game_phase_show_results.c:105 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `Frame_RunSystemFrames(3);` |
| src/game/game_flow/room_change/game_phases_f1.c:26 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gBootInfoRecord` |
| src/game/game_flow/room_change/game_phases_f1.c:44 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `o`, `i`, `slot`, `scenario` |
| src/game/game_flow/room_change/game_phases_f1.c:53 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `D_002F88D0` |
| src/game/game_flow/room_change/game_phases_f1.c:60 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `SuspendedGame_Restore();` |
| src/game/game_flow/room_change/game_phases_f1.c:68 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `playerCount`, `difficulty`, `scenario`, `scenario`, `playerCharacter`, `playerCostume`, `playerModel`, `o` and 9 more |
| src/game/game_flow/room_change/game_phases_f1.c:113 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `timer`, `return`, `unkB` |
| src/game/game_flow/room_change/game_phases_f1.c:130 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `clr_shell_work();` |
| src/game/game_flow/room_change/game_task.c:28 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gPhaseRanTwice` |
| src/game/game_flow/room_change/game_task.c:58 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gPhaseRanTwice` |
| src/game/game_flow/room_change/game_task.c:142 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gPhaseRanTwice`, `again` |
| src/game/game_flow/room_change/game_task.c:181 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `timer` |
| src/game/game_flow/room_change/game_task.c:200 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `D_0023BE98`, `unk19` |
| src/game/game_flow/room_change/game_task_f1.c:32 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkB` |
| src/game/game_flow/room_change/game_task_f1.c:41 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_00306659` |
| src/game/game_flow/room_change/result_screen_draw_event_list.c:14 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `pos`, `item`, `i`, `x`, `y`, `end`, `name`, `text` and 1 more |
| src/game/game_flow/room_change/result_screen_draw_stats_page.c:41 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `ScreenSprites_Draw(D_006D9C50, 5, 0xFFB712FF, 0);` |
| src/game/game_flow/room_change/result_screen_draw_stats_page.c:150 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (i < 6) {` |
| src/game/game_flow/room_change/results_f1.c:120 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `ScreenSprites_Draw(D_006D96A0, 8, -1, 0);` |
| src/game/game_flow/room_change/results_players_f1.c:45 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `set_active_font_no_shadow(1);` |
| src/game/game_flow/room_change/results_players_f1.c:110 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `lineB`, `i`, `3`, `nameA` |
| src/game/game_flow/room_change/results_players_f1.c:245 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `set_active_font_no_shadow(0);` |
| src/game/game_flow/room_change/results_players_f1.c:400 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `9` |
| src/game/game_flow/room_change/results_players_f1.c:639 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `9` |
| src/game/items/inventory/inventory.c:486 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 disabled_feature_query_zero(s32 id);` |
| src/game/items/inventory/inventory.c:512 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (disabled_feature_query_zero(0x4E) != 0) {` |
| src/game/items/inventory/item_swap_and_health_effects.c:182 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `0x40` |
| src/game/items/inventory/item_swap_and_health_effects.c:188 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `0x40` |
| src/game/items/inventory/item_swap_and_health_effects.c:200 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (disabled_feature_query_zero(0x4E) != 0) {` |
| src/game/items/inventory/item_swap_and_health_effects.c:271 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (disabled_feature_query_zero(0x4E) != 0) {` |
| src/game/not_sorted_yet/actor_model_works_and_particles.c:176 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `x`, `yz` |
| src/game/not_sorted_yet/camera_view_and_small_jobs.c:101 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gChoiceCursorWidths` |
| src/game/not_sorted_yet/camera_view_and_small_jobs.c:118 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `width` |
| src/game/not_sorted_yet/camera_view_and_small_jobs.c:123 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `width`, `width` |
| src/game/not_sorted_yet/character_common_work.c:176 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `return` |
| src/game/not_sorted_yet/item_use_and_interaction_jobs.c:333 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0` |
| src/game/not_sorted_yet/job_claim_spot_and_queue_reaction_f1.c:110 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `Actor_QueueReaction(p, 0);` |
| src/game/not_sorted_yet/motions_shots_and_room_part_tasks.c:1225 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `sprintf(text, (char *)D_00709CB0, get_interaction_prompt_str` |
| src/game/not_sorted_yet/place_actor_from_scene_record.c:458 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SHARED_MOTIONS(o) FIELD(o, u8, CHR(0xB99))` |
| src/game/not_sorted_yet/pose_works_rise_and_fall.c:32 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gFallingPoseAccel` |
| src/game/not_sorted_yet/pose_works_rise_and_fall.c:130 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `out`, `out`, `out` |
| src/game/not_sorted_yet/prompt_jobs_and_helpers.c:1026 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `Actor_QueueReaction(p, 0);` |
| src/game/not_sorted_yet/task_pool_room_sound_and_camera_control.c:881 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `unkBD` |
| src/game/other_characters/command_steps/command_steps_f1.c:287 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (n->demoTimer == 0x12) {` |
| src/game/partner_ai/choosing_a_goal.c:708 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define RIGHT_STICK 0xFA8` |
| src/game/partner_ai/fighting_plans_f2.c:90 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `py`, `pz` |
| src/game/partner_ai/fighting_plans_f2.c:97 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define py (&at.y)` |
| src/game/partner_ai/finding_the_way.c:406 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `rv` |
| src/game/partner_ai/finding_the_way.c:438 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define rv (&gWorldState.roomVariant[id])` |
| src/game/partner_ai/finding_the_way.c:973 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r` |
| src/game/partner_ai/finding_the_way.c:1214 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `k`, `128` |
| src/game/partner_ai/going_to_other_rooms.c:448 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `type` |
| src/game/partner_ai/picking_up_items.c:115 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `#define CARRIED_ITEMS 8` |
| src/game/partner_ai/places_and_zones.c:199 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `rv`, `np` |
| src/game/partner_ai/places_and_zones.c:227 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define rv (&gWorldState.roomVariant[room])` |
| src/game/partner_ai/places_and_zones.c:319 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `pl` |
| src/game/partner_ai/places_and_zones.c:372 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define pl (&gPartnerRooms[room].places)` |
| src/game/partner_ai/weapons.c:965 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `i`, `n`, `best`, `rank`, `dist`, `c`, `slots` |
| src/game/player/char_update_hanging_bones_f1.c:39 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `ids`, `ids` |
| src/game/player/face_update_eyes.c:51 | `#if !defined(VERSION_F1_PAL) && !defined(VERSION_F1_US)` | File 1 JP, File 2 JP, File 2 US, File 2 PAL | `k` |
| src/game/player/face_update_eyes.c:62 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `k` |
| src/game/player/held_by_gamma_hunter.c:34 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `kOneTenth` |
| src/game/player/hurt/hurt_blown_away.c:96 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `by`, `break`, `by`, `break` |
| src/game/player/movement/action_checks.c:675 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `if (o->type == ACTOR_TYPE_PLAYER && !o->isNpc) {` |
| src/game/player/player.c:1442 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `nv` |
| src/game/player/player.c:1445 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `0` |
| src/game/player/player.c:1704 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `nv`, `virus` |
| src/game/player/player.c:2993 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `if (o->unkBD0 \|\| D_0048C01D[0]) {` |
| src/game/player/player.c:3609 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `if (gGame.msgPlaying != 0 \|\| gGame.unkBD != 0) {` |
| src/game/player/player.c:3728 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `memset((u8 *)o + 0xB34, 0, 0x18);` |
| src/game/player/player_4.c:1054 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `state`, `operation`, `targetRoom`, `delaySeconds` |
| src/game/player/player_become_zombie.c:52 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `if (!(o->status & 4) && !(o->flags & 0x20000000)) {` |
| src/game/player/player_npc_pool.c:211 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_006E7C50` |
| src/game/player/player_npc_pool.c:294 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad`, `drift`, `PalNpcEyes`, `drift`, `drift`, `drift` |
| src/game/player/player_npc_pool.c:730 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0`, `0` |
| src/game/player/player_room_start.c:634 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0x400000`, `0xFFBFFFFF` |
| src/game/rooms/collision/collision.c:1064 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `out`, `v`, `k`, `face`, `edge`, `kind`, `res`, `nface` and 11 more |
| src/game/rooms/objects/grid_constrain_move_f1.c:43 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `i`, `cell`, `dir`, `p`, `q`, `e`, `d0`, `lim` and 25 more |
| src/game/scripts/scripts.c:363 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `n`, `v`, `0` |
| src/game/scripts/scripts_11_f2.c:469 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `z`, `v`, `b`, `z` and 4 more |
| src/game/scripts/scripts_11_f2.c:1184 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `z`, `v`, `b`, `z` and 4 more |
| src/game/scripts/scripts_2.c:1052 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a0`, `a1`, `a2`, `D_0048B5B0` and 1 more |
| src/game/scripts/scripts_f2.c:1146 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a0`, `a1`, `a2`, `0` |
| src/game/scripts/scripts_f2.c:1178 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a0`, `a1`, `a2`, `0` |
| src/game/scripts/scripts_room_script_online.c:397 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `kind`, `n`, `on`, `break` and 3 more |
| src/game/scripts/scripts_room_script_online.c:461 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `shared`, `n`, `on`, `0` |
| src/game/scripts/scripts_room_script_online.c:601 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a`, `k`, `p`, `0` and 12 more |
| src/game/scripts/scripts_room_script_online.c:837 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q`, `a0`, `a1`, `a2`, `a0`, `a1`, `a2`, `0` |
| src/game/talk/speech/speech.c:538 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (gGame.playerNo != gPlayers[j].kind && gPlayers[j].active` |
| src/game/talk/speech/speech.c:1065 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SPEECH_TWO_BYTES(p) ((classify_font_char_span(p) & 3` |
| src/game/talk/speech/speech_update_f1.c:18 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SPEECH_TWO_BYTES(p) ((classify_font_char_span(p) & 3` |
| src/game/talk/speech/speech_update_f1.c:89 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `3` |
| src/game/talk/speech/spk_text_and_history.c:98 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `remove_text_bank_messages(t->unkE, t->unk12);` |
| src/menus/character_select/scores_stats_and_restore.c:684 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define SCORE_NETWORK 0` |
| src/menus/character_select/scores_stats_and_restore.c:1406 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `memcpy(gEnemyGroupsGone, gSuspendedGame.unkF28, 0x20);` |
| src/menus/character_select/scores_stats_and_restore.c:1512 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define LATE(x) ((x) + 0x10)` |
| src/menus/character_select/scores_stats_and_restore.c:1623 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `bits` |
| src/menus/character_select/scores_stats_and_restore.c:1628 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (g->unk117A[i] & (1 << j)) {` |
| src/menus/character_select/scores_stats_and_restore.c:1737 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `g->unk117A[i] \|= (u16)(1 << j);` |
| src/menus/character_select/scores_stats_and_restore.c:1760 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `o`, `3` |
| src/menus/character_select/scores_stats_and_restore.c:1818 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `}` |
| src/menus/collection/collection_f1.c:48 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_0054D5A0`, `D_0054D660`, `D_0054D680`, `D_0054D560`, `D_0054D580`, `D_0054D5A0`, `D_0054D5C0`, `D_0054D5E0` and 5 more |
| src/menus/collection/collection_f1.c:377 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `create_text_message_unless_suppressed(0, 0x140, 0x2A, 1, 0x1` |
| src/menus/collection/collection_f1.c:730 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `char **get_records_page_labels(void);` |
| src/menus/collection/collection_f1.c:756 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:770 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:792 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `set_active_font_cursor_xy(gRecordsTextPlaces[6].x, gRecordsT` |
| src/menus/collection/collection_f1.c:798 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gUsRecordLabelPlaces`, `gUsRecordLabels` |
| src/menus/collection/collection_f1.c:819 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text`, `x` |
| src/menus/collection/collection_f1.c:853 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:861 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `n` |
| src/menus/collection/collection_f1.c:892 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `5` |
| src/menus/collection/collection_f1.c:900 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text`, `i`, `5`, `x`, `y`, `n` |
| src/menus/collection/collection_f1.c:2206 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `Title_DrawColourGrid();` |
| src/menus/collection/collection_f1.c:2237 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `Title_DrawColourGrid();` |
| src/menus/collection/collection_f1.c:2463 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void PatchLoadinDNAS_Init(void);` |
| src/menus/collection/collection_f1.c:2572 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step` |
| src/menus/collection/collection_f1.c:2593 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step`, `break` |
| src/menus/collection/collection_f1.c:2644 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 10:` |
| src/menus/collection/collection_f1.c:2669 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `set_active_font_no_shadow(1);` |
| src/menus/collection/collection_f1.c:2712 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `set_active_font_no_shadow(0);` |
| src/menus/collection/collection_f1.c:3945 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:3961 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4350 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4456 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4485 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r`, `y`, `r`, `y` |
| src/menus/collection/collection_f1.c:4521 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4616 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `page`, `scroll`, `step`, `break` |
| src/menus/collection/collection_f1.c:4670 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `break` |
| src/menus/collection/collection_f1.c:4806 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:4810 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:5139 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:5170 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:5188 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `id` |
| src/menus/collection/collection_f1.c:5203 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/collection/collection_f1.c:5562 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk0`, `seen`, `unk239C`, `PalSave` |
| src/menus/collection/collection_f1.c:5578 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `i` |
| src/menus/collection/collection_f1.c:5584 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `PAL_SAVE->seen[(u32)bit >> 5] \|= 1 << (bit & 0x1F);` |
| src/menus/collection/collection_f2.c:131 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `name` |
| src/menus/collection/collection_f2.c:147 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `queue`, `queue`, `name`, `buf`, `listFile`, `size` |
| src/menus/collection/collection_f2.c:393 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `waitFrames`, `w`, `break` |
| src/menus/collection/collection_f2.c:443 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `return` |
| src/menus/collection/collection_f2.c:448 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `free_image_buffer();` |
| src/menus/collection/collection_f2.c:499 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `break`, `break`, `break` |
| src/menus/collection/collection_f2.c:698 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (i + 1 >= 97 && i + 1 < 117) {` |
| src/menus/collection/collection_f2.c:1097 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `lines` |
| src/menus/collection/collection_f2.c:1105 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `lines` |
| src/menus/collection/collection_f2.c:1703 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0x10000008`, `0`, `0`, `0x51000008`, `0xE`, `0`, `0x3F`, `6` and 11 more |
| src/menus/collection/collection_subtitles_f2.c:24 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define WORK_MEMORY gOptionsWorkMemory[0]` |
| src/menus/collection/collection_subtitles_f2.c:258 | `#ifdef VERSION_F2_US` | File 2 US | `void MovieSubtitles_RunFrame(void) {` |
| src/menus/collection/collection_subtitles_f2.c:316 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `entry` |
| src/menus/collection/collection_subtitles_f2.c:352 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `D_0034363F`, `note`, `note`, `halfRate`, `0`, `0`, `halfRate`, `0` and 1 more |
| src/menus/collection/lists_f2.c:16 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `#define RECORDS_NEXT PAD_OK` |
| src/menus/collection/lists_f2.c:899 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `draw_text_at_cursor(func_001C1EC0(s->file[s->cur]));` |
| src/menus/collection/lists_f2.c:912 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_font_square_size(0x16);` |
| src/menus/collection/lists_f2.c:930 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(1);` |
| src/menus/collection/lists_f2.c:935 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/collection/lists_f2.c:972 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_active_font_packed_rgba(D_00569FC8[0]);` |
| src/menus/collection/lists_f2.c:1509 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `draw_text_at_cursor(func_001C1EC0(s->file[s->cur]));` |
| src/menus/collection/lists_f2.c:1522 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_font_square_size(0x16);` |
| src/menus/collection/lists_f2.c:1540 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(1);` |
| src/menus/collection/lists_f2.c:1545 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/collection/lists_f2.c:1694 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/collection/lists_f2.c:1702 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/collection/lists_f2.c:1712 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `px`, `py`, `2` |
| src/menus/collection/lists_f2.c:1815 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (s->f2_unk8B64 == 0) {` |
| src/menus/collection/lists_f2.c:1864 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `draw_text_at_cursor(func_001C1EC0(s->file[s->cur]));` |
| src/menus/collection/lists_f2.c:1877 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_font_square_size(0x16);` |
| src/menus/collection/lists_f2.c:1895 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(1);` |
| src/menus/collection/lists_f2.c:1900 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/collection/lists_f2.c:2015 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `lines`, `px`, `k`, `py`, `who` |
| src/menus/collection/lists_f2.c:2029 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/collection/lists_f2.c:2036 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/collection/lists_f2.c:2045 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `px`, `py`, `2` |
| src/menus/collection/lists_f2.c:2085 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `ty`, `tx` |
| src/menus/collection/lists_f2.c:2758 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `unk190` |
| src/menus/collection/lists_f2.c:2765 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `if (D_003137B1[0] >= 2)` |
| src/menus/collection/lists_f2.c:2772 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `itemCount`, `extended` |
| src/menus/collection/lists_f2.c:2794 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sub` |
| src/menus/collection/lists_f2.c:2807 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `release_assets_by_key_range(0, 10);` |
| src/menus/collection/lists_f2.c:2817 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `break` |
| src/menus/collection/lists_f2.c:2859 | `#ifdef VERSION_F2_US` | File 2 US | `set_text_no_shadow(1);` |
| src/menus/collection/lists_f2.c:2907 | `#ifdef VERSION_F2_US` | File 2 US | `set_text_no_shadow(0);` |
| src/menus/collection/lists_f2.c:3034 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `break`, `break`, `break`, `break`, `break`, `break`, `break` |
| src/menus/collection/lists_f2.c:3255 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define ADJUST_MAX 16` |
| src/menus/collection/lists_f2.c:3602 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `void draw_menu_pictures_at_depth(Item12 *t, s32 n, u32 color` |
| src/menus/collection/lists_f2.c:3633 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `pw`, `px`, `part`, `white` |
| src/menus/collection/lists_f2.c:3643 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `continue` |
| src/menus/collection/lists_f2.c:3652 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `part`, `id`, `0x10`, `w`, `id`, `0x10`, `w`, `id` and 2 more |
| src/menus/collection/lists_f2.c:3677 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (k >= 0x18 && k < 0x1C) {` |
| src/menus/collection/lists_f2.c:3687 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `k`, `40`, `part`, `id`, `pw`, `pw`, `white`, `h` and 8 more |
| src/menus/collection/lists_f2.c:3778 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define SHOWN_X(v) (-((v) / 2))` |
| src/menus/collection/lists_f2.c:4039 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `Title_DrawColourGrid();` |
| src/menus/collection/lists_f2.c:4069 | `#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `Title_DrawColourGrid();` |
| src/menus/collection/lists_f2.c:4214 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `unk190` |
| src/menus/collection/lists_f2.c:4243 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `x`, `y`, `i`, `box`, `w`, `size`, `msg`, `p` and 41 more |
| src/menus/collection/lists_f2.c:4776 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gRestartLanguageLetters`, `gOptionsLanguage` |
| src/menus/collection/lists_f2.c:4807 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gRestartWords`, `gRestartWords` |
| src/menus/collection/lists_f2.c:5978 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line + 8], D_0056C750, get_character_firs` |
| src/menus/collection/lists_f2.c:5985 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line + 9], D_0056C790, get_character_firs` |
| src/menus/collection/lists_f2.c:5993 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line], D_0056C7D0, get_character_first_na` |
| src/menus/collection/lists_f2.c:6001 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line + 8], D_0056C800, get_character_firs` |
| src/menus/collection/lists_f2.c:6008 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line + 9], D_0056C840, get_character_firs` |
| src/menus/collection/lists_f2.c:6016 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[line], D_0056C880, get_character_first_na` |
| src/menus/collection/lists_f2.c:6025 | `#ifdef VERSION_F2_US` | File 2 US | `dist` |
| src/menus/collection/lists_f2.c:6090 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[1], D_0056C8D8, func_001C1EC0(id));` |
| src/menus/collection/lists_f2.c:6103 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[6], D_0056C900, get_character_first_name(` |
| src/menus/collection/lists_f2.c:6110 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[7], D_0056C930, get_character_first_name(` |
| src/menus/collection/lists_f2.c:6117 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[8], D_0056C960, get_character_first_name(` |
| src/menus/collection/lists_f2.c:6172 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CA90[n], D_0056C9F0, a, func_00350CE0(id));` |
| src/menus/collection/lists_f2.c:6220 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `sprintf(D_0056CB90, D_0056C8D8, a);` |
| src/menus/collection/lists_f2.c:7056 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define TMP_FIELD(ptr, field) tmp.field` |
| src/menus/collection/lists_f2.c:7110 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `5` |
| src/menus/collection/lists_f2.c:7127 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `17` |
| src/menus/collection/lists_f2.c:7135 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `vis` |
| src/menus/collection/lists_f2.c:7142 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `vis` |
| src/menus/collection/lists_f2.c:7388 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `y`, `w`, `i`, `tmp`, `color`, `d`, `page`, `x` and 7 more |
| src/menus/collection/lists_f2.c:7442 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `5` |
| src/menus/collection/lists_f2.c:7463 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `17` |
| src/menus/collection/lists_f2.c:7471 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `vis` |
| src/menus/collection/lists_f2.c:7478 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `vis` |
| src/menus/collection/listscreen_f2.c:420 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `strcpy(buf, localize_file_name(D_0056BC40));` |
| src/menus/collection/listscreen_f2.c:1169 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `2` |
| src/menus/collection/listscreen_f2.c:1238 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `2` |
| src/menus/collection/listscreen_f2.c:1398 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `conv` |
| src/menus/collection/listscreen_f2.c:1454 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `Text_WidenToDoubleByte(text, conv);` |
| src/menus/collection/listscreen_f2.c:2067 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sprintf(buf, gShopTwoTexts, SHOP_TEXT(kShopBgmPlaying, 18)[0` |
| src/menus/collection/listscreen_f2.c:2329 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sprintf(buf, gShopTwoTexts, SHOP_TEXT(kShopPlaying, 9)[0], S` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:43 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `line`, `ty`, `dst`, `start`, `len`, `entry`, `i`, `end` and 32 more |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:52 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `chars` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:68 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `pos` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:114 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `src`, `line`, `dst`, `chars`, `pos`, `chars` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:535 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0xFF` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:643 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gListTabPlaces`, `gListTabLabelWidths` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:655 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `s`, `q`, `id`, `count`, `k`, `i`, `j`, `ys` and 1 more |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:677 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pw`, `px`, `x`, `lang`, `place` |
| src/menus/inventory_map_and_files/file_reader_page_f1.c:689 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `i`, `pw`, `px`, `count`, `s`, `k`, `lang`, `place` and 6 more |
| src/menus/inventory_map_and_files/files_and_map.c:136 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `bg`, `vtbp`, `b`, `q`, `e`, `w`, `ofs`, `h` and 12 more |
| src/menus/inventory_map_and_files/files_and_map.c:299 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataEntries`, `gMapPictureMemory` |
| src/menus/inventory_map_and_files/files_and_map.c:316 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `r` |
| src/menus/inventory_map_and_files/files_and_map.c:327 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r` |
| src/menus/inventory_map_and_files/files_and_map.c:346 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r2`, `old`, `old`, `old`, `hdr`, `file` |
| src/menus/inventory_map_and_files/files_and_map.c:394 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r2` |
| src/menus/inventory_map_and_files/files_and_map.c:447 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `r2` |
| src/menus/inventory_map_and_files/files_and_map.c:735 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataEnd`, `gScreenDataFree` |
| src/menus/inventory_map_and_files/files_and_map.c:748 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataFree` |
| src/menus/inventory_map_and_files/files_and_map.c:776 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataSizes`, `gLoadTextMemory`, `D_0023BFCC`, `D_0023BFC8`, `D_0023BFC8`, `D_0023BFC8`, `D_0023BFC8` |
| src/menus/inventory_map_and_files/files_and_map.c:871 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gMenuInputPad` |
| src/menus/inventory_map_and_files/files_and_map.c:874 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `c`, `m`, `m`, `c`, `gMenuInputPad`, `held`, `held`, `repeat` and 6 more |
| src/menus/inventory_map_and_files/files_and_map.c:999 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define OPTIONS_PAGE_ALLOWED (disabled_feature_query_zero(0x` |
| src/menus/inventory_map_and_files/files_and_map_3.c:964 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ADJUST_LIMIT 16` |
| src/menus/inventory_map_and_files/files_and_map_3.c:1339 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedFile` |
| src/menus/inventory_map_and_files/files_and_map_3.c:1378 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gSuspendedFile` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:33 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `#define V200_RECORD 0x31E728` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:134 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `src0`, `src1`, `src2` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:142 | `#elif defined(VERSION_F1_US_V2_00)` | File 1 US v2.00 | `src0`, `src1`, `src2`, `src2` |
| src/menus/inventory_map_and_files/files_and_map_f1.c:161 | `#ifdef VERSION_F1_US_V2_00` | File 1 US v2.00 | `blocks`, `r`, `other`, `other`, `r`, `blocks`, `src0`, `src1` and 1 more |
| src/menus/inventory_map_and_files/files_and_map_f1.c:188 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `h`, `base` |
| src/menus/inventory_map_and_files/gameplay_ui_update_dispatch_f2.c:38 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (disabled_feature_query_zero(0x54) == 0 && get_session_mo` |
| src/menus/inventory_map_and_files/item_icon_uploads.c:101 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `#define HAS_ROOM_MAPS (scenario_silences_map_close() == 0)` |
| src/menus/inventory_map_and_files/item_icon_uploads.c:149 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `room` |
| src/menus/inventory_map_and_files/item_icon_uploads.c:273 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `room` |
| src/menus/inventory_map_and_files/item_menu_control.c:642 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `sel`, `p` |
| src/menus/inventory_map_and_files/item_menu_control.c:671 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gItemModelShownFlag` |
| src/menus/inventory_map_and_files/item_menu_control.c:915 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gItemModelShownFlag`, `return`, `gItemModelShownFlag` |
| src/menus/inventory_map_and_files/item_menu_control.c:989 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gItemCellA`, `unk306B` |
| src/menus/inventory_map_and_files/item_menu_fill_cells.c:28 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `p`, `i`, `cell`, `items`, `hidden`, `p`, `cell`, `hidden` and 11 more |
| src/menus/inventory_map_and_files/item_menu_fill_cells.c:40 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `more` |
| src/menus/inventory_map_and_files/item_menu_fill_cells.c:58 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `more`, `itemCount` |
| src/menus/inventory_map_and_files/item_message_files_f1.c:78 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0`, `0` |
| src/menus/inventory_map_and_files/item_message_files_f1.c:303 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `1` |
| src/menus/inventory_map_and_files/item_notice_f1.c:234 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gItemNoticeNameFormat`, `gItemNoticeItemFormat` |
| src/menus/inventory_map_and_files/item_notice_f1.c:238 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gItemNoticeTag`, `gItemNoticeItemTag`, `gItemNoticeLineFormat` |
| src/menus/inventory_map_and_files/item_notice_f1.c:255 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `labelBuf`, `itemName`, `fitBuf`, `playerName` |
| src/menus/inventory_map_and_files/item_notice_f1.c:363 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `len`, `textX` |
| src/menus/inventory_map_and_files/item_notice_f1.c:376 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `len`, `textX` |
| src/menus/inventory_map_and_files/item_notice_f1.c:402 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `len`, `textX` |
| src/menus/inventory_map_and_files/item_notice_f1.c:415 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `len`, `textX` |
| src/menus/inventory_map_and_files/item_screen_control.c:330 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `close` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:19 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s32 measure_text_width();` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:122 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gScreenDataEntries` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:147 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_00720AA4`, `D_00720AAC`, `D_00720AB0`, `D_00720AB4`, `D_00720AE4`, `aligned`, `gImagePacketBase`, `aligned` and 1 more |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:187 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `end` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:222 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0x3F` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:246 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `D_00720B34`, `D_00720B38`, `D_00720B3C`, `D_00720B40`, `aligned`, `D_00720B44`, `aligned`, `D_00720B48` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:284 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `end` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:314 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `0x3F` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:599 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `label`, `len` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:638 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `label`, `label`, `len` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:741 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3077` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:753 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3077` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:766 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3077` |
| src/menus/inventory_map_and_files/item_screen_icons_f1.c:815 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk3077` |
| src/menus/inventory_map_and_files/loading_text_show_f1.c:18 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gLoadTextMemory` |
| src/menus/inventory_map_and_files/loading_text_show_f1.c:51 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `speakerGlyphs` |
| src/menus/inventory_map_and_files/loading_text_show_f1.c:80 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `expand_glyph_pictures(w->speaker, (u8 *)w->speakerGlyphs);` |
| src/menus/inventory_map_and_files/loading_text_show_f1.c:107 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `expand_glyph_pictures(w->speaker, (u8 *)w->speakerGlyphs);` |
| src/menus/inventory_map_and_files/map_doors_draw.c:81 | `#if !defined(VERSION_F2) && !defined(VERSION_F1_PAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00 | `continue` |
| src/menus/inventory_map_and_files/map_screen_control.c:46 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define MAP_CLOSE_BUTTON 0x200` |
| src/menus/inventory_map_and_files/map_screen_draw.c:136 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `legendX`, `legendW`, `word`, `wide`, `col` |
| src/menus/inventory_map_and_files/map_screen_draw.c:279 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `n` |
| src/menus/inventory_map_and_files/map_screen_draw.c:293 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `legendX`, `legendW`, `10`, `ui`, `legendX`, `col`, `legendW`, `wide` and 3 more |
| src/menus/inventory_map_and_files/menu_border_f1.c:79 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gItemUseLineFormatUs` |
| src/menus/inventory_map_and_files/menu_border_f1.c:115 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `sprintf(D_00720890, gItemUseLineFormatUs, get_inventory_acti` |
| src/menus/inventory_map_and_files/menu_draw_item_page_text_f1.c:16 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define PAL_INFO_TEXT_X 0x98` |
| src/menus/inventory_map_and_files/menu_draw_item_page_text_f1.c:161 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `draw_text_at_cursor(D_0070DDB8);` |
| src/menus/inventory_map_and_files/menu_draw_player_items_f1.c:21 | `#if defined(VERSION_F1_PAL) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `i`, `o`, `p`, `light`, `e`, `s`, `color` |
| src/menus/inventory_map_and_files/menu_open_f1.c:81 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `return` |
| src/menus/inventory_map_and_files/menu_setup_and_item_actions.c:113 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `flSetRenderState(RS_TEX_FILTER, 0);` |
| src/menus/inventory_map_and_files/menu_setup_and_item_actions.c:156 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `flSetRenderState(RS_TEX_FILTER, 0x10000);` |
| src/menus/results/offline_screens_f2.c:47 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `char *localize_file_name(char *name);` |
| src/menus/results/results_f1.c:269 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `set_active_font_no_shadow(1);` |
| src/menus/results/results_f1.c:327 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `1800`, `seconds` |
| src/menus/results/results_f1.c:480 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `set_active_font_no_shadow(0);` |
| src/menus/results/results_f2.c:119 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `color`, `factPlace` |
| src/menus/results/results_f2.c:183 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `k`, `8`, `x`, `y`, `x`, `8`, `x0`, `y0` and 3 more |
| src/menus/results/results_f2.c:228 | `#ifndef NETFRONT_REGIONAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `w` |
| src/menus/results/results_f2.c:256 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `set_text_no_shadow(1);` |
| src/menus/results/results_f2.c:293 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `1800`, `seconds` |
| src/menus/results/results_f2.c:426 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Frame_RunSystemFrames(3);` |
| src/menus/results/results_f2.c:431 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/results/results_f2.c:585 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `6` |
| src/menus/results/results_f2.c:599 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p8` |
| src/menus/results/results_f2.c:614 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_active_font_cursor_xy(pos->x, pos->y);` |
| src/menus/results/results_f2.c:718 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `sprintf(text, gResultsPointsFmt, gResultsPointsTotal[0], ((c` |
| src/menus/results/results_f2.c:748 | `#ifndef NETFRONT_REGIONAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `w` |
| src/menus/results/sgltext.c:32 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gOptionsLanguage`, `D_00206A50`, `p`, `SpritePairs`, `D_0072B320`, `D_0072B32C`, `D_0072B340`, `D_0072B360` |
| src/menus/results/sgltext.c:460 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `name` |
| src/menus/results/sgltext.c:471 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_0083B600, D_00206A50[gOptionsLanguage[0]]);` |
| src/menus/results/sgltext.c:482 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `func_006AF590();` |
| src/menus/results/sgltext.c:508 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text`, `n`, `notes`, `unk90` |
| src/menus/results/sgltext.c:550 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `texts` |
| src/menus/results/sgltext.c:572 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `texts` |
| src/menus/results/sgltext.c:658 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `title`, `v` |
| src/menus/results/sgltext.c:669 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `w`, `title`, `v`, `w`, `v`, `x` |
| src/menus/results/sgltext.c:750 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `qp`, `w`, `w`, `tex` |
| src/menus/title_screen/objmot_f2.c:178 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `inv` |
| src/menus/title_screen/objmot_f2.c:773 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `data` |
| src/menus/title_screen/objmot_f2.c:796 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `data` |
| src/menus/title_screen/objmot_f2.c:813 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `decode_motion_groups_20(head, o->motions[0], data, size, 0);` |
| src/menus/title_screen/objmot_f2.c:822 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0x28` |
| src/menus/title_screen/objmot_f2.c:1134 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `break` |
| src/menus/title_screen/objmot_f2.c:1142 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `failed` |
| src/menus/title_screen/objmot_f2.c:1164 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `0`, `1` |
| src/menus/title_screen/own1_f2.c:36 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `unk0` |
| src/menus/title_screen/own1_f2.c:229 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `unregister_render_callback(draw_scrolling_menu_background);` |
| src/menus/title_screen/own1_f2.c:532 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `y0`, `x1`, `y1`, `p0`, `p1`, `p2`, `p3` |
| src/menus/title_screen/own1_f2.c:542 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `n` |
| src/menus/title_screen/own1_f2.c:549 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c`, `c`, `c`, `c` |
| src/menus/title_screen/own1_f2.c:591 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `y0`, `x1`, `y1`, `c` |
| src/menus/title_screen/own1_f2.c:601 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `n` |
| src/menus/title_screen/own1_f2.c:645 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own1_f2.c:679 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `y0`, `x1`, `y1`, `c` |
| src/menus/title_screen/own1_f2.c:686 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `n` |
| src/menus/title_screen/own1_f2.c:728 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own1_f2.c:747 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own1_f2.c:779 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `y0`, `x1`, `y1`, `c` |
| src/menus/title_screen/own1_f2.c:786 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `n` |
| src/menus/title_screen/own1_f2.c:828 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own1_f2.c:847 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `r`, `r`, `r`, `r`, `c` |
| src/menus/title_screen/own2_f2.c:90 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define PACKET_WORD(at) *p++` |
| src/menus/title_screen/own2_f2.c:104 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/own2_f2.c:139 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/own2_f2.c:159 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/own2_f2.c:190 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/own2_f2.c:194 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `p`, `right`, `8`, `p`, `p` |
| src/menus/title_screen/stubs_f2.c:96 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Frame_RunSystemFrames(3);` |
| src/menus/title_screen/title.c:21 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define SCREEN_MORE 8` |
| src/menus/title_screen/title.c:87 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define START_SOUND 0x20` |
| src/menus/title_screen/title.c:92 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `#define MENU_LEAVE_TIME 0x32` |
| src/menus/title_screen/title.c:147 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `void reserve_image_buffer(void);` |
| src/menus/title_screen/title.c:167 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `reserve_image_buffer();` |
| src/menus/title_screen/title.c:172 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `load_online_overlay(1);` |
| src/menus/title_screen/title.c:177 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `load_start_sound_bank();` |
| src/menus/title_screen/title.c:228 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `set_text_no_shadow(0);` |
| src/menus/title_screen/title.c:478 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s`, `color`, `x` |
| src/menus/title_screen/title.c:601 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `DrawPicCentred(w->tex[gPressStartTexId[0]], &s, &gTitleSprit` |
| src/menus/title_screen/title.c:748 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `Title_CheckButtonCode(w);` |
| src/menus/title_screen/title.c:823 | `#if defined(VERSION_F2_PAL) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 PAL | `timer`, `gPictureAt50Hz` |
| src/menus/title_screen/title.c:1077 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `step` |
| src/menus/title_screen/title.c:1313 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `void draw_menu_caption(void);` |
| src/menus/title_screen/title.c:1351 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `color`, `visible`, `color`, `visible`, `x` |
| src/menus/title_screen/title.c:1424 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `color`, `visible`, `color`, `visible` |
| src/menus/title_screen/title.c:1469 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `break` |
| src/menus/title_screen/title.c:1478 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `draw_menu_caption();` |
| src/menus/title_screen/title.c:1771 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `x` |
| src/menus/title_screen/title.c:1779 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `x` |
| src/menus/title_screen/title.c:1816 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `draw_menu_caption();` |
| src/menus/title_screen/title.c:1991 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `gOptionsScenario`, `gSuspendedScenario` |
| src/menus/title_screen/title.c:2095 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `static void go_to_character_step(SelectWork *s);` |
| src/menus/title_screen/title.c:2105 | `#if defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `gOptionsScenario` |
| src/menus/title_screen/title.c:2116 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `files` |
| src/menus/title_screen/title.c:2124 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `gOptionsScenario` |
| src/menus/title_screen/title.c:2127 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `buf`, `files`, `i` |
| src/menus/title_screen/title.c:2138 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `sprintf(name, D_00556B90, *files);` |
| src/menus/title_screen/title.c:2147 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `files++;` |
| src/menus/title_screen/title.c:2342 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void PatchLoadinDNAS_Init(void);` |
| src/menus/title_screen/title.c:2372 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `buf`, `y`, `i`, `text`, `s`, `s` |
| src/menus/title_screen/title.c:2383 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `y` |
| src/menus/title_screen/title.c:2413 | `#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)` | File 1 JP, File 2 JP, File 2 US, File 2 PAL | `gHasSuspendedGame`, `resume` |
| src/menus/title_screen/title.c:2423 | `#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)` | File 1 JP, File 2 JP, File 2 US, File 2 PAL | `gHasSuspendedGame` |
| src/menus/title_screen/title.c:2434 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pal_unk8570`, `gHasSuspendedGame` |
| src/menus/title_screen/title.c:2443 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `state` |
| src/menus/title_screen/title.c:2449 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `gOptionsScenario`, `gOptionsScenario`, `gHasSuspendedGame`, `suspended`, `sel`, `state`, `sel`, `timer` and 3 more |
| src/menus/title_screen/title.c:2489 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gHasSuspendedGame`, `resume`, `suspended`, `state`, `timer`, `sel`, `sel`, `sel` and 6 more |
| src/menus/title_screen/title.c:2537 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `resume`, `suspended`, `resume`, `resume`, `suspended`, `state`, `sel`, `timer` |
| src/menus/title_screen/title.c:2559 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `y`, `text`, `i`, `5`, `0x14`, `break` |
| src/menus/title_screen/title.c:2654 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | `scenario`, `file` |
| src/menus/title_screen/title.c:2734 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `suspended`, `state`, `sel`, `state`, `sel`, `timer`, `state`, `sel` and 2 more |
| src/menus/title_screen/title.c:2781 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if ((s->state > 0 && s->state < 6) \|\| s->state == 20) {` |
| src/menus/title_screen/title.c:2805 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `clear_frame_callbacks();` |
| src/menus/title_screen/title.c:2995 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad0`, `itemBits`, `pad4F0`, `file`, `pad964`, `fileBits` |
| src/menus/title_screen/title.c:3183 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `cur` |
| src/menus/title_screen/title.c:3229 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void go_to_character_step(SelectWork *s);` |
| src/menus/title_screen/title.c:3235 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void draw_scenario_step(SelectWork *s);` |
| src/menus/title_screen/title.c:3440 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `register_unique_render_callback_up(draw_scenario_step);` |
| src/menus/title_screen/title.c:3545 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_scenario_step);` |
| src/menus/title_screen/title.c:3574 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `static` |
| src/menus/title_screen/title.c:3797 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL | - |
| src/menus/title_screen/title.c:3799 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `t`, `tmp`, `buf`, `e`, `lines`, `file`, `s`, `i` and 2 more |
| src/menus/title_screen/title.c:3885 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `itemCount`, `break`, `return` |
| src/menus/title_screen/title.c:3912 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `i`, `itemCount`, `break`, `return` |
| src/menus/title_screen/title.c:3959 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `lines`, `NULL` |
| src/menus/title_screen/title.c:3968 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `func_1B5090(gDebugStartRooms[s->file[s->cur]]);` |
| src/menus/title_screen/title.c:3993 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/menus/title_screen/title.c:4028 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `p`, `c`, `p`, `p`, `p`, `p` |
| src/menus/title_screen/title.c:4112 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `sp`, `v0p`, `r`, `tri`, `tex`, `yp`, `cp` and 67 more |
| src/menus/title_screen/title.c:4382 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void draw_character_step(TitleWork *w, SelectWork *s);` |
| src/menus/title_screen/title.c:4677 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `last`, `e`, `n` |
| src/menus/title_screen/title.c:4824 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_difficulty_step);` |
| src/menus/title_screen/title.c:4919 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `n` |
| src/menus/title_screen/title.c:4977 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `e`, `128`, `visible`, `break`, `visible`, `break` |
| src/menus/title_screen/title.c:5025 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `e`, `128`, `visible`, `break`, `visible`, `break` |
| src/menus/title_screen/title.c:5054 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_character_step);` |
| src/menus/title_screen/title.c:5090 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `e`, `128`, `visible`, `break`, `visible`, `break`, `break` |
| src/menus/title_screen/title.c:5254 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `j`, `x`, `buf`, `e`, `size`, `many`, `n`, `i` and 8 more |
| src/menus/title_screen/title.c:5329 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `i`, `itemCount`, `break` |
| src/menus/title_screen/title.c:5353 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `i`, `itemCount`, `break` |
| src/menus/title_screen/title.c:5392 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `i`, `8`, `many`, `break`, `many` |
| src/menus/title_screen/title.c:5421 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if ((s->unk24 != 1 && s->sel >= 3) \|\| s->state != 9) {` |
| src/menus/title_screen/title.c:5486 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text` |
| src/menus/title_screen/title.c:5560 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void draw_partner_step(TitleWork *w, SelectWork *s);` |
| src/menus/title_screen/title.c:5795 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_character_step);` |
| src/menus/title_screen/title.c:5878 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `static` |
| src/menus/title_screen/title.c:5891 | `#ifndef VERSION_F1_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `void draw_difficulty_step(TitleWork *w, SelectWork *s);` |
| src/menus/title_screen/title.c:6011 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_partner_step);` |
| src/menus/title_screen/title.c:6126 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unregister_render_callback(draw_difficulty_step);` |
| src/menus/title_screen/title.c:6130 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `if (w->rowSel == 2 && w->rows == 3 && (*(u8 *)D_00301D83 & 8` |
| src/menus/title_screen/title.c:6201 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `x`, `i`, `an`, `e`, `text`, `s`, `w`, `len` and 6 more |
| src/menus/title_screen/title.c:6229 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `e`, `color`, `bw`, `len`, `page`, `tmp`, `i`, `x` and 1 more |
| src/menus/title_screen/title.c:6331 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `text`, `len`, `x`, `len`, `x` |
| src/menus/title_screen/title.c:6365 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `s`, `w` |
| src/menus/title_screen/title.c:6397 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `names` |
| src/menus/title_screen/title.c:6475 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `names` |
| src/menus/title_screen/title.c:6484 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `len` |
| src/menus/title_screen/title.c:6494 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `func_1B5090(names[i]);` |
| src/menus/title_screen/title.c:6520 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `free_image_buffer();` |
| src/menus/title_screen/title.c:6523 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F1_PAL) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 US, File 2 PAL | `D_003065C2`, `D_0023BB98` |
| src/menus/title_screen/title.c:6544 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ADJUST_MAX 16` |
| src/menus/title_screen/title.c:6565 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `memcpy(gSavedOptions, (u8 *)D_0023BE40 + 0xC, 9);` |
| src/menus/title_screen/title.c:6568 | `#elif defined(VERSION_F1_US_V2_00)` | File 1 US v2.00 | `memcpy(gSavedOptions, (u8 *)D_0023BE40 + 0xC, 8);` |
| src/menus/title_screen/title.c:6977 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `language` |
| src/menus/title_screen/title.c:7020 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `language` |
| src/menus/title_screen/title.c:7076 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `load_font_and_start_text_list(1);` |
| src/menus/title_screen/title.c:7153 | `#if defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 2 US, File 2 PAL | `n`, `half` |
| src/menus/title_screen/title.c:7491 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `q`, `id`, `tex`, `i`, `u`, `j`, `x`, `y` and 3 more |
| src/menus/title_screen/title_f2.c:90 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `clear_frame_callbacks();` |
| src/offline_mode/single.c:459 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p` |
| src/offline_mode/single.c:476 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p`, `type`, `len`, `i`, `0` |
| src/offline_mode/single.c:1058 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `rb`, `rb`, `rb`, `rb` |
| src/offline_mode/single.c:1658 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad` |
| src/offline_mode/single.c:1758 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `p++;` |
| src/online/connection/ave_rpc_bind.c:53 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `int Ave_SifCallRpc(int cmd, void *send, int ssize, void *rec` |
| src/online/connection/ave_rpc_receive.c:14 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `r`, `p`, `n`, `l`, `l`, `0`, `len`, `l` and 8 more |
| src/online/connection/ave_rpc_semaphore.c:40 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `r`, `sock`, `r`, `r` |
| src/online/connection/ave_tcp_send.c:16 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `r`, `p`, `n`, `wait`, `p`, `r`, `sock`, `n` and 11 more |
| src/online/connection/ave_wrap.c:49 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `callResult`, `callResult`, `callResult`, `callResult`, `callResult`, `callResult`, `payload`, `callResult` and 119 more |
| src/online/connection/ave_wrap_results.c:23 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `callResult`, `out`, `callResult`, `callResult`, `callResult`, `out`, `callResult`, `callResult` and 41 more |
| src/online/connection/cpinet_dns_ticket.c:26 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `case AVE_ERR_RPC:` |
| src/online/connection/cpinet_dns_ticket.c:47 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `case AVE_ERR_RPC:` |
| src/online/connection/cpinet_tcp_and_ppp.c:17 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `r`, `Initialized_flags`, `Inet_interface_status`, `r` |
| src/online/connection/net_if.c:87 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `result`, `1`, `buf`, `0` |
| src/online/connection/net_interface_ave.c:114 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `#define NET_IF_ERR_NO_LINK 3` |
| src/online/connection/net_interface_ave.c:133 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `linked` |
| src/online/connection/net_interface_ave.c:153 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Inet_interface_problem_status`, `break`, `Inet_interface_problem_status`, `break` |
| src/online/connection/net_interface_ave.c:236 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `case AVE_ERR_RPC:` |
| src/online/connection/net_interface_ave.c:260 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `case AVE_ERR_RPC:` |
| src/online/connection/net_interface_ave.c:286 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `result`, `break` |
| src/online/connection/net_interface_ave.c:334 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `chats`, `chats`, `0` |
| src/online/connection/net_interface_ave.c:527 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `result`, `Inet_device_change_flag`, `Inet_device_change_num`, `result`, `deviceId`, `result` |
| src/online/connection/netppp.c:14 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `authFlag`, `lineMode`, `v`, `authFlag`, `break`, `authFlag`, `break`, `lineMode` and 9 more |
| src/online/game_session/aq09.c:122 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gRandomByte`, `gRandomSeed`, `unkC5` |
| src/online/game_session/aq_leaf.c:52 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `s8 get_language_byte(u16 id);` |
| src/online/game_session/aq_leaf.c:144 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `e` |
| src/online/game_session/aq_leaf.c:493 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `n += get_language_byte(*(u16 *)(e + 4));` |
| src/online/game_session/aq_leaf.c:1031 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `1` |
| src/online/game_session/aq_msg.c:351 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `q` |
| src/online/game_session/aq_msg.c:361 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `m`, `m`, `q`, `i`, `0` |
| src/online/game_session/aq_msg.c:433 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `i`, `b`, `b`, `b`, `b` |
| src/online/game_session/aq_msg.c:781 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gSessionEndKind` |
| src/online/game_session/aq_msg.c:803 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gSessionEndKind` |
| src/online/game_session/aq_msg.c:820 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `ip`, `ip`, `ip`, `ip` |
| src/online/game_session/aq_msg.c:1083 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gSessionEndKind`, `gSessionEndKind` |
| src/online/game_session/aq_msg.c:1363 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `unk_0x3C`, `unk_0x1C`, `j`, `4`, `unk_0x0`, `unk_0x8` |
| src/online/game_session/aq_msg.c:1510 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `Result_FormatRecordLines(p, first, second, third);` |
| src/online/game_session/lb_by89_f1.c:22 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `memset(&lbShop, 0, 0xB0);` |
| src/online/game_session/own1_f2.c:68 | `#ifdef NETFRONT_REGIONAL` | File 2 US, File 2 PAL | `gMatchClearedRoom` |
| src/online/lobby/accounts_and_records/account_screens.c:576 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `D_008B90A3`, `unk450`, `wait` |
| src/online/lobby/accounts_and_records/online_results_and_rankings_short.c:351 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `ListRefresh_Start(gNetFront, 1);` |
| src/online/lobby/accounts_and_records/online_results_and_rankings_short.c:874 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define SHOWN_NAME unk288` |
| src/online/lobby/accounts_and_records/online_results_and_rankings_short.c:1253 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `num` |
| src/online/lobby/accounts_and_records/online_results_and_rankings_short.c:1464 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `ListRefresh_Stop(w);` |
| src/online/lobby/chat/pl78.c:35 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `unk2`, `label` |
| src/online/lobby/friends_and_mail/friend_list_screens.c:366 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `sprintf(buf, D_005FA808, line[0].text, (s8)D_0062EB05[0], (s` |
| src/online/lobby/friends_and_mail/friend_list_screens_f1.c:57 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `k`, `sel` |
| src/online/lobby/friends_and_mail/friend_list_screens_f1.c:198 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `draw_lobby_text(D_005E9C00[1][0], D_005E9C00[1][1] + 2, 0, (` |
| src/online/lobby/friends_and_mail/friend_list_screens_f1.c:267 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `y` |
| src/online/lobby/friends_and_mail/friend_timers_f2.c:43 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `memcpy(&gFriendTimers[i], ((NetF2Friend *)tmp_friend_data)[i` |
| src/online/lobby/friends_and_mail/member_list.c:73 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define CHAT_KEY(i) log->name[i]` |
| src/online/lobby/friends_and_mail/member_list.c:233 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `handle`, `m`, `added` |
| src/online/lobby/friends_and_mail/member_lookup_screens_f1.c:104 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `screen`, `step`, `sub`, `break` |
| src/online/lobby/friends_and_mail/member_lookup_screens_f1.c:521 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `wait` |
| src/online/lobby/friends_and_mail/message_dialogs_f2.c:147 | `#if !defined(NETFRONT_REGIONAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `cursor_nav_byte(d->unkE, 1, 3);` |
| src/online/lobby/friends_and_mail/player_list_f2.c:28 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `name`, `id` |
| src/online/lobby/friends_and_mail/player_list_f2.c:71 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `id` |
| src/online/lobby/friends_and_mail/player_list_f2.c:86 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `id` |
| src/online/lobby/friends_and_mail/player_list_f2.c:414 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `ui_draw_set_color(0x10);` |
| src/online/lobby/friends_and_mail/player_list_f2.c:454 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `memset(e->name, 0, 0x14);` |
| src/online/lobby/friends_and_mail/write_mail_f2.c:393 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `SoftKeyboard_set(1, 0, 0xF, to->name);` |
| src/online/lobby/friends_and_mail/write_mail_f2.c:409 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `state`, `step` |
| src/online/lobby/japanese_typing/kana_conversion.c:32 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `comkan_init();` |
| src/online/lobby/japanese_typing/kanji_candidates.c:155 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `return` |
| src/online/lobby/keyboard/f_hk.c:235 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `n` |
| src/online/lobby/keyboard/f_sk.c:466 | `#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `comkan_init();` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:398 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `lpSKey->textPos++;` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:458 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `lpSKey->textPos--;` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:885 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `first` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:904 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `strlen(shown);` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:934 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `off`, `shown` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:961 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `off`, `shown` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:979 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `off`, `shown` |
| src/online/lobby/keyboard/other_keys_and_romaji.c:1204 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `return` |
| src/online/lobby/keyboard/palettes_and_boards.c:193 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `break` |
| src/online/lobby/keyboard/palettes_and_boards.c:342 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `s`, `n` |
| src/online/lobby/keyboard/palettes_and_boards.c:351 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `t`, `t`, `textPos` |
| src/online/lobby/keyboard/palettes_and_boards.c:510 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `layout` |
| src/online/lobby/keyboard/palettes_and_boards.c:570 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `r`, `r`, `r`, `r`, `r`, `r`, `break`, `r` and 2 more |
| src/online/lobby/keyboard/usb_keys.c:237 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `if (lpSKey->converting == 0) {` |
| src/online/lobby/keyboard/usb_keys.c:263 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `if (lpSKey->converting == 0) {` |
| src/online/lobby/menus/character_select_f1.c:489 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `subSel` |
| src/online/lobby/menus/character_select_f1.c:498 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `subSel` |
| src/online/lobby/menus/character_select_f1.c:502 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `subSel` |
| src/online/lobby/menus/end_of_netwk_short.c:40 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `int UsLobby_CloseRoom(int property, void (*cb)());` |
| src/online/lobby/menus/end_of_netwk_short.c:99 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `UsLobby_CloseRoom(0, 0);` |
| src/online/lobby/menus/end_of_netwk_short.c:116 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `clear_overlay_callback_pool();` |
| src/online/lobby/menus/end_of_netwk_short.c:254 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `name`, `pass`, `pick`, `NetRoomMakeUsF1` |
| src/online/lobby/menus/end_of_netwk_short.c:347 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `unkD0` |
| src/online/lobby/menus/end_of_netwk_short.c:686 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define PLAZA_SUB res.unk1[0]` |
| src/online/lobby/menus/end_of_netwk_short.c:757 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define ROOMS_SUB res.unk1[0]` |
| src/online/lobby/menus/end_of_netwk_short.c:782 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `counts` |
| src/online/lobby/menus/end_of_netwk_short.c:787 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `Lobby_ReadRoomJoinedUsers(i + 1, counts);` |
| src/online/lobby/menus/end_of_netwk_short.c:793 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `Lobby_ReadRoomJoinedUsers(i + 1, counts);` |
| src/online/lobby/menus/end_of_netwk_short.c:959 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (gNetFront[0] != 6 && gNetFront[0] == 0xD) {` |
| src/online/lobby/menus/end_of_netwk_short.c:987 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `n`, `n` |
| src/online/lobby/menus/end_of_netwk_short.c:1016 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `num` |
| src/online/lobby/menus/end_of_netwk_short.c:1510 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `key` |
| src/online/lobby/menus/end_of_netwk_short.c:1519 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `FriendList_CountName(tmp_friend_data, key);` |
| src/online/lobby/menus/end_of_netwk_short.c:1547 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `key` |
| src/online/lobby/menus/end_of_netwk_short.c:1555 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `FriendList_CountName(tmp_friend_data, key);` |
| src/online/lobby/menus/end_of_netwk_short.c:1616 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#undef D_008B9120` |
| src/online/lobby/menus/end_of_netwk_short.c:1786 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `w` |
| src/online/lobby/menus/end_of_netwk_small.c:114 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step2`, `step`, `unk970`, `step3` |
| src/online/lobby/menus/front_end_setup_f2.c:127 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `{ void FrontTexts_Setup(void); FrontTexts_Setup(); }` |
| src/online/lobby/menus/front_end_setup_f2.c:156 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `{ void FrontTexts_Setup(void); FrontTexts_Setup(); }` |
| src/online/lobby/menus/front_end_setup_f2.c:177 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `gLobbyScreen`, `gLobbyScreenStep` |
| src/online/lobby/menus/front_end_setup_f2.c:222 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `void Lobby_RunFrontEnd(void) {` |
| src/online/lobby/menus/front_end_setup_f2.c:324 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `{ void free_image_buffer(void); free_image_buffer(); }` |
| src/online/lobby/menus/menu_page_lines.c:51 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 13:` |
| src/online/lobby/menus/online_front_end_short.c:28 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void load_big_font(void);` |
| src/online/lobby/menus/online_front_end_short.c:46 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `load_big_font();` |
| src/online/lobby/menus/online_front_end_short.c:79 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `load_big_font();` |
| src/online/lobby/menus/online_front_end_small.c:140 | `#if (defined(NETFRONT_REGIONAL) && defined(VERSION_F2)) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `head`, `h`, `rest`, `ChatBin` |
| src/online/lobby/menus/online_front_end_small.c:167 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_008A6550`, `gUsWrongVersionCode`, `D_us_008A6550`, `gUsWrongVersionCode` |
| src/online/lobby/menus/online_front_end_small.c:280 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetFront`, `gNetFront` |
| src/online/lobby/menus/online_front_end_small.c:674 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `enter_screen_mode(4);` |
| src/online/lobby/menus/online_front_end_small.c:987 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `set_active_font_render_flag(1);` |
| src/online/lobby/menus/online_front_end_small.c:1149 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 2:` |
| src/online/lobby/menus/online_front_end_small.c:1323 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | - |
| src/online/lobby/menus/online_front_end_small.c:1407 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `step2` |
| src/online/lobby/menus/online_front_end_small.c:1411 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `Movie_EndAndLoadFont();` |
| src/online/lobby/menus/online_front_end_small.c:1421 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step2`, `countdown` |
| src/online/lobby/menus/online_front_end_small.c:1433 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `Movie_PlaySmallLoop();` |
| src/online/lobby/menus/online_front_end_small.c:1441 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (--w->countdown < 0)` |
| src/online/lobby/menus/online_front_end_small.c:2182 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gUsWrongVersion`, `gUsWrongVersionTries` |
| src/online/lobby/menus/online_front_end_small.c:2224 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (gUsWrongVersion != 0) {` |
| src/online/lobby/menus/online_front_end_small.c:3307 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `case 0x35:` |
| src/online/lobby/menus/online_front_end_small.c:5820 | `#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `unk_0xA87C` |
| src/online/lobby/menus/online_front_end_small.c:5920 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `Lb_mix_init_member();` |
| src/online/lobby/menus/online_front_end_small.c:7398 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `strcpy((char *)e + 0x14, u.id);` |
| src/online/lobby/menus/online_front_end_small.c:7601 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `pad8C`, `mostQueued`, `sessionPeaks`, `pad94` |
| src/online/lobby/menus/online_front_end_small.c:7634 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gMostQueued`, `gSessionPeaks`, `gOwnMatchIdentity` |
| src/online/lobby/menus/online_front_end_small.c:7656 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `id`, `handle` |
| src/online/lobby/menus/online_front_end_small.c:7684 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `mostQueued`, `sessionPeaks` |
| src/online/lobby/menus/online_front_end_small.c:7693 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (handle[0] != 0 && strcmp(handle, gOwnMatchIdentity) != 0` |
| src/online/lobby/menus/online_front_end_small.c:9623 | `#if !defined(NETFRONT_REGIONAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `break` |
| src/online/lobby/menus/online_front_end_small.c:9685 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `break` |
| src/online/lobby/menus/screen_widgets_f2.c:105 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `f2_D_006354A0` |
| src/online/lobby/network_settings/network_front_end.c:363 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetFrontPadHeld` |
| src/online/lobby/network_settings/network_front_end.c:401 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetCommonStep` |
| src/online/lobby/network_settings/network_front_end.c:417 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `result`, `break`, `result`, `break` |
| src/online/lobby/network_settings/network_front_end.c:445 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `begin_immediate_text_list();` |
| src/online/lobby/network_settings/network_front_end.c:452 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#undef gMenuPadHeld` |
| src/online/lobby/network_settings/network_front_end.c:493 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `begin_immediate_text_list();` |
| src/online/lobby/network_settings/network_front_end.c:928 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (rescache_lookup_current(id) == 0) {` |
| src/online/lobby/network_settings/network_front_end.c:984 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void release_big_font(void);` |
| src/online/lobby/network_settings/network_front_end.c:1019 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `release_big_font();` |
| src/online/lobby/network_settings/network_save_dialog.c:232 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case -251:` |
| src/online/lobby/network_settings/network_screens.c:599 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (net_common_w.cursor != 2) {` |
| src/online/lobby/network_settings/network_screens.c:734 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `memcpy(keep_mmbb_id, settings + 0xAF0, 0xB);` |
| src/online/lobby/network_settings/network_screens.c:761 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `memcpy(settings + 0xAF0, keep_mmbb_id, 0x10);` |
| src/online/lobby/network_settings/network_screens.c:2200 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `pressed2` |
| src/online/lobby/network_settings/network_screens.c:2636 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `case 0x99:` |
| src/online/lobby/network_settings/network_screens.c:2639 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 0x9A: case 0x9B: case 0x9C: case 0xA1: case 0xA2: case ` |
| src/online/lobby/network_settings/network_screens.c:2652 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 0x9D: case 0x9E: case 0x9F: case 0xA0:` |
| src/online/lobby/network_settings/network_screens.c:2686 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `case 14:` |
| src/online/lobby/network_settings/network_screens.c:2710 | `#if defined(VERSION_F1_US) \|\| defined(VERSION_F2_PAL)` | File 1 US v1.01, File 1 US v2.00, File 2 PAL | `case 13:` |
| src/online/lobby/network_settings/network_screens.c:2730 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `case 15:` |
| src/online/lobby/network_settings/network_screens.c:2760 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 12:` |
| src/online/lobby/network_settings/network_screens.c:2767 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `case 12:` |
| src/online/lobby/network_settings/network_screens.c:2852 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `s32 SoftKeyboard_alive_check(void);` |
| src/online/lobby/network_settings/network_screens.c:2899 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (NET_WORK.parts & 0x8000000) {` |
| src/online/lobby/network_settings/network_screens.c:2948 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (NET_WORK.parts & 0x10000000) {` |
| src/online/lobby/network_settings/network_screens.c:3009 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (SoftKeyboard_alive_check() != 0) {` |
| src/online/lobby/network_settings/network_screens_start_and_close_f1.c:68 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gUsWrongVersionTries` |
| src/online/lobby/network_settings/network_screens_start_and_close_f1.c:112 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gUsWrongVersionTries` |
| src/online/lobby/network_settings/saved_settings_block.c:76 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_00323AF7` |
| src/online/lobby/network_settings/saved_settings_block.c:107 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_00323AF7` |
| src/online/lobby/network_settings/settings_drawing.c:561 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `Yn_CopyForPrint(name, (u8 *)found, 0x2C);` |
| src/online/lobby/network_settings/settings_drawing.c:806 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `Yn_CopyForPrint(text, src, len);` |
| src/online/lobby/network_settings/settings_drawing.c:1420 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `to_half_width(*(u8 **)((u8 *)gNetSettingsWork + 0x54), (u8 *` |
| src/online/lobby/network_settings/settings_files.c:332 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_00625E70`, `D_us_00625E80` |
| src/online/lobby/network_settings/settings_files.c:357 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `kind`, `kind` |
| src/online/lobby/network_settings/settings_files.c:733 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `2` |
| src/online/lobby/network_settings/settings_list.c:348 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `if (W->unk27 >= 4) {` |
| src/online/lobby/rooms_and_floors/connection_lost_steps.c:50 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 8:` |
| src/online/lobby/rooms_and_floors/connection_lost_steps.c:79 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `case 8:` |
| src/online/lobby/rooms_and_floors/connection_lost_steps.c:481 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `case 6:` |
| src/online/lobby/rooms_and_floors/connection_lost_steps.c:488 | `#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `unk429`, `break` |
| src/online/lobby/rooms_and_floors/game_start.c:350 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `step2` |
| src/online/lobby/rooms_and_floors/game_start.c:378 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `func_00821B50(0);` |
| src/online/lobby/rooms_and_floors/game_start.c:443 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `step2` |
| src/online/lobby/rooms_and_floors/game_start.c:468 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `func_00821B50(0);` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:795 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `if (l->picked.unk288[0] == 0) {` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:1015 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `strcpy(p->name + 0x10, l->rec[l->cur].name);` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:1379 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `o` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:1388 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `o` |
| src/online/lobby/rooms_and_floors/joined_room_screens.c:2069 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `ui_draw_set_color(0x10);` |
| src/online/lobby/rooms_and_floors/joined_room_screens_f1.c:223 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define SHOWN_NAME unk288` |
| src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c:94 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `{` |
| src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c:118 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `ListRefresh_Start(w, 0);` |
| src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c:312 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `ListRefresh_Start(gNetFront, 1);` |
| src/online/lobby/rooms_and_floors/plaza_and_lobby_lists_f2.c:530 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `unk4AF`, `unk998`, `unk1045` |
| src/online/lobby/rooms_and_floors/plaza_menu_f2.c:57 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `break`, `break`, `break`, `break` |
| src/online/lobby/rooms_and_floors/plaza_menu_f2.c:181 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `sprintf(buf, f2_D_005F8DF8, l[0].text, score[0], l[1].text, ` |
| src/online/lobby/rooms_and_floors/plaza_table_f2.c:29 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `unk1C`, `name` |
| src/online/lobby/rooms_and_floors/room_header_f2.c:62 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `sprintf(buf, f2_D_005F1360, *D_005DCEE0[0], D_0062E6D5[0]);` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:190 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `break` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:247 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `w->step++;` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:471 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `s32 Chat_CanSend_RoomSearch(char *);` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:539 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#undef Chat_CanSend` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:576 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `unkD0`, `unkD2` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:627 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `name`, `pass`, `pick`, `make` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:650 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `unkD0`, `unkD2` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:656 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `step3`, `awaitedRequest`, `attr`, `20`, `break`, `step3`, `awaitedRequest`, `i` and 3 more |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1189 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `case -1:` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1195 | `#if defined(VERSION_F1) && !defined(VERSION_F1_US)` | File 1 JP, File 1 PAL | `case -1:` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1302 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `unkD0`, `unkD2` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1400 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `unkD0`, `unkD2` |
| src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:1883 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `alloc_room_browser_rows();` |
| src/online/lobby/rooms_and_floors/room_list_and_entry_widgets.c:331 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `#define BROWSE_SUB res.unk1[0]` |
| src/online/lobby/rooms_and_floors/room_list_and_entry_widgets.c:375 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `gNetFrontAwaitedRequest` |
| src/online/lobby/rooms_and_floors/room_page_f2.c:308 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `strcpy((char *)row + 0x14, slot->rec[0].name);` |
| src/online/lobby/rooms_and_floors/room_steps_f2.c:28 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `void Lobby_AskRoomTimeLeft(s32, void *);` |
| src/online/lobby/rooms_and_floors/room_steps_f2.c:346 | `#if !defined(NETFRONT_REGIONAL)` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP | `func_005D2B90();` |
| src/online/lobby/rooms_and_floors/room_steps_f2.c:442 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `D_0062E682`, `gRoomMembers`, `gRoomRestTime`, `D_0062E76C`, `D_0062E770`, `D_0062E767`, `n` |
| src/online/lobby/talking_to_the_server/automatic_room_choice.c:37 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `ListRefresh_Take(w, 1);` |
| src/online/lobby/talking_to_the_server/cnf_work_f2.c:410 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `D_us_006E9458`, `D_us_006E9458` |
| src/online/lobby/talking_to_the_server/cnlbs.c:397 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `0` |
| src/online/lobby/talking_to_the_server/cnlbs.c:2413 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `buf`, `id`, `id`, `8` |
| src/online/lobby/talking_to_the_server/cnlbs.c:2497 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `buf`, `id`, `id`, `8` |
| src/online/lobby/talking_to_the_server/cnlbs.c:2564 | `#ifndef VERSION_F1_US` | File 1 JP, File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `buf`, `id`, `id`, `8` |
| src/online/lobby/talking_to_the_server/cnlbsg.c:406 | `#if defined(VERSION_F1_US) \|\| defined(CNET_WEST_F2)` | File 1 JP?, File 1 US v1.01, File 1 US v2.00, File 1 PAL?, File 2 JP?, File 2 US?, File 2 PAL? | `res`, `slot`, `128`, `state`, `x19`, `rcmd`, `slot`, `state` and 3 more |
| src/online/lobby/talking_to_the_server/lobby_events_f1.c:174 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `x` |
| src/online/lobby/talking_to_the_server/lobby_events_f1.c:180 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `0xC` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:68 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `mode`, `name`, `return`, `i`, `4`, `show`, `return`, `members` and 3 more |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:170 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `host` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:178 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `d` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:184 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `d`, `host` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:210 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `D_us_0063BFF0`, `gNetFront`, `return` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:239 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `name` |
| src/online/lobby/talking_to_the_server/lobby_events_f2.c:254 | `#if defined(NETFRONT_REGIONAL)` | File 2 US, File 2 PAL | `strncpy(name, r->name, 0x10);` |
| src/online/lobby/talking_to_the_server/lobby_net.c:68 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `((void (*)(NetMsg *, NetMsg *))gNetHandlers[(u16)route])(&ms` |
| src/online/lobby/talking_to_the_server/net_downloads.c:141 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `x21` |
| src/online/lobby/web_pages/browser_steps/changing_step.c:110 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `void load_online_overlay(s32 which);` |
| src/online/lobby/web_pages/browser_steps/changing_step.c:134 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `break`, `break` |
| src/online/lobby/web_pages/browser_steps/leaving.c:117 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/browser_steps/page_steps.c:142 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `strncpy((char *)gBrowserState->loginId, gDefaultLoginId, 0x1` |
| src/online/lobby/web_pages/browser_steps/starting.c:28 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `us_D_002B8480` |
| src/online/lobby/web_pages/browser_steps/starting.c:70 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `us_D_002B8480` |
| src/online/lobby/web_pages/browser_steps/watching_the_connection.c:50 | `#if defined(VERSION_F2) && !defined(NETFRONT_REGIONAL)` | File 2 JP | `f2_D_0024B324` |
| src/online/lobby/web_pages/dialogs/dialog_steps.c:148 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/dialogs/dialog_steps.c:180 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/dialogs/dialog_steps.c:211 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/dialogs/opening_and_running.c:70 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `D_us_008A6950`, `return`, `menuReached` |
| src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c:343 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `SoftKeyboard_pos_set(66.0f, 0x12C);` |
| src/online/lobby/web_pages/drawing/bars_menu_and_pointer.c:360 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `D_us_00300880`, `r` |
| src/online/lobby/web_pages/input_and_focus/back_forward_and_reload.c:388 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `return`, `break`, `return`, `url`, `dlgMenuState`, `dlgMode`, `listCount` |
| src/online/lobby/web_pages/input_and_focus/links_and_forms.c:485 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/input_and_focus/links_and_forms.c:707 | `#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)` | File 2 US, File 2 PAL | `break`, `return` |
| src/online/lobby/web_pages/input_and_focus/list_cursor_and_entries.c:41 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `cur`, `base`, `pad` |
| src/online/lobby/web_pages/loading_and_cache/setting_up_the_lists.c:13 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_0067C230` |
| src/online/lobby/web_pages/loading_and_cache/setting_up_the_lists.c:74 | `#ifdef VERSION_F1_US` | File 1 US v1.01, File 1 US v2.00 | `D_us_0067C230` |
| src/online/lobby/web_pages/page_layout/inputs_and_lists.c:70 | `#if defined(VERSION_F1_US) \|\| (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `break` |
| src/online/lobby/web_pages/reading_html/entities_in_text.c:14 | `#elif defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00 | `#define ENTITY_COUNT 9` |
| src/online/lobby/web_pages/reading_html/entities_in_text.c:23 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_US)` | File 1 US v1.01, File 1 US v2.00, File 2 JP, File 2 US, File 2 PAL | `,       ,        ,       ,` |
| src/online/secure_web/cp_http.c:54 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gHttpLanguageHeader`, `gHttpLanguages`, `gHttpAcceptLanguage`, `gAppLanguage` |
| src/online/secure_web/cp_http.c:189 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gHttpLanguageHeader` |
| src/online/secure_web/cp_http.c:322 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (gHttpLanguageHeader != 0) {` |
| src/online/secure_web/cp_http.c:331 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gHttpLanguageHeader` |
| src/online/secure_web/cp_http.c:480 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `if (gHttpLanguageHeader != 0) {` |
| src/online/secure_web/cp_http.c:489 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `gHttpLanguageHeader` |
| src/online/secure_web/cp_http.c:537 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `strncpy(path, http->url + 7, 0xFF);` |
| src/online/secure_web/cp_http.c:556 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `if (!is_sjis(http, http->buf, size)) {` |
| src/online/secure_web/cp_http.c:588 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `if (!is_sjis(http, http->buf, size)) {` |
| src/online/secure_web/cp_http.c:991 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `return`, `return` |
| src/online/secure_web/lb_dr2.c:65 | `#ifndef VERSION_F2_PAL` | File 1 JP, File 1 US v1.01, File 1 US v2.00, File 1 PAL, File 2 JP, File 2 US | `if (is_sjis(http, http->buf, size) == 0) {` |

## Functions and tables for some regions only

- `File 1 JP/US + File 2 only.` (88): `commands` (src/online/game_session/aq02.c:5), `frames` (src/online/lobby/accounts_and_records/lobby_values_for_other_parts.c:4), `lines` (src/online/lobby/chat/lb_mix.c:7), `Lb_mix_init_member` (src/online/lobby/chat/lb_mix.c:19), `rule` (src/online/lobby/chat/rule_choice_requests.c:7), `decomp` (src/online/lobby/friends_and_mail/lb_bz05.c:3), `cpn_GetCNData` (src/online/lobby/friends_and_mail/lb_bz05.c:18), `is` (src/online/lobby/friends_and_mail/user_search_request.c:6), `rescache_alloc_load_variantA` (src/online/lobby/menus/afs_files.c:5), `boxes` (src/online/lobby/menus/cng01.c:5), `request_modal_close_by_id_or_all_marker` (src/online/lobby/menus/cng01.c:16), `2` (src/online/lobby/menus/end_of_netwk_small.c:3), `do_nothing_b` (src/online/lobby/menus/end_of_netwk_small.c:37), `dispatch_contact_reconcile` (src/online/lobby/menus/end_of_netwk_small.c:50), `presence_list_reset` (src/online/lobby/menus/end_of_netwk_small.c:75), `unk0` (src/online/lobby/menus/item_label.c:4), `lines` (src/online/lobby/menus/menu_page_lines.c:3), `cursor` (src/online/lobby/menus/menu_sounds.c:5), `request_net_menu_sound_2a` (src/online/lobby/menus/menu_sounds.c:14), `request_net_menu_sound_2b` (src/online/lobby/menus/menu_sounds.c:24), `request_net_menu_sound_0a` (src/online/lobby/menus/menu_sounds.c:33), `request_network_menu_sound_event_three` (src/online/lobby/menus/menu_sounds.c:42), `request_network_menu_sound_event_one` (src/online/lobby/menus/menu_sounds.c:50), `eft26_e` (src/online/lobby/menus/menu_sounds.c:60), `skip_net_frontend_audio_init` (src/online/lobby/menus/menu_sounds.c:69), `func_005511B0` (src/online/lobby/menus/message_boxes.c:3), `create_predefined_modal_text_callback` (src/online/lobby/menus/message_boxes.c:23), `keyboard` (src/online/lobby/menus/obj_pools.c:6), `0x00363D50` (src/online/lobby/menus/obj_pools.c:15), `Lb_mix_init_member` (src/online/lobby/menus/online_front_end_small.c:11), `set_active_font_cursor_xy_second_entry` (src/online/lobby/network_settings/print_text.c:5), `sense` (src/online/lobby/network_settings/saved_settings_block.c:5), `rules` (src/online/lobby/rooms_and_floors/search_cursor.c:4), `cnetGet_Login_UserID` (src/online/lobby/talking_to_the_server/cnlbs.c:26), `strlen` (src/online/lobby/web_pages/dialogs/error_page.c:7), `sent` (src/online/lobby/web_pages/dialogs/signin_error.c:11), `void` (src/online/lobby/web_pages/drawing/draw_list.c:5), `TransReset` (src/online/lobby/web_pages/drawing/draw_list.c:21), `TransSet` (src/online/lobby/web_pages/drawing/draw_list.c:37), `MoveAndTransSet` (src/online/lobby/web_pages/drawing/page_layers.c:6), `them` (src/online/lobby/web_pages/drawing/queueing_the_passes.c:8), `unk14` (src/online/lobby/web_pages/drawing/rectangles_and_sprites.c:6), `0x005E5E20` (src/online/lobby/web_pages/drawing/rectangles_and_sprites.c:41), `Prim_DrawSprite` (src/online/lobby/web_pages/drawing/rectangles_and_sprites.c:68), `Font_SetSlotColours` (src/online/lobby/web_pages/drawing/text_colours.c:5), `page` (src/online/lobby/web_pages/drawing/work_objects_of_the_page.c:5), `other` (src/online/lobby/web_pages/html_tags/area_coordinates.c:4), `read_area_coords_attribute` (src/online/lobby/web_pages/html_tags/area_coordinates.c:27), `tag` (src/online/lobby/web_pages/html_tags/end_of_a_link.c:7), `object` (src/online/lobby/web_pages/input_and_focus/choosing_an_item.c:4), `settings` (src/online/lobby/web_pages/input_and_focus/item_under_the_pointer.c:6), `ITEM` (src/online/lobby/web_pages/input_and_focus/moving_the_focus.c:5), `browser` (src/online/lobby/web_pages/input_and_focus/reading_the_pad.c:7), `decomp` (src/online/lobby/web_pages/loading_and_cache/address_schemes.c:6), `BsUrlSet` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:10), `Browser_PostLogin` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:38), `SetNextURL` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:69), `return_to_start_address` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:85), `retry_page_load` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:108), `_inet_mem_get_this_cell` (src/online/lobby/web_pages/loading_and_cache/resizing_a_memory_block.c:6), `BsMemRealloc` (src/online/lobby/web_pages/loading_and_cache/resizing_a_memory_block.c:34), `opens` (src/online/lobby/web_pages/loading_and_cache/setting_up_the_lists.c:6), `BrowserCache_Init` (src/online/lobby/web_pages/loading_and_cache/setting_up_the_lists.c:29), `set_MAX_Y_SIZE` (src/online/lobby/web_pages/page_layout/centring_and_page_height.c:9), `set_MAX_Y_SIZE` (src/online/lobby/web_pages/page_layout/centring_and_page_height.c:19), `get_center_data` (src/online/lobby/web_pages/page_layout/centring_and_page_height.c:38), `grow_page_size` (src/online/lobby/web_pages/page_layout/page_size.c:8), `grow_page_size_to_u16` (src/online/lobby/web_pages/page_layout/page_size.c:21), `grow_page_size` (src/online/lobby/web_pages/page_layout/page_size.c:33), `Page_IsDataPage` (src/online/lobby/web_pages/page_layout/page_size.c:60), `Page_SetMargins` (src/online/lobby/web_pages/page_layout/page_size.c:79), `layout` (src/online/lobby/web_pages/page_layout/text_before_a_tag.c:3), `tagoutprintf2` (src/online/lobby/web_pages/page_layout/text_before_a_tag.c:19), `pool_free` (src/online/lobby/web_pages/pictures/image_heap.c:3), `zcalloc` (src/online/lobby/web_pages/pictures/image_heap.c:21), `zcfree` (src/online/lobby/web_pages/pictures/image_heap.c:30), `Img_InitHeap` (src/online/lobby/web_pages/pictures/image_heap.c:44), `gfx_decode_image_dispatch` (src/online/lobby/web_pages/pictures/page_textures.c:7), `page` (src/online/lobby/web_pages/reading_html/clearing_and_stopping.c:6), `defined` (src/online/lobby/web_pages/reading_html/entities_in_text.c:5), `T0_COUNT` (src/online/lobby/web_pages/reading_html/starting_and_running.c:7), `CA_size_list` (src/online/secure_web/lb_t.c:5), `pages` (src/online/secure_web/lb_z07.c:5), `HttpTaskCleanup` (src/online/secure_web/lb_z07.c:13), `sceHTTPCreate` (src/online/secure_web/lb_z08.c:5), `early` (src/online/secure_web/lb_z09.c:5), `has` (src/online/secure_web/lb_z10.c:5), `notes` (src/online/secure_web/lb_z121.c:5)
- `File 1 JP/US only.` (31): `D_00824640` (src/online/game_session/aq_leaf.c:44), `up` (src/online/game_session/lb_by89_f1.c:6), `unk2` (src/online/lobby/accounts_and_records/account_list_marker_f1.c:4), `code` (src/online/lobby/chat/chat_window_f1.c:3), `IsLead0` (src/online/lobby/chat/chat_window_f1.c:18), `ChatLog_AddMessage` (src/online/lobby/chat/chat_window_f1.c:40), `alloc_chat_row_marker_cbs` (src/online/lobby/chat/chat_window_f1.c:99), `moji_tbl_kata_h` (src/online/lobby/keyboard/f_sk_p.c:214), `moji_tbl_abn_h` (src/online/lobby/keyboard/f_sk_p.c:374), `moji_tbl_abn_sh` (src/online/lobby/keyboard/f_sk_p.c:492), `do_nothing_a` (src/online/lobby/menus/end_of_netwk_small.c:14), `init_auto_frontend_mode12` (src/online/lobby/menus/end_of_netwk_small.c:23), `leave_joined_room_after_fade` (src/online/lobby/menus/end_of_netwk_small.c:92), `Screen_MakeKindWidgets` (src/online/lobby/menus/front_end_menu_widgets_f1.c:4), `FrontMenu_NextState` (src/online/lobby/menus/front_end_menu_widgets_f1.c:22), `func_005C0490` (src/online/lobby/menus/front_end_menu_widgets_f1.c:37), `func_005C0E70` (src/online/lobby/menus/front_end_menu_widgets_f1.c:48), `func_005C1060` (src/online/lobby/menus/front_end_menu_widgets_f1.c:59), `FrontEnd_GoToScreen10` (src/online/lobby/menus/front_end_menu_widgets_f1.c:76), `Screen_MakeKindWidgets` (src/online/lobby/menus/front_end_menu_widgets_f1.c:97), `menu` (src/online/lobby/rooms_and_floors/room_join_and_create_steps_f1.c:4), `ALT` (src/online/lobby/web_pages/html_tags/attribute_readers_f1.c:10), `ADD_ENTITY` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:8), `add_less_than_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:27), `add_greater_than_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:36), `add_quote_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:45), `add_ampersand_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:54), `add_nbsp_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:63), `read_input_checked_attribute` (src/online/lobby/web_pages/html_tags/input_checked_f1.c:8), `memory` (src/online/lobby/web_pages/pictures/image_heap_f1.c:6), `_png_free_all` (src/online/lobby/web_pages/pictures/image_heap_f1.c:16)
- `File 1 PAL only.` (1): `DrawPicCentred` (src/menus/title_screen/title.c:480)

Made by `tools/versions.py`.
