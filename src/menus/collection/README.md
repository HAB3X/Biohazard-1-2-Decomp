# Collection

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **collection**

**This folder:** The Collection menu, its list screens and unlock flags.

## How it works

- The Collection menu: the lists of things unlocked, the records pages, the player's points, and the option screens that sit beside them (screen adjust, hard disk settings).
- Each step runs once a frame; many steps wait a set count of frames before going on (10 frames, a third of a second).
- The records pages have five tabs and a scroll bar; SCREEN ADJUST moves the whole picture 1 dot sideways or 2 lines up or down at a time.

Built into DEMO.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [charsync_f2.c](charsync_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CollectionFlagsA_IsSetByte` | Says whether a COLLECTION entry is on sale, from the first table of on/off marks (row: the list, such as pictures or movies; n: the entry's number in it) |
| `CollectionFlagsB_IsSetByte` | Says whether a COLLECTION entry has been obtained, from the second table of on/off marks (row: the list; n: the entry's number) |

### [collection_f1.c](collection_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Record_GetDescription` | The lines that describe record n |
| `Costume_GetDescription` | The lines that describe costume n |
| `Costume_GetCondition` | The lines that say how costume n is used |
| `Costume_GetNote` | The lines under a costume |
| `Movie_GetGroupNames` | The names of the groups of movies |
| `Movie_GetNames` | The names of the movies |
| `Sound_GetTrackNames` | The names of the sound tracks |
| `Collection_GetText` | The collection's text |
| `Prize_GetPictureFiles` | The files of the prize pictures |
| `Collection_GetPromptSprites` | The prompts' button pictures, from the nth on |
| `draw_collection_background_and_heading` | Draws the COLLECTION screen's top bar (five pictures) and its heading "COLLECTION". Runs every frame the COLLECTION is open |
| `return_collection_to_interactive` | Puts the COLLECTION screen back to the grid, waiting for the player's next choice (screen 2, step 2; c is the screen's state) |
| `draw_collection_reward_points_decimal` | Draws the player's points (m->value) in the COLLECTION screen's corner, one digit picture at a time from the right, 16 pixels apart (the digit pictures are ... |
| `draw_collection_layout_sprites` | Draws n pictures of the COLLECTION screen's layout in one colour: each one a piece of a loaded prize picture (the pictures stored from place 0x2600, 9,728, on; ... |
| `DemoWork_Release` | Lets go of the demo work (gDemoWork back to none) and stops the three sound streams (music, voices and other long sounds) |
| `Demo_MoveListCursor` | Changes a value by `step` with left (button 4, lower) and right (button 8, higher), staying inside 0 to max - 1 |
| `run_collection_menu_task` | The COLLECTION screen's job, once a frame: clears last frame's texts and runs the screen while its state is 0 |
| `Menu_ClearSubScreen` | Closes an options sub-screen and returns to the options list: clears its step, cursor and counters |
| `step_disc_source_screen` | The options' "HDD SETTINGS" screen: the player picks whether the game reads its files from the DVD-ROM or from the hard disk (the options list shows this line ... |
| `RecordsMenu_Draw` | Draws the records screen's first menu: its frame, the two choices (SINGLE PLAY DATA and NETWORK PLAY DATA) with the chosen one lit, the heading and the help ... |
| `RecordsPage_Draw` | Draws a records page: its frame with the tab of the page shown lit (five tabs), the scroll bar (drawn in pieces 16 dots long), the kind of play as its title, ... |
| `clear_collection_menu_context` | Clears the COLLECTION screen's state (gCollectionMenuState) before it opens, so it starts at its first screen |
| `begin_collection_catalogue_ten_update` | A COLLECTION grid step: goes to the next step with a wait of 10 frames (a third of a second) |
| `finish_collection_catalogue_delay` | A COLLECTION step: counts the wait down, then goes to the next step |
| `initialize_collection_purchase_dialogue` | A COLLECTION step: goes to the next step with a wait of 1 frame and the pop-up window's mode cleared |
| `finish_collection_purchase_delay` | A COLLECTION step: counts the wait down, then goes on to the "Obtain it?" question with No chosen |
| `finish_collection_insufficient_points` | A COLLECTION step: counts the wait down while "Not enough points" shows, then goes back to choosing (step 3) |
| `finish_collection_purchase_close_delay` | A COLLECTION step: counts the wait down, then goes to the next step at its start |
| `tick_collection_cursor_blink_countdown` | Counts the COLLECTION screen's timer (m->timer) down by one a frame until it reaches 0; the grid's cursor blinks by that timer |
| `animate_collection_modal_open_or_close` | One frame of a COLLECTION pop-up window's cover, with a sound |
| `MenuText_DrawList` | Draws n pictures of a screen's layout in one colour, from the options and records screens' own picture pieces (gOptionsFonts) |
| `Options_RunScreen` | Main menu entry 4, the options screen, once a frame |
| `step_options_menu` | The options list, once a frame: CONTROLLER SETTINGS, SOUND SETTINGS, BRIGHTNESS ADJUST, SCREEN ADJUST, SAVE/LOAD, (HDD SETTINGS,) EXIT. Up and down move; O ... |
| `step_pad_settings_screen` | The CONTROLLER SETTINGS screen, once a frame: up and down pick a line; on line 0 left and right pick one of the six button layouts (A to F, the picture shows ... |
| `step_sound_settings_screen` | The SOUND SETTINGS screen, once a frame, with the select music playing: up and down pick a line; left and right change it at once so the player hears it: line ... |
| `MarkerTravel` | How far the brightness marker moves for v steps of brightness (gBrightnessMarkerStep dots a step) |
| `step_brightness_screen` | The BRIGHTNESS ADJUST screen, once a frame: left and right make the picture darker or brighter, and the new brightness shows at once on a grid of colours |
| `step_position_screen` | The SCREEN ADJUST screen, once a frame: holding a direction moves the whole picture, 1 dot sideways or 2 lines up and down a frame, at most 10 each way; the ... |
| `step_save_data_screen` | The SAVE/LOAD screen, once a frame: up and down pick SAVE, LOAD or AUTO SAVE. O on SAVE or LOAD runs the memory card screen; on AUTO SAVE, right turns auto ... |
| `HddInstall_RunScreen` | Main menu entry 5, the hard disk install screen, once a frame |
| `HddInstall_DrawFrame` | Draws the hard disk install screen's frame (15 pieces up to page 10, then only the top bar's 6) and its heading, centred |
| `HddInstall_DrawProgress` | Draws the hard disk install screen while it copies: the frame, the progress bar (as long as the percentage done), the sliding puzzle, its two help lines, and ... |
| `PageCount` | A count as the records pages show it: at most 9999 |
| `PlayPage` | Writes the records' first page, BASIC DATA (overall), into gRecordPageLines for one block of the save (file 1 single play, 0 network play): the play time ... |
| `Collection_FirstPlayPage` | Writes the single play BASIC DATA page (PlayPage of block 1) |
| `ScenarioPage` | Writes the records' SCENARIO PLAY DATA page for one block of the save (1 single play, 0 network play): for each scenario the player has opened, its two clear ... |
| `format_single_play_scenario_clear` | Writes the single play SCENARIO PLAY DATA page (ScenarioPage of block 1) |
| `ItemPage` | Writes the records' BATTLE AND TEAMWORK DATA page for one block of the save: healing items used, the share of each kind of weapon (blunt, firearms, bare hands, ... |
| `format_single_play_battle` | Writes the single play BATTLE AND TEAMWORK DATA page (ItemPage of block 1) |
| `format_single_play_special_achievement` | Writes the single play SPECIAL DATA page: the scenarios cleared without using a weapon (marked in the lower four bits of the scenario record's clear marks, ... |
| `FoundPage` | Writes the records' SP ITEM DATA page for one block of the save: the special items found in each opened scenario (20 each, from item 160), then the ones found ... |
| `format_single_play_special_item` | Writes the single play SP ITEM DATA page (FoundPage of block 1) |
| `Records_FormatNetworkPlay` | Writes the network play BASIC DATA page (PlayPage of block 0) |
| `format_network_play_scenario_clear` | Writes the network play SCENARIO PLAY DATA page (ScenarioPage of block 0) |
| `format_network_play_battle` | Writes the network play BATTLE AND TEAMWORK DATA page (ItemPage of block 0) |
| `format_network_play_special_records` | Writes the network play SPECIAL DATA page: as the single play one, but each fastest time and highest score is given twice, for free mode and for scenario mode |
| `format_network_play_special_item` | Writes the network play SP ITEM DATA page (FoundPage of block 0) |
| `test_collection_entry_available_bit` | Answers 1 when COLLECTION entry `bit` can be bought by save slot `who` (-1 counts as slot 0), from the save's "on sale" marks (gCollectionOnSaleBits, one ... |
| `handle_collection_grid_category` | The COLLECTION's grid, one frame of the player's buttons: left and right move one cell, up and down one row of eight (the page shows 16 cells and scrolls by a ... |
| `run_collection_purchased_soundtrack` | COLLECTION screen 7, the sound player: a window lists the music and voices the player has bought |
| `apply_purchased_collection_unlocks` | COLLECTION screen 9, leaving: turns what the player bought into the game's unlocks |
| `test_collection_entry_purchased_bit` | Out: 1 when COLLECTION entry `bit` has been bought by save slot `who` (-1 counts as slot 0), from gSystemSaveSeen; else 0 |
| `MenuText_DrawGradientBoxes` | Draws a box for each of n layout items with a colour at each corner (c0 to c3), so the colour fades across it |
| `draw_collection_return` | Draws the COLLECTION's "Return to top menu?" window: the frame (mode 1), or the frame with the question, Yes, No and the cursor (mode 2) |
| `draw_collection_animated_modal_frame` | Draws a COLLECTION window's white cover while it opens or closes: it starts as a thin line and grows (or shrinks) in width and height with the cover's ... |
| `build_single_play_record_page` | Writes single play records page `kind` (0 basic, 1 battle and teamwork, 2 scenario, 3 special, 4 SP items) and sizes the scroll bar: 13 lines fit on screen; ... |
| `draw_collection_segmented_scrollbar` | Draws a scroll bar's handle as a stack of 8-dot pieces (layout picture 103) at x |
| `draw_record_page_fraction` | COLLECTION screen 4, drawn: the picture being viewed (its pieces), the arrows, and "page / pages". The name's "page fraction" is that "page / pages" counter |
| `draw_collection_purchase_yes_no_price` | Draws the COLLECTION's "Obtain it?" window: the entry's description, its price in points, Yes and No with the cursor |
| `draw_collection_costume_preview` | COLLECTION screen 5, drawn: the window with the costume's picture and its description lines, and the warning lines for a costume of the same type |
| `draw_collection_sound_browser_track_rows` | Draws the sound player's window: up to four lines from the first shown, each with its name and the track chosen, the chosen line glowing red, the scroll bar, ... |
| `build_network_play_record_page` | Writes network play records page `kind` (0 basic, 1 battle and teamwork, 2 scenario, 3 special, 4 SP items) and sizes the scroll bar: 13 lines fit on screen; ... |
| `Records_RunScreen` | Main menu entry 3, the records screen (the player's play records from the memory card), one frame at a time |
| `open_collection_purchase_modal_animation` | An "Obtain it?" step: opens the window (its cover goes from solid to clear), then goes to the next step |
| `close_collection_purchase_modal` | The last "Obtain it?" step: closes the window (its cover goes from clear to solid), then back to the grid |
| `draw_collection_catalogue_navigation` | Draws the COLLECTION grid's help line: three button pictures and their three words |
| `update_collection_catalogue` | COLLECTION screen 2, the grid: runs its step (gGridSteps), draws the screen, and, for an entry on sale or bought, its description, "(obtained)" when bought, ... |
| `dispatch_collection_state` | The COLLECTION, one frame: counts the cursor's timer down and runs the current screen |
| `initialize_collection_menu_points` | COLLECTION screen 0: takes the player's points from the save, clears the marks of the loaded voice archives (clear_voice_archive_slot_bytes), starts the menu ... |
| `advance_collection_opening_delay` | COLLECTION screen 1: draws the grid while the 30 frames (1 second) of the fade in run, then goes to the grid (screen 2) |
| `dispatch_collection_purchase_dialogue` | COLLECTION screen 3, "Obtain it?": runs its step (gObtainSteps: wait, open, the question, pay, short of points, close) and draws the grid with the window over ... |
| `animate_collection_points_deduction` | An "Obtain it?" step: the points count down by m->rate a frame (O skips to the end) to what is left after paying |
| `handle_collection_purchase_yes_no` | An "Obtain it?" step, the question: left and right move between Yes and No |
| `run_collection_costume_information_modal` | COLLECTION screen 5, a costume bought: opens a window with its picture and description, waits for X, closes it |
| `draw_collection_movie_group_or_clip_list` | Draws the movie player's window: while choosing a scenario (steps 3 and 10), four scenario names with the cursor and scroll bar; while choosing a movie (step ... |
| `run_collection_purchased_movie_group` | COLLECTION screen 6, the movie player: the movies bought, grouped by scenario (opening, Outbreak, Below Freezing Point, The Hive, Hellfire, Decisions ... |
| `run_collection_prerecorded_movie` | Plays the movie the player chose in the movie player: stops the menu's movie and music, starts the cut scene (DemoCut_Start), waits for it to start (150 ... |
| `run_collection_exit_yes_no_modal` | COLLECTION screen 8, "Return to top menu?": a window with Yes and No (No chosen first) |
| `run_collection_purchased_picture_viewer` | COLLECTION screen 4, the picture viewer: shows the pictures bought, one page at a time |
| `set_collection_entry_purchased_bit` | Marks COLLECTION entry `bit` as bought for save slot `who` (-1: for all three) |
| `build_purchased_picture_page_counts` | Counts the pages of all the pictures bought (some have more than one) for "page / pages", and opens the viewer on the entry the cursor was on (or the first one ... |
| `step_purchased_picture_pages` | Turns the picture viewer one page back (`up` set) or on |
| `build_purchased_movie_groups` | Builds the movie player's lists: the scenarios that have movies bought (up to seven groups), each with its movies, and puts the cursor on the movie the grid's ... |
| `build_purchased_sound_collection_rows` | Builds the sound player's list of the music and voices bought, and puts the cursor on the one the grid's cursor was on, with four lines shown |
| `draw_collection_grid_of_sixteen` | Draws the COLLECTION grid: the list's tabs, its name, the scroll bar, the blinking cursor, and sixteen cells (two rows of eight) from the first row shown |
| `draw_collection_category_tabs` | Draws the five list tabs, dim, then the chosen list's tab lit |

### [collection_f2.c](collection_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Collection_Start` | Starts File 2's COLLECTION menu in the task's memory: first the shop's pictures and work area, then the COLLECTION's own (gCollectionWork) with its areas of ... |
| `CollectionChoice_Draw` | The COLLECTION choice screen: its title and two entries (the one not picked is greyed), the frame and the centred heading, then the four lines about the picked ... |
| `CollectionChoice_RunTask` | The task of the choice screen (COLLECTION or DATA CONVERT): fades in and waits for a choice |
| `Collection_RunTask` | The COLLECTION's task: loads the shop's sound bank (func_001DAC90) and sets the menu's work up, waits until the task is ready before going to the list ... |
| `Collection_RequestExit` | Asks the COLLECTION to shut down: clears the per-frame drawing jobs (clear_frame_callbacks), moves the task on to its leaving step (4) and loads font 6 |
| `CollectionPictures_Enter` | Moves the COLLECTION to its picture screen (mode 2) with the given entry and takes the list's two drawing jobs off the jobs run each frame |
| `CollectionPreview_Enter` | Moves the collection menu to mode 3 with the given selection |
| `Collection_ReturnToList` | Goes back to the list screen (mode 1, nothing picked) and moves the task back to its screen-running step (2) |
| `CollectionChoice_DrawText` | Draws the small title above the two choices (D_0056BC60 picks its text) and the two plain lines COLLECTION and DATA CONVERT, the picked one lit; ... |
| `CollectionPictures_Setup` | Sets up the picture screen's work area: clears its counters and takes about 520 KB (0x82000 bytes) of graphics memory for the picture |
| `Collection_SwitchScreen` | L1 goes to the previous screen number and R1 to the next one; R1 wraps from 6 to 2, and L1 from 2 goes to the list (1) |
| `Collection_BuildPictureFileName` | Builds the file name of entry i's picture from its name, or leaves it empty |
| `Collection_ReadStick` | Turns the left stick into the four direction marks the d-pad (the cross of direction buttons) uses: right 8, left 4, down 2, up 1, kept in ... |
| `LimitHigh` | Keeps the value at v from going past max |
| `SetCapped` | Stores x in the value v points at, but never more than max |
| `SetFloored` | Stores x in the value v points at, but never less than min |
| `KeepCovered` | Moves a picture's place (the value v points at) so that the picture, size dots long, still reaches edge, and no empty screen shows past it |
| `PullBack` | Takes by away from the value v points at |
| `CollectionPicture_ZoomAboutCentre` | Zooms the picture (640 by 402 dots) from shown toward zoom about its middle, keeping it over the screen |
| `CollectionPictures_Run` | The COLLECTION's picture screen: loads the picked entry's picture and fades it in, then lets the player zoom and scroll it, show or hide the help (triangle, ... |
| `CollectionPictures_Leave` | Hands the picked entry back to the list screen (the shop list shows it again), puts the list's drawing jobs back on the jobs run each frame and frees the ... |
| `CollectionPictures_Draw` | The picture screen's drawing job (run each frame while drawing): in its steps 5, 10 and 11 it draws the picture, then the frame unless it is hidden (unk3D 1, ... |
| `DrawMenuLines` | Draws a list of lines (it ends with an empty place, NULL) from (x, y), 22 pixels (0x16) apart |
| `CollectionFrame_Draw` | Draws the menu's frame at (x, y): its boxes, the background box w by h, then its help lines |
| `CollectionPreview_Draw` | The preview screen's drawing job (CollectionPreview_Setup adds it to the jobs run each frame): the list behind it, black bars, in step 4 the entry's 3D parts, ... |
| `CollectionPreview_Setup` | Sets up the preview screen's list of entries and adds its drawing job to the jobs run each frame |
| `CollectionPreview_Leave` | CollectionPreview_Leave: closes the preview and goes back to the list it was opened from |
| `CollectionPreview_LoadItems` | CollectionPreview_LoadItems: notes which 3D models the picked Collection entry is made of |
| `CollectionPreview_Run` | The COLLECTION's preview screen: shows the picked entry's items, loading them one model at a time, then lets the player turn them (R2 0x40 one way, L2 0x80 the ... |
| `CollectionEntry_DrawText` | Prints the picked entry's text: it decodes the hidden (inverted) text first, and draws nothing for an empty one |
| `Collection_PumpFileRequest` | Moves the waiting file request on: opens the file, reads it while the game goes on, and copies it when done; state 3 cancels it and closes the file |
| `CollectionPicture_PrepareSlot` | Takes the loaded picture of request place slot: its size and dots, and halves its colour list's see-through values (the graphics chip counts full as 128, the ... |
| `CollectionPicture_DrawPackets` | Sends the picture's drawing orders to the graphics chip (one of its two lists, in turn) when there are any |
| `Collection_RequestFile` | Starts a file request for request place slot (one of the places a loaded file is kept), unless one is already running |
| `Collection_FileStatus` | Returns the state of a request place's file (slot: one of the places a loaded file is kept): 0 loading, 1 loaded and -1 for none or unknown |
| `Collection_CancelPressed` | Tells whether the cancel button (the one that leaves a Collection screen) was pressed |
| `Collection_Close` | Closes the COLLECTION menu: saves the shop's points, frees its memory, the models and the pictures (from place 0x2600, 9,728, on), stops the music streams, ... |
| `Identity` | Hands back v unchanged; it changes nothing in the game |
| `CollectionPicture_AddClutPacket` | Writes the order for the graphics chip that sends the picture's colour list (its CLUT: 256 colours, one byte of each dot picks one) |
| `CollectionPicture_AddPixelsPacket` | Writes the order for the graphics chip that sends the picture's dots (one byte each, a number into its colour list) |
| `CollectionPicture_AddDrawPacket` | Writes the picture's drawing order at p: the picture settings and one flat picture (a sprite) of it, scaled to the screen width, placed from the picture's own ... |
| `CollectionPicture_BuildPackets` | Builds the two lists of orders for the graphics chip (draw packets) that show the loaded picture: its colour table, its pixels and the drawing of it, one list ... |
| `CollectionPicture_SetTint` | Sets the tint colour of the picture in both of its drawing-order lists |

### [collection_subtitles_f2.c](collection_subtitles_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_LoadPicture` | Loads the chosen scenario's subtitle text file (the folder D_0056C040 names, then "dm", the scenario's number and ".bin") into out; with no file it marks out ... |
| `MovieSubtitles_Start` | MovieSubtitles_Start: gets a movie's subtitles ready before the movie plays |
| `SubtitlePack_Append` | Appends the source list's subtitle records (24 bytes each) to the joined list and moves each record's time (at byte 2) on by the joined list's base (the sum of ... |
| `SubtitlePack_ReadHeader` | Reads a subtitle file's header into t: where its lists start (the place kept at byte 32, 0x20), then it steps past the file's groups of lists to the number of ... |
| `MovieSubtitles_RunFrame` | The US build has an empty function here |
| `MovieSubtitles_Tick` | Once a frame: counts frames (two at 30 fps) and runs the notice's timer, a second time when PAL plays at 60 Hz |
| `CardMessageBox_Draw` | Draws the card message box, a box on the title menu that shows lines of the quit question's texts: its 15 picture pieces (from loaded picture 12, 0xC), then ... |

### [collection_unlocks_f2.c](collection_unlocks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0054D140` | Copies piece of music i of the sound player's list (its title and its text, unscrambled) into the window's title line and text line |
| `Collection_UnlockCostume` | Unlocks the costume shop entry i gives: the entry names a character and a costume number, and this switches on that costume's mark in the save (save byte 8 + ... |
| `CollectionEntry_MarkUnlockedFiles` | For each thing shop entry i gives, finds it in the list of unlockable files (ended by id 999) and switches on its mark in the save, so it stays unlocked |
| `func_0054D8C0` | Switches on mark n of the save's second unlock byte (save byte 0x25; one mark per bit, 8 to the byte) |
| `func_0054D8F0` | Switches on marks of the save's first unlock byte (save byte 0x23; one mark per bit) |
| `Unlock_SetFlag` | Switches on unlock mark n in two tables of marks kept in the save (32 marks to each 4 bytes) |
| `func_0054DC70` | Copies movie i of the movie list (its title and its text, unscrambled) into the window's title line and text line, as the function above does for the music |
| `UnlockList_Build` | Makes the sound player's list: of the game's 14 pieces of music, those bought in the shop (marked in the shop's music row), with the one picked before still ... |

### [costume_caption_tables_f1.c](costume_caption_tables_f1.c)

**File 1 only.**

### [demo_ptr_tables_f1.c](demo_ptr_tables_f1.c)

**File 1 only.**

### [demo_ptr_tables_f2.c](demo_ptr_tables_f2.c)

**File 2 only.**

### [demo_table_data_f1.c](demo_table_data_f1.c)

**File 1 only.**

### [demo_table_data_f2.c](demo_table_data_f2.c)

**File 2 only.**

### [flags_f2.c](flags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CollectionFlagsA_IsSet` | Says whether a mark is on in the first table of marks |
| `Collection_IsFlagSet` | Says whether a mark is on in the second table of marks: the things bought in the shop, one row per shop list (row 3 is the music) |
| `Collection_SetFlagBit` | Switches a mark on in the second table (the things bought) |
| `Collection_ClearFlag` | Switches a mark off in the second table (the things bought) |

### [gallery_caption_tables_f1.c](gallery_caption_tables_f1.c)

**File 1 only.**

### [lists_f2.c](lists_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UiElem_InitFromDef` | Sets one picture of the select screen (element e) up from its description d: its page of pictures and three settings that go with it, its place and size, the ... |
| `CollectionFlagsD_Test` | Out: not 0 when the save marks message n as found (one mark per message, kept from save byte 0x28) |
| `func_00551840` | Gets the select screen ready when it opens (Title_RunSelectTask's first step): the background goes black, the event list is loaded, and the screen's notes go ... |
| `player_entry_opened_bit` | Out: not 0 when the save's table of opened things marks entry `bit` in row `row` (one mark per entry; each row is 2,404 bytes long) |
| `CollectionFlagsC_Test` | Out: not 0 when the save marks event n of scenario `row` as found (one mark per event, kept from save byte 0x50) |
| `CollectionRecord_GetEntryValue` | Out: one of a scenario's saved numbers from the save's records (kept from save byte 0xF0): number k of entry i in block `block` of row `row`. The select screen ... |
| `CollectionRecord_GetValue` | Out: number i of block `block` of row `row` of the save's records (kept from save byte 0xF0) |
| `build_select_listsF2` | Sets the select screen up when it opens (its state 6): clears the players' earlier picks, reads three of the save's unlock marks (bought in the COLLECTION's ... |
| `PickList_SumCounts` | Out: how many extra characters the eight pick lists hold in all (each list is one place of the extra characters' wheel) |
| `PickList_Add` | Adds extra character id to pick list `row` (one place of the extra characters' wheel), unless it is already there or the list (32 places) is full |
| `func_00552120` | Out: not 0 when the save marks extra character n as unlocked (one mark per character, kept from save byte 0x10; the shop sets them, ... |
| `PickList_Rebuild` | Empties the eight pick lists, then puts every unlocked extra character (of the 128 in the table of unlockable extra characters) in the list its entry names, ... |
| `build_row_entry_lists` | Lists the costumes each of the eight characters can wear: costume 0 always, then each of costumes 1 to 7 the save marks as opened (save byte 8 + the character, ... |
| `build_extra_item_lists` | Fills each scenario's second list (the messages found): for scenarios 1 to 11 the found ones of its own twenty messages (from message 160); then for scenarios ... |
| `go_to_scenario_stepF2` | Sends the select screen to the scenario step (state 8), at its start |
| `func_00552B70` | Sends the select screen to the character step (state 9), at its start |
| `func_00552B90` | Sends the select screen to the partners' step (state 10), at its start |
| `go_to_mode_list_step` | Sends the select screen to the difficulty step (state 11), at its start |
| `func_00552BD0` | Sends the select screen to the first yes/no list (state 12), at its start |
| `func_00552BF0` | Sends the select screen to the second yes/no list (state 13), at its start (written through the shared action view, whose first byte is the screen's state) |
| `func_00552C60` | Sends the select screen to the extra characters' wheel (state 15), at its start |
| `Scenario_ItemListMode` | Out: which list the scenario step shows: 1 the events found (step 3), 2 the messages found (step 6), 0 the scenario's description |
| `draw_scenario_stepF2` | Draws the scenario step of the select screen, every frame: the wheel of scenario names, and below it either the chosen scenario's description or one of its two ... |
| `run_character_stepF2` | The character step of the select screen (state 9), one frame at a time: the player turns a wheel of the eight characters with left and right, picks a costume ... |
| `character_item_list_mode` | Out: which list the character and partner steps show: 1 the events found (step 6), 2 the messages found (step 7), 0 none |
| `func_00554870` | The select screen's drawing for the character, partner and state 15 steps (9, 10 and 15), registered as a render callback: it calls the drawing of the step the ... |
| `draw_character_stepF2` | Draws the character step and the partner step (select states 9 and 10), every frame |
| `get_pick_list_entry` | Out: entry i of pick list `row`. Name: worked out from what it does |
| `find_unlock_file_index` | Out: the place in the extra characters' table (D_0035A080, ending at id 999) of the one whose id is n - 1, or -1 for none (n 0 or not found) |
| `draw_select_step_15F2` | Draws select state 15, the extra characters (the people the save has unlocked beyond the eight), every frame |
| `run_partner_stepF2` | Select state 10, the partners' step, one frame at a time: the character step's wheel again, once for the second character and once for the third ... |
| `wait_scene_stream_ready` | Waits until a scene's movie, or its music, has loaded and can start |
| `Title_SaveDemoOptionsF2` | Keeps a copy of the player's options (button layout, vibration, sound, volumes, screen position, brightness, language) when the options screen opens, so a ... |
| `copy_options_from_screen` | Puts the options copy kept by Title_SaveDemoOptionsF2 back into the player's options (the shared title code's Title_RestoreDemoOptions does the same job; File ... |
| `draw_install_overlay` | Draws the hard disk install screens every frame, once the title screen's own step has passed its start (its step number 2 or more): the progress page (pages 3 ... |
| `Options_RunScreen` | File 2's options screen, one frame at a time |
| `HddInstall_RunScreen` | File 2's hard disk install screens, one frame at a time: it fades in, runs the install pages (HddInstall_RunPage) until they reach page 100 (done), fades out ... |
| `step_options_menu` | File 2's options menu, one frame at a time: the list of option screens |
| `Menu_ClearSubScreen` | Clears the yes/no question's notes (its answer, step and counters) before a question opens |
| `draw_options_menu` | Draws the options menu every frame: its frame, the title in bigger letters, and under it each option's name, centred in a box |
| `step_screen_position_screen` | The screen position option, one frame at a time: the player moves the whole picture on the TV. Holding left and right moves it across one step at a time (-10 ... |
| `step_sound_screen` | The sound option, one frame at a time: up and down pick a line (output, music volume, effects volume, back), left and right change it, and each change is heard ... |
| `step_pad_settings_screen` | The controller option, one frame at a time: two lines, the button layout (A to F, six layouts) and vibration (on or off) |
| `draw_pad_settings_screen` | Draws the controller option every frame: its boxes (the chosen line lit, the button rows in the layout's colour, the vibration on or off picture), the names of ... |
| `draw_screen_position_screen` | Draws the screen position option every frame: its boxes, a centred title and two help lines, then how far the picture is moved across and down (the down value ... |
| `LowerBrightness` | One step darker for the brightness being set (brightness runs from 57 to 163, 128 the middle; off is how far it is from the middle): a step of 2 below the ... |
| `RaiseBrightness` | One step brighter for the brightness being set (57 to 163, 128 the middle; off is how far it is from the middle): a step of 2 below the middle and of 1 above ... |
| `step_brightness_screen` | The brightness option, one frame at a time: left and right make the picture darker or brighter (57 to 163, 128 the middle), and the change shows at once |
| `Travel` | Out: how far the brightness marker moves for v steps (a fixed number of screen dots a step) |
| `func_0055D0C0` | Draws the brightness option every frame: its boxes, the marker on the bar moved by the value (a step below the middle counts half), the colour test picture, ... |
| `step_data_screen` | The data option, one frame at a time: save the options to the memory card (line 0), load them (line 1), and autosave on or off (line 2) |
| `func_0055DF80` | PAL's sound screen: the choices' boxes are as wide as their texts, which differ by language |
| `draw_data_screen` | Draws the data option every frame |
| `func_0055EF20` | The hard disk option (on the longer options list), one frame at a time: whether the game reads its files from the hard disk or from the disc |
| `draw_file_source_prompt` | Draws the hard disk option every frame: its boxes, the mark on the chosen answer, and its lines (the line for the other answer is left out), with the two lines ... |
| `CentreX` | Out: where text msg starts so that it is centred on the 640-dot screen, at 10 dots a letter |
| `draw_quit_confirm_screen` | Draws the question "leave the game for the network settings program?" every frame: three lines of text, the two answers (the chosen one in a second colour) and ... |
| `step_quit_confirm_screen` | The network settings line of the options, one frame at a time: a yes/no question |
| `yn_scecom_reboot` | Leaves the game for another program on the disc: the network settings program (cdrom0:\NTGUI2\YN_FILEJ.BIN) |
| `draw_install_prompt` | Draws the frame and the title of the "install to hard disk" screens |
| `draw_install_progress` | Draws an install page every frame: its boxes, the progress bar (as long as the share copied; page 10 has none) with the moving picture beside it and its two ... |
| `Shop_DrawPoints` | Draws a number (w->value, 0 or more) in the collection's digit pictures (ids 0x15 to 0x1E), from the right: each digit 16 dots left of the one after it |
| `StartWheelMove` | Starts the wheel turning towards the next entry: hides the arrows, plays the turn sound and starts every entry's move (8 frames) |
| `skip_empty_wheel_row` | When the wheel stops on a row with nothing in it, turns it on to the next row (the previous one when it turns back) and starts that move |
| `remove_picked_id` | Takes entry id out of pick list `row`, moving the entries after it up one place |
| `move_wheel_entries` | Moves each entry of the wheel one frame along, at a speed that rises and falls smoothly (a sine) |
| `setup_wheel_element` | Sets picture n of the wheel screen up before the wheel is built: the names 0 to 8 hidden at the wheel's third place, the places 9 to 0x12 hidden at their own ... |
| `place_wheel_entries` | Puts the wheel's entries at their places, starting from entry 0, before the wheel first shows |
| `set_choice_picture` | Sets the picture of choice element 0x5F for kind k (0 the character, 1 and 2 the partners), from its description, when that element is in use |
| `setup_rank_elements` | Gets the scenario step's pictures ready for its events list: hides the wheel and its pieces, shows the list's frame and record marks for the chosen scenario's ... |
| `setup_choice_rank_elements` | Gets the character step's pictures ready for the events list: as setup_rank_elements, for the choice screen's own pictures (0x39 to 0x5D and 0x6A), and hides ... |
| `func_0055B3B0` | Starts each entry of the wheel on its way to the next place (the previous one when turning back): where it starts and stops (the wheel is 680 dots round, ... |
| `step_wheel_off_entry` | Turns the wheel off an entry that cannot be picked now: place 9 never; place 8 (the extra characters) only when some are unlocked; the entry already taken by ... |
| `draw_screen_pieces` | Draws the memory card screen's background every frame: the moving panel and the pieces listed in D_0056A030, with picture 0xC. Name: worked out from what it ... |
| `start_scene_music` | Starts a scene from the collection's movie list and notes how in gSceneMusicState (read by wait_scene_stream_ready and finish_scene_when_movie_ends) |
| `func_0055BC70` | The memory card load screen opened from the select screen, one frame at a time: fade in, run the memory card screen (loading), fade out |
| `start_recorded_scene` | Starts a scene from the collection's list (rec: the scenario, two numbers and a letter; -1 for none) |
| `finish_scene_when_movie_ends` | Out: 1 once the scene's movie is over (it stops the scene's music then), else 0 |
| `CountRows` | Counts the wheel's places: eight characters, and one more (the extra characters) when any is unlocked |
| `rebuild_pick_lists` | Rebuilds the lists of extra characters for a pick (mode 0 the player, 1 the first partner, 2 and 3 the second): every unlocked one, but leaving out those the ... |
| `HasBit` | Out: bit i of word w (not 0 when it is set) |
| `fill_play_summary_menu` | Fills the records screen's lines with a player's play summary: the play time, the points held, nine percentages of the counts, the distance walked, two values ... |
| `fill_character_records_menu` | Fills the records screen's lines with a player's records for one character (id) and one of its entries |
| `fill_character_entries_menu` | Fills the records screen's lines with character id's name and the titles of the entries the player has opened |
| `func_00561E20` | Fills the records screen's lines with the opened items of character id's range and those listed under it, and puts them in the screen's list |
| `fill_player_records_menu` | Fills the records screen's lines with a player's record counts and the four percentages of Save_GetTallyPercents |
| `list_opened_entries` | Puts the entries 1 to 0xB a player has opened in the records screen's list |
| `SetScroll` | Works out a records list's scroll bar: the handle's length (len long in all) and its step for n entries, when there are more than fit on screen (most) |
| `fill_picked_list` | Fills the records list of the given kind and sets its scroll bar |
| `Records_RunScreenF2` | The records menu, one frame at a time: up and down pick one of its two lists, confirm opens it, the back button leaves |
| `func_00562A20` | The records lists, one frame at a time, by the page the player is on (RW->unk6): pages 0 to 2 are the lists (left and right change the page, up and down scroll ... |
| `draw_records_menu` | Draws the records menu every frame: its boxes, the chosen line lit, the title and the help lines |
| `func_00563450` | Draws the records list's last page every frame: its boxes, the title, the two help lines, six lines of the list from the top shown, the chosen entry's text and ... |
| `func_005638A0` | Draws the records lists every frame: the frame, the tabs (the chosen one lit), the scroll bar, the title, the help lines for the page, then the page's lines ... |
| `LeaveList` | Starts the list's rows sliding out, the last row first |
| `func_00557110` | Draws the difficulty step of the select screen every frame: its pictures opening and closing, the rows, the cursor and the difficulty names |
| `step_main_menu_list` | The difficulty step of the select screen (state 0xB), one frame at a time: the rows slide in one by one, up and down move the cursor, confirm picks a ... |
| `func_00557DC0` | Draws the select screen's two-row lists every frame: like func_00557110, with the rows' names from the text table and the fading pictures picked by which list ... |
| `func_00558430` | The first two-row list of the select screen (select state 12), one frame at a time: the rows slide in, up and down move the cursor, cancel goes back to the ... |
| `func_00558970` | The second two-row list of the select screen, one frame at a time: as func_00558430, but its choice goes to gBootInfo.extraChoice[1] and it always fades out to ... |
| `run_select_step_15F2` | Select state 15, the extra characters, one frame at a time: a wheel of eight places, each with a row of the unlocked extra characters |

### [listscreen_f2.c](listscreen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemId` | The id of entry i of a shop list |
| `Collection_LoadPictures` | Loads the shop's pictures from PRIZE.TEX: each packed picture is unpacked and kept in the picture slots from 0x2600 (9,728) on |
| `Collection_FreeModels` | Frees the COLLECTION's 3D models and their textures (and the models' motions when keep is 0), so a movie has room |
| `Collection_ResetView` | Puts the COLLECTION's camera back where it starts: 550 game units back, 105 up, looking at a point 100 units in front at the same height |
| `Shop_CountPoints` | The shop's first steps, once a frame: starts on list 0 with the player's points (at most 999,999,999), then runs the screen (Shop_RunState) |
| `Shop_RunState` | Runs the shop screen once a frame, by its state (next): 0 open it (its drawing turned on, the fade started); 1 wait 10 frames; 2 browse the lists; 3 buy; 4 the ... |
| `Shop_DrawScreen` | Draws the shop screen each frame: its title, the list and the points, then what the state shows |
| `Shop_ChangeList` | Turns to the next list (when next is 1) or the previous one, round the five, with the change sound |
| `Shop_ReadPickedEntry` | While browsing, reads the picked extra: its two lines of text, its cost, its id, and whether it is on sale (row A) and obtained (row B of the bought marks) |
| `Shop_BrowseStep` | Browsing the lists, once a frame |
| `Shop_BuyStep` | Buying an extra, a step a frame (sub): 0-1 wait; 2 the window grows open; 3 the "get it?" question; 4 the points count down; 5 after "not enough points", ask ... |
| `Shop_ConfirmPurchase` | The "get it?" question: left and right move between Yes and No |
| `Shop_CountPointsDown` | Counts the points down, one step a frame, with a ticking sound; confirm jumps to the end |
| `Shop_AnimateWindow` | Opens a window (closing 0) or closes it (closing 1), a step a frame, with a box that covers it |
| `Shop_DrawPrompts` | Draws the three prompts along the bottom of the screen: "change list", "OK", "back". Name: worked out from what it does |
| `Shop_DrawScrollBar` | Draws a scroll bar: a knob of (rows - steps) blocks, each 8 dots high (at least one block), at x |
| `Shop_DrawLeavePrompt` | Draws the "return to the title screen?" window and, once it is open (its window step at 2), the cursor and Yes / No |
| `Shop_DrawTabs` | Draws the five list tabs dim, then the picked list's tab lit |
| `Shop_DrawList` | Draws the list: the window, the tabs, the list's title, the scroll bar and the cursor, then the page's 16 squares in two rows of eight |
| `Shop_DrawBuyWindow` | Draws the buying window: once open (its window step at 2), "get it?", Yes / No, the extra's two lines of text and its cost |
| `Shop_DrawGrowingBox` | Draws window k's box as it grows or shrinks: unk70 runs from 0 (full width) to 4 (no width), a quarter less each step; unk74 runs from 0 (full height) to 3 (2 ... |
| `Shop_GroupMovies` | Sorts the obtained movies (list 2) into their scenario groups (up to seven), in the order they come, keeping the picked movie picked |
| `Shop_MoviesStep` | The movies' window, a step a frame (sub): 0-2 open it with the movies grouped by scenario, on the picked movie's group; 8 pick a movie; 9 play it; 3 (cancel ... |
| `Shop_PlayMovie` | Plays the picked movie with its subtitles, a step a frame, until it ends or the player presses confirm or cancel |
| `At16` | Number i of a list of whole numbers (each 2 bytes) |
| `Shop_SoundPlayerStep` | The music window, a step a frame (sub): 0-2 open it with its tracks listed (UnlockList_Build); 3 pick a track and its version, and play it; 4-5 close the ... |
| `Shop_DrawSoundPlayer` | Draws the music window: once open, the cursor's bar, four tracks from the first shown with their version numbers, the scroll bar, and the prompts ("play", ... |
| `Shop_LeaveStep` | The "return to the title screen?" question, a step a frame (sub): 0-2 open it; 3 Yes or No (left and right move); Yes fades the music and the screen out and ... |
| `Shop_ApplyAndLeave` | Leaves the shop |
| `Shop_DrawMovieList` | Draws the movies' window: once open, at step 3 (or 10) four scenario groups from the first shown, at step 8 four movies of the picked group; each with the ... |

### [record_tables_f1.c](record_tables_f1.c)

**File 1 only.**

### [record_tables_f2.c](record_tables_f2.c)

**File 2 only.**

### [wheel_pictures_f2.c](wheel_pictures_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `fill_wheel_pictures` | Chooses the pictures on the turning character wheel of File 2's select screen |

Made by `tools/signs.py`.
