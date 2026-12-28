# Results

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **results**

**This folder:** The results and stats screens, and the collected text pages (offline).

## How it works

- The results and stats screens after a game, and the collected text pages, offline.
- The pictures come from result.tex, a pack whose head gives the number of pictures and where each one starts.
- On opening it clears its work, loads the chapters' lines and notes from two message files; it also has an item list page.
- The score is the points, 10 for each file read and 500 for a clear, scaled by the difficulty and the partners (see menus/character_select).

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [empty_text.c](empty_text.c)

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
| `has_single_script` | Answers 1 when a 4-byte number the game keeps (D_008534C0) is not 0, else 0 |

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
| `draw_single_item_list_page_f2` | Draws the results screen's item list page after an offline game, as File 1's draw_single_item_list_page: the frames and boxes, the scenario's name with the ... |
| `run_results_screen_f2` | Runs one frame of the results screen after an offline game (File 2's run_results_screen; the drawing function ResultsScreen_Draw draws it each frame) |
| `draw_single_stats_page_f2` | draw_single_stats_page_f2: draws the first page of the results screen, the one with the player's numbers |

### [results_sprites.c](results_sprites.c)

### [sgltext.c](sgltext.c)

| Function | What it does |
|---|---|
| `load_result_texture_six_views` | Gets the results text screen ready: loads its six pictures from result.tex, clears five bytes of the game's shared state (their use is not known yet) and loads ... |
| `init_single_text_screen` | Sets the results text screen up as it opens: clears its working memory (gSglText, the screen's own notes), loads its pictures and three message files ... |
| `draw_single_item_list_page` | Draws the list page of File 1's results, every frame it is on screen: the backdrop and its pictures, the share of the chapter's events found, five lines of the ... |
| `get_results_chapter_line` | Gives line `line` of chapter `chapter`'s event list as readable text |
| `Centred` | Gives the left edge (in dots) that centres n letters, 10 dots wide each, on the 640-dot-wide screen; 0x280 is 640 |
| `draw_results_note` | Draws the note now on screen (gSglText->note: one of the notes, newfact.dat's entries, found in this play), each line centred |
| `get_results_note_text` | Gives note k as readable text, or nothing (NULL) when k is not a note number (0 to NOTES - 1: 15 notes in File 1, 17 in File 2) |
| `draw_single_sprites` | Draws n sprites (flat 2D pictures on the screen) |
| `draw_single_sprites_one_picture` | Draws n sprites as draw_single_sprites does, all with the one picture part d |
| `find_single_picture_index` | Finds a character's place in the game's list of character records (gNpcIdRecords, which ends with id 999), or gives 999 when id is not in it |
| `draw_animated_cursor` | Draws the moving cursor and two more sprites beside it, every frame the stats or list page shows |

Made by `tools/signs.py`.
