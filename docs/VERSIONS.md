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
| `BOTH GAMES` | 2,945 |
| `FILE 1 JP/US + FILE 2 ONLY` | 1,629 |
| `FILE 1 JP/US ONLY` | 78 |
| `FILE 1 ONLY` | 664 |
| `FILE 2 ONLY` | 1,129 |

## Code that differs by region

Each `#if` in the games' own code that asks about one release (not only about File 1 or File 2), the releases it holds for, and the names it declares (struct fields, data, prototypes) or else its first line. For an `#elif`, the releases its own test holds for. A release with `?` depends on a name no release defines, such as `PAL_ENEMY_VER`.

| Where | Asks | Holds for | Inside |
|---|---|---|---|
| include/alpha_hunter_actions.h:55 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `pad550` |
| include/character.h:234 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Character, 0x10F0);` |
| include/enemy.h:225 | `#elif defined(VERSION_F1_PAL)` | File 1 PAL | `unk_B1C` |
| include/enemy.h:513 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkD7E` |
| include/enemy.h:532 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Enemy, 0xDB0);` |
| include/game_enemies_leechman_types.h:12 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/giant_spider.h:15 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/message_cue.h:114 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `palB38` |
| include/message_cue.h:146 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `padBB6` |
| include/netwk_ver.h:15 | `#if defined(VERSION_F1_US) \|\| defined(NETFRONT_REGIONAL)` | File 1 US v1.01, File 1 US v2.00, File 2 US, File 2 PAL | `#define NETFRONT_US(n) (n)` |
| include/npc.h:111 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `SIZE_CHECK(Npc, 0x1180);` |
| include/paired_grab_f1.h:73 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `padToPartner` |
| include/person_fields.h:3 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unk_B1C` |
| include/person_fields.h:81 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `unkBE4` |
| include/rusted_rods.h:20 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad44` |
| include/severed_arms.h:10 | `#if defined(VERSION_F2) \|\| defined(VERSION_F1_PAL)` | File 1 PAL, File 2 JP, File 2 US, File 2 PAL | `pad0` |
| include/ver.h:9 | `#elif defined(VERSION_F1_PAL) && defined(PAL_ENEMY_VER)` | File 1 PAL? | `#define VER(f1, f2) ((f1) > 0xB1C && (f1) < 0xD90 ? (f1) + 0` |
| include/ver.h:19 | `#ifdef VERSION_F1_PAL` | File 1 PAL | `#define ENM(o) ((o) > 0xB1C && (o) < 0xD90 ? (o) + 0x18 : (o` |
| include/ver.h:40 | `#if defined(VERSION_F1_PAL)` | File 1 PAL | `#define CHR(o) ((o) <= 0xB1C ? (o) : (o) < 0xBE8 ? (o) + 0x1` |
| src/game/player/player_4.c:1113 | `#ifdef VERSION_F2_PAL` | File 2 PAL | `state`, `operation`, `targetRoom`, `delaySeconds` |

## Functions and tables for some regions only

- `File 1 JP/US + File 2 only.` (135): `commands` (src/online/game_session/aq02.c:5), `frames` (src/online/lobby/accounts_and_records/lobby_values_for_other_parts.c:4), `lines` (src/online/lobby/chat/lb_mix.c:7), `Lb_mix_init_member` (src/online/lobby/chat/lb_mix.c:18), `clr_move_work` (src/online/lobby/chat/pl78.c:38), `Text_DecodeInverted` (src/online/lobby/chat/pl78.c:51), `Map_FindLabel` (src/online/lobby/chat/pl78.c:67), `rule` (src/online/lobby/chat/rule_choice_requests.c:7), `decomp` (src/online/lobby/friends_and_mail/lb_bz05.c:3), `cpn_GetCNData` (src/online/lobby/friends_and_mail/lb_bz05.c:17), `is` (src/online/lobby/friends_and_mail/user_search_request.c:6), `palette_ng_sub2` (src/online/lobby/keyboard/palettes_and_boards.c:170), `rescache_alloc_load_variantA` (src/online/lobby/menus/afs_files.c:5), `boxes` (src/online/lobby/menus/cng01.c:5), `request_modal_close_by_id_or_all_marker` (src/online/lobby/menus/cng01.c:15), `2` (src/online/lobby/menus/end_of_netwk_small.c:3), `do_nothing_b` (src/online/lobby/menus/end_of_netwk_small.c:33), `dispatch_contact_reconcile` (src/online/lobby/menus/end_of_netwk_small.c:43), `presence_list_reset` (src/online/lobby/menus/end_of_netwk_small.c:67), `unk0` (src/online/lobby/menus/item_label.c:4), `lines` (src/online/lobby/menus/menu_page_lines.c:3), `does` (src/online/lobby/menus/menu_sounds.c:5), `request_net_menu_sound_2a` (src/online/lobby/menus/menu_sounds.c:13), `request_net_menu_sound_2b` (src/online/lobby/menus/menu_sounds.c:22), `request_net_menu_sound_0a` (src/online/lobby/menus/menu_sounds.c:30), `request_network_menu_sound_event_three` (src/online/lobby/menus/menu_sounds.c:39), `request_network_menu_sound_event_one` (src/online/lobby/menus/menu_sounds.c:47), `eft26_e` (src/online/lobby/menus/menu_sounds.c:56), `skip_net_frontend_audio_init` (src/online/lobby/menus/menu_sounds.c:65), `func_005511B0` (src/online/lobby/menus/message_boxes.c:3), `create_predefined_modal_text_callback` (src/online/lobby/menus/message_boxes.c:21), `keyboard` (src/online/lobby/menus/obj_pools.c:6), `0x00363D50` (src/online/lobby/menus/obj_pools.c:15), `D_0062EAF8` (src/online/lobby/menus/online_front_end_small.c:11), `0x00209B80` (src/online/lobby/menus/online_front_end_small.c:8561), `set_active_font_cursor_xy_second_entry` (src/online/lobby/network_settings/print_text.c:5), `yn_printf` (src/online/lobby/network_settings/print_text.c:15), `yn_set_pal` (src/online/lobby/network_settings/print_text.c:25), `sense` (src/online/lobby/network_settings/saved_settings_block.c:5), `yn_netcnf_ifc_to_work` (src/online/lobby/network_settings/settings_files.c:214), `yn_netcnf_setup_devwork` (src/online/lobby/network_settings/settings_files.c:322), `yn_netcnf_pastdata_check` (src/online/lobby/network_settings/settings_files.c:345), `18` (src/online/lobby/network_settings/settings_list_steps.c:76), `line` (src/online/lobby/rooms_and_floors/list_line.c:3), `calls` (src/online/lobby/rooms_and_floors/room_join_and_create_steps.c:602), `byte` (src/online/lobby/rooms_and_floors/search_cursor.c:3), `cnetGet_Login_UserID` (src/online/lobby/talking_to_the_server/cnlbs.c:21), `sizes` (src/online/lobby/talking_to_the_server/file_download.c:4), `again` (src/online/lobby/talking_to_the_server/lb_bz23.c:6), `SubtitlePack_Append` (src/online/lobby/talking_to_the_server/lbs_send_rule.c:3), `LobbyRecv_Reset` (src/online/lobby/talking_to_the_server/lobby_connect.c:6), `connect_ps2` (src/online/lobby/talking_to_the_server/lobby_connect.c:25), `LobbyRecv_Reset` (src/online/lobby/talking_to_the_server/lobby_connect.c:42), `Annex_RequestExit` (src/online/lobby/talking_to_the_server/lobby_net.c:617), `types` (src/online/lobby/talking_to_the_server/net_level0_list.c:5), `types` (src/online/lobby/talking_to_the_server/net_level1_list.c:5), `RoomRule_AskEditable` (src/online/lobby/talking_to_the_server/net_level1_settings.c:5), `types` (src/online/lobby/talking_to_the_server/net_level2_list.c:6), `types` (src/online/lobby/talking_to_the_server/net_level2_records.c:5), `_cnet_RecvFromLbs_NoticeUserId` (src/online/lobby/talking_to_the_server/net_login.c:25), `LobbyNotify_LoginDone` (src/online/lobby/talking_to_the_server/net_login.c:40), `__cnet_Login_Return` (src/online/lobby/talking_to_the_server/net_login.c:50), `_cnet_RecvFromLbs_AnswerTopInformation` (src/online/lobby/talking_to_the_server/net_login.c:68), `_cnet_RecvFromLbs_RequestWarningMessage` (src/online/lobby/talking_to_the_server/net_login.c:103), `players` (src/online/lobby/talking_to_the_server/net_party.c:5), `in` (src/online/lobby/talking_to_the_server/net_patch.c:5), `_cnet_RecvFromLbs_ReqestPatchLineCheck` (src/online/lobby/talking_to_the_server/net_patch.c:14), `__cnet_CheckCheckSum` (src/online/lobby/talking_to_the_server/net_patch.c:31), `picked` (src/online/lobby/talking_to_the_server/picked_room_property.c:7), `part` (src/online/lobby/talking_to_the_server/received_message_header.c:6), `stockTitle` (src/online/lobby/web_pages/browser_steps/clearing_the_page.c:5), `answer` (src/online/lobby/web_pages/browser_steps/posting_to_the_server.c:15), `To_ReqCancelWait` (src/online/lobby/web_pages/browser_steps/watching_the_connection.c:5), `strlen` (src/online/lobby/web_pages/dialogs/error_page.c:7), `sent` (src/online/lobby/web_pages/dialogs/signin_error.c:11), `void` (src/online/lobby/web_pages/drawing/draw_list.c:5), `TransReset` (src/online/lobby/web_pages/drawing/draw_list.c:19), `TransSet` (src/online/lobby/web_pages/drawing/draw_list.c:34), `decomp` (src/online/lobby/web_pages/drawing/page_layers.c:6), `them` (src/online/lobby/web_pages/drawing/queueing_the_passes.c:8), `unk14` (src/online/lobby/web_pages/drawing/rectangles_and_sprites.c:6), `0x005E5E20` (src/online/lobby/web_pages/drawing/rectangles_and_sprites.c:40), `Prim_DrawSprite` (src/online/lobby/web_pages/drawing/rectangles_and_sprites.c:59), `Font_SetSlotColours` (src/online/lobby/web_pages/drawing/text_colours.c:5), `BrowserWork_InitFreeList` (src/online/lobby/web_pages/drawing/work_objects.c:18), `BrowserWork_TakeFree` (src/online/lobby/web_pages/drawing/work_objects.c:31), `BrowserWork_TakeFree` (src/online/lobby/web_pages/drawing/work_objects.c:34), `PageObj_ReturnToPool` (src/online/lobby/web_pages/drawing/work_objects.c:46), `PageObj_Alloc` (src/online/lobby/web_pages/drawing/work_objects.c:54), `PageObj_Free` (src/online/lobby/web_pages/drawing/work_objects.c:88), `BsWorkMove` (src/online/lobby/web_pages/drawing/work_objects.c:113), `PageObj_DrawLayer` (src/online/lobby/web_pages/drawing/work_objects.c:128), `page` (src/online/lobby/web_pages/drawing/work_objects_of_the_page.c:5), `other` (src/online/lobby/web_pages/html_tags/area_coordinates.c:3), `read_area_coords_attribute` (src/online/lobby/web_pages/html_tags/area_coordinates.c:25), `tag` (src/online/lobby/web_pages/html_tags/end_of_a_link.c:7), `unk3` (src/online/lobby/web_pages/input_and_focus/choosing_an_item.c:4), `4` (src/online/lobby/web_pages/input_and_focus/item_under_the_pointer.c:6), `ITEM` (src/online/lobby/web_pages/input_and_focus/moving_the_focus.c:5), `browser` (src/online/lobby/web_pages/input_and_focus/reading_the_pad.c:7), `decomp` (src/online/lobby/web_pages/loading_and_cache/address_schemes.c:6), `BsUrlSet` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:10), `Browser_PostLogin` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:34), `SetNextURL` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:65), `return_to_start_address` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:81), `retry_page_load` (src/online/lobby/web_pages/loading_and_cache/asking_for_a_page.c:103), `_inet_mem_get_this_cell` (src/online/lobby/web_pages/loading_and_cache/resizing_a_memory_block.c:6), `BsMemRealloc` (src/online/lobby/web_pages/loading_and_cache/resizing_a_memory_block.c:32), `loaded` (src/online/lobby/web_pages/loading_and_cache/setting_up_the_lists.c:6), `BrowserCache_Init` (src/online/lobby/web_pages/loading_and_cache/setting_up_the_lists.c:23), `set_MAX_Y_SIZE` (src/online/lobby/web_pages/page_layout/centring_and_page_height.c:9), `set_MAX_Y_SIZE` (src/online/lobby/web_pages/page_layout/centring_and_page_height.c:19), `get_center_data` (src/online/lobby/web_pages/page_layout/centring_and_page_height.c:37), `grow_page_size` (src/online/lobby/web_pages/page_layout/page_size.c:8), `grow_page_size_to_u16` (src/online/lobby/web_pages/page_layout/page_size.c:19), `grow_page_size` (src/online/lobby/web_pages/page_layout/page_size.c:30), `Page_IsDataPage` (src/online/lobby/web_pages/page_layout/page_size.c:53), `Page_SetMargins` (src/online/lobby/web_pages/page_layout/page_size.c:70), `layout` (src/online/lobby/web_pages/page_layout/text_before_a_tag.c:3), `tagoutprintf2` (src/online/lobby/web_pages/page_layout/text_before_a_tag.c:19), `pool_free` (src/online/lobby/web_pages/pictures/image_heap.c:3), `zcalloc` (src/online/lobby/web_pages/pictures/image_heap.c:21), `zcfree` (src/online/lobby/web_pages/pictures/image_heap.c:30), `Img_InitHeap` (src/online/lobby/web_pages/pictures/image_heap.c:43), `gfx_decode_image_dispatch` (src/online/lobby/web_pages/pictures/page_textures.c:7), `page` (src/online/lobby/web_pages/reading_html/clearing_and_stopping.c:6), `gEntityNames` (src/online/lobby/web_pages/reading_html/entities_in_text.c:5), `T0_COUNT` (src/online/lobby/web_pages/reading_html/starting_and_running.c:7), `CA_size_list` (src/online/secure_web/lb_t.c:5), `pages` (src/online/secure_web/lb_z07.c:5), `HttpTaskCleanup` (src/online/secure_web/lb_z07.c:13), `sceHTTPCreate` (src/online/secure_web/lb_z08.c:5), `early` (src/online/secure_web/lb_z09.c:5), `has` (src/online/secure_web/lb_z10.c:5), `notes` (src/online/secure_web/lb_z121.c:5)
- `File 1 JP/US only.` (43): `D_00824640` (src/online/game_session/aq_leaf.c:44), `up` (src/online/game_session/lb_by89_f1.c:6), `Lb_shop_init` (src/online/game_session/lb_by89_f1.c:16), `unk2` (src/online/lobby/accounts_and_records/account_list_marker_f1.c:4), `letter` (src/online/lobby/chat/chat_window_f1.c:3), `IsLead0` (src/online/lobby/chat/chat_window_f1.c:17), `ChatLog_AddMessage` (src/online/lobby/chat/chat_window_f1.c:37), `alloc_chat_row_marker_cbs` (src/online/lobby/chat/chat_window_f1.c:94), `moji_tbl_kata_h` (src/online/lobby/keyboard/f_sk_p.c:214), `moji_tbl_abn_h` (src/online/lobby/keyboard/f_sk_p.c:374), `moji_tbl_abn_sh` (src/online/lobby/keyboard/f_sk_p.c:492), `do_nothing_a` (src/online/lobby/menus/end_of_netwk_small.c:13), `init_auto_frontend_mode12` (src/online/lobby/menus/end_of_netwk_small.c:20), `leave_joined_room_after_fade` (src/online/lobby/menus/end_of_netwk_small.c:82), `Screen_MakeKindWidgets` (src/online/lobby/menus/front_end_menu_widgets_f1.c:4), `FrontMenu_NextState` (src/online/lobby/menus/front_end_menu_widgets_f1.c:20), `func_005C0490` (src/online/lobby/menus/front_end_menu_widgets_f1.c:35), `func_005C0E70` (src/online/lobby/menus/front_end_menu_widgets_f1.c:46), `func_005C1060` (src/online/lobby/menus/front_end_menu_widgets_f1.c:56), `FrontEnd_GoToScreen10` (src/online/lobby/menus/front_end_menu_widgets_f1.c:72), `Screen_MakeKindWidgets` (src/online/lobby/menus/front_end_menu_widgets_f1.c:92), `bar` (src/online/lobby/menus/scroll_bar_f1.c:6), `written` (src/online/lobby/rooms_and_floors/character_choice_f1.c:3), `pictures` (src/online/lobby/rooms_and_floors/character_portrait_f1.c:3), `it` (src/online/lobby/rooms_and_floors/connection_lost_steps_f1.c:4), `unkA` (src/online/lobby/rooms_and_floors/list_scroll_f1.c:3), `screens` (src/online/lobby/rooms_and_floors/room_join_and_create_steps_f1.c:4), `it` (src/online/lobby/talking_to_the_server/lb_cli_f1.c:6), `gLobbyCmdHi` (src/online/lobby/talking_to_the_server/lobby_net.c:490), `gLobbyCmdLo` (src/online/lobby/talking_to_the_server/lobby_net.c:512), `gLobbyCmdKind` (src/online/lobby/talking_to_the_server/lobby_net.c:534), `gLobbyCmdFlag` (src/online/lobby/talking_to_the_server/lobby_net.c:556), `game` (src/online/lobby/talking_to_the_server/net_patch_f1.c:4), `ALT` (src/online/lobby/web_pages/html_tags/attribute_readers_f1.c:10), `ADD_ENTITY` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:8), `add_less_than_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:27), `add_greater_than_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:36), `add_quote_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:45), `add_ampersand_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:54), `add_nbsp_entity` (src/online/lobby/web_pages/html_tags/character_entities_f1.c:63), `read_input_checked_attribute` (src/online/lobby/web_pages/html_tags/input_checked_f1.c:8), `memory` (src/online/lobby/web_pages/pictures/image_heap_f1.c:6), `_png_free_all` (src/online/lobby/web_pages/pictures/image_heap_f1.c:16)

Made by `tools/versions.py`.
