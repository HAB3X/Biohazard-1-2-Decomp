# Results

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **results**

**This folder:** The results and stats screens, and the collected text pages (offline).

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [item_list_bars_f1.c](item_list_bars_f1.c)

**File 1 only.**

### [item_list_bars_f2.c](item_list_bars_f2.c)

**File 2 only.**

### [offline_screens_f2.c](offline_screens_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ResultsScreen_LoadTextures` | Loads the results screen's pictures from result.tex: a pack whose head gives the number of pictures and where each one starts |
| `ResultsScreen_Init` | Opens the results screen: clears its work, loads the chapters' lines and the notes (two message files, the notes straight after the lines) and the pictures, ... |
| `ResultsScreen_Draw` | Draws what the results screen's state asks for, every frame while it is up: state 1 the stats page (step 0) or the item pages (later steps), state 2 a note |
| `has_single_script` | Answers 1 when the first word of D_008534C0 is not 0, else 0 |

### [results_f1.c](results_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_single_stats_page` | Draws the results' stats page, once a frame while it shows: the pictures (the backdrop, the frame, the scenario's picture, the nine row bars and the cursor), ... |
| `run_results_screen` | The results screen after an offline game, one step a frame (SINGLE.BIN runs it until it answers 1) |

### [results_f2.c](results_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_single_item_list_page_f2` | Draws the results screen after an offline game, as File 1's draw_single_item_list_page: the frames and boxes, the scenario's name with the share of events ... |
| `run_results_screen_f2` | Runs one frame of the results screen after an offline game (File 2's run_results_screen; the drawing function ResultsScreen_Draw draws it each frame) |
| `draw_single_stats_page_f2` | draw_single_stats_page_f2: draws the first page of the results screen, the one with the player's numbers |

### [results_sprites.c](results_sprites.c)

### [sgltext.c](sgltext.c)

| Function | What it does |
|---|---|
| `load_result_texture_six_views` | Loads the screen's six pictures from result.tex |
| `init_single_text_screen` | Sets the text screen up: clears its work, loads its pictures and the three message files |
| `draw_single_item_list_page` | Draws the list page: the backdrop and its pictures, the share of the chapter's events found, five lines of the list from the top one shown (with arrows when ... |
| `get_results_chapter_line` | Answers line `line` of chapter `chapter`'s list, decoded into the work's line buffer |
| `Centred` | Answers the x that centres n letters (10 dots wide each) on the 640-dot-wide screen |
| `draw_results_note` | Draws the note shown, each line centred |
| `get_results_note_text` | Answers note k (below NOTES), decoded into the work's buffer |
| `draw_single_sprites` | Draws n sprites |
| `draw_single_sprites_one_picture` | Draws n sprites as draw_single_sprites does, all with the one picture part d |
| `find_single_picture_index` | Answers the place of id in gNpcIdRecords, or 999 when it is not there (as GAME.BIN's NpcRecord_FindIndex) |
| `draw_animated_cursor` | Draws the moving cursor: the next 32-dot frame of picture 5 each time |

Made by `tools/signs.py`.
