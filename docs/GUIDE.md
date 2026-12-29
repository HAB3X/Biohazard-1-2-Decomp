# Guide to the parts

Where to start reading, by part. Paths without `src/` are relative to the part's folder. Each folder's README lists
every function. New to the code: [FOLLOW_ONE_ENEMY.md](FOLLOW_ONE_ENEMY.md), then
[hurt.c](../src/game/player/hurt/hurt.c). `python3 -I tools/where.py Crow_TakeOffStep` finds a function.

## Reading a file

Files open with a comment on what they hold, and every function has a comment with labels
([src/README.md](../src/README.md#function-comments)).

| In the code | What it is |
|---|---|
| `act[0]`, `act[1]`, `act[2]` | an actor's action, step and place in the step |
| motion | an animation, by number |
| `unk54`, `D_0071A030`, `func_005CB470` | unnamed: offset or address |
| `VER(a, b)` | `a` in File 1, `b` in File 2 |
| `match:` | written this way for the bytes |
| `@bug` | a bug of the original game |

[GLOSSARY.md](GLOSSARY.md) has the other terms.

## Game (src/game)

The room's actors are in lists. Once a frame the game calls each actor's function, which picks a step function by
`act[0]` and `act[1]`.

| To find | Open |
|---|---|
| One enemy | its folder in `enemies/`, [enemies/](enemies/README.md) |
| Targets, noticing players, waits | `enemies/targeting/`, `enemies/common_update/` |
| Enemies per room and their health | `enemies/placement/` |
| Player movement and actions | `player/player.c` |
| Damage, falling, dying | `player/hurt/hurt.c` |
| Computer partners | `partner_ai/` |
| Other people | `other_characters/` |
| Items, inventory, mixing | `items/` |
| Aiming, firing, reloading | `weapons/` |
| Room scripts | `scripts/`, [SCRIPT_OPCODES.md](SCRIPT_OPCODES.md) |
| Collision, doors, lights | `rooms/` |
| Starting a game, room changes, flags | `game_flow/` |
| Spoken lines | `talk/` |

Main records: `Character` and `Enemy` ([types.md](types.md)), `gWorldState` (`include/world_state.h`) for the scenario's
flags and rooms, `gEnemySets` (`include/enemy.h`) for each place an enemy can appear.

Moddable without a port: the tables of waits, speeds, damage and health, and the room scripts on the disc.

## Files, memory and saves (src/engine)

| To find | Open |
|---|---|
| Reading a file | `files_and_disc/disc_files.c`, `flFileRead` |
| AFS archives | `files_and_disc/archives.c`, `archive_files.c` |
| Models and textures (NBD) | `files_and_disc/nbd_loading.c` |
| Overlays | `files_and_disc/overlays.c`, `load_overlay` |
| HDD install and check | `files_and_disc/hdd_install.c`, `hdd_source.c` |
| Power off | `files_and_disc/power_off.c` |
| Heaps, copies, handles | `memory/system_heap.c` |
| Save screens | `memory_cards/save_screens.c` |
| Memory card jobs | `memory_cards/card_jobs.c`, table `mc_act_jmp` |
| Save format and scrambling | `memory_cards/save_data.c` |
| Card messages | `include/mcjob.h`, `enum CardMessage` |

Tables in the executable: `gOverlayPaths`, `gOverlayAddrs`, `gHddInstallFiles`, `mc_file_tbl` (save layouts),
`gCardMessages`, `gHddStatusMessages`, `gHddInstallMessages`. On the disc: file lists (`0flist.dir`, `rNNN.dir`), AFS
archives, NBD bundles, `CNICON.BIN` (save icons). File 2 loads its card texts from the disc.

Moddable without a port: the paths in those tables, the save icons and the message texts.

## Drawing (src/engine/drawing)

Each frame builds a list of GS packets, queues it for DMA and flips the frame buffer at v-blank.

| To find | Open |
|---|---|
| Display setup, showing a frame | `gs_setup.c`, `display.c` |
| Draw lists | `drawlist.c` |
| DMA queue | `dmaq.c`, `dma_packets.c` |
| Rectangles, sprites, triangles | `sprite2d.c` |
| Blend, depth, texture and light state | `gfxstate.c`, `include/capcom/render_state.h` |
| Fades, letterbox bars, message backdrop | `fade.c` |
| Draw callbacks | `pool.c` |
| Projection and viewport | `projection.c` |
| Boot logos, loading picture | `logo.c` |

Tables: sprite packet templates (`gFlatRectPacket` and its neighbours), `gFadeAreas`, `gFadeColours`,
`gDmaChannelChcr`. The screen is 640 by 448.

Moddable without a port: fade colours and times, letterbox heights, the logo pictures (`demo_com.tex`).

## Results and item requests (src/menus/results, src/offline_mode)

| To find | Open |
|---|---|
| Results screen setup (File 2) | `src/menus/results/offline_screens_f2.c`, `ResultsScreen_Init` |
| Its states | `src/menus/results/results_f2.c`, `run_results_screen_f2`; File 1: `results_f1.c` |
| Another console's request for an item or room object | `src/offline_mode/item_request_f2.c`, `include/offline_item_request.h` |
| A player's control message | `src/offline_mode/aq09.c`, `include/control_message.h` |

The screen's work is one `SglText` record. On the disc: `result.tex`, `evelist.dat` (chapter lines) and `newfact.dat`
(notes).

## Lobby menus (src/online/lobby/menus)

| To find | Open |
|---|---|
| Scroll bar | `scroll_bar_f1.c`, File 2 `option_screen_f2.c`: `Lobby_RunScrollBar` |
| A line of the ranking list | `ranking_line_f1.c`, `Lobby_RunRankingLine`, `include/netwk_ranking.h` |
| Start of the online side (File 2) | `title_wait_f2.c` (waits 30 frames), `boottask_f2.c` |
| Pictures, `netwk.tex` (File 2) | `netwk_textures_f2.c` |
| Music (File 2) | `lobby_music_f2.c` |

Tables: `gRankFormat1st` and the other rank formats, `gPointsFormat`, `gTimeFormat`, `gRankLineY`.

## Pushing actors apart (src/game/combat/hit_shapes)

Each frame, actors register themselves with a kind and a mask of kinds to check. `Actors_UpdatePushing` builds each
one's sphere or capsule, finds overlaps and moves actors apart by weight: players 10, partners 2 to 9, NPCs 30 in File
1 and 90 in File 2, enemies by type. Then it runs the push wall, which keeps players at least 200 units in front of
the Queen Leech where their y is below -870.

| To find | Open |
|---|---|
| The frame's steps and the weights | `actor_pushing.c` |
| Building the shapes | `hit_shape_building.c`, `build_hit_shape` |
| Overlap tests | `overlap_tests.c` |
| The push wall | `push_walls.c`, `include/hit_shapes.h` |

Moddable without a port: `gPartnerWeights`, `gEnemyWeightsOffline`, `gEnemyWeightsOnline` and the shadow definitions
in the actors' data.

## Lobby web browser (src/online/lobby/web_pages)

While a page loads, `Browser_WaitForPage` handles errors, retries and cancelling. Then `BsBody03_PrsSrc` runs the HTML
parser one step a frame. Both call `MoveAndTransSet`, which queues the draw layers: background, page, scroll bars and
title, tool menu, keyboard, dialog box and pointer.

| To find | Open |
|---|---|
| Waiting for a page, parsing it | `browser_steps/waiting_for_the_page.c` |
| Emptying the page | `browser_steps/clearing_the_page.c`, `Page_New` |
| Draw layers | `drawing/queueing_the_passes.c` |
| Dialog box, status bar, scroll bars | `drawing/windows_and_scroll_bars.c`, `include/capcom/browser.h` |
| A line of text | `drawing/one_line_of_text.c` |
| Sign-in error page, 15 error codes | `dialogs/signin_error.c`, `Portal_ShowErrorPage` |
| Text before a tag | `page_layout/text_before_a_tag.c` |
| Picture heap | `pictures/image_heap.c` |

## Japanese typing (src/online/lobby/japanese_typing)

`sk_conv_init` runs when the keyboard opens (`../keyboard/f_sk.c`). Keys are read in
`../keyboard/other_keys_and_romaji.c` and `usb_keys.c`. The state is one `SoftKeyboard` (`include/keyboard.h`), whose
members are 4 bytes further on in File 2.

| Key | Function |
|---|---|
| Convert | `handle_convert_key`, `cmd_henkan`: sends the kana to ACCESS's ASK engine (`libraries/access/ask_kana_kanji`) |
| Next, previous candidate | `cmd_next_kouho`, `cmd_prev_kouho`; `load_page_of_choices` turns the page |
| Next, previous clause | `cmd_next_bun`, `cmd_prev_bun` |
| No conversion | `cmd_muhenkan` |
| Choose a symbol | `kbd_yn_kigou_kakutei`, from the table `yn_kigou_tbl` |

Names: henkan is convert, muhenkan no conversion, kouho candidate, kigou symbol, kakutei settle, bun clause, zenkaku
full-width.
