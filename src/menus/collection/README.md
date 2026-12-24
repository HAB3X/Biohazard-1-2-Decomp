# Collection

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **collection**

**This folder:** The Collection menu, its list screens and unlock flags.

Built into DEMO.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [charsync_f2.c](charsync_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CollectionFlagsA_IsSetByte` | CollectionFlagsA_IsSetByte: says whether one thing in the Collection (the gallery of unlocked extras) is unlocked, from the first table of on/off marks |
| `CollectionFlagsB_IsSetByte` | CollectionFlagsB_IsSetByte: the same question for the second table of on/off marks |

### [collection_f1.c](collection_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_collection_background_and_heading` | Draws the collection menu's background sprites and its heading text |
| `return_collection_to_interactive` | A menu cursor's reset: state 2, step 2, frame 0 |
| `draw_collection_reward_points_decimal` | value as decimal digits (strings 0x15 on), right to left from the place of gCollectionLayout[22] |
| `draw_collection_layout_sprites` | Draws n menu items: pictures from font, or boxes, in color |
| `DemoWork_Release` | Lets go of the demo work (gDemoWork = NULL) and stops the three stream channels |
| `Demo_MoveListCursor` | A menu cursor moved by up (4) or down (8) step at a time within 0..max-1; a sound when it moves |
| `run_collection_menu_task` | Collection menu task: clears the text queue and runs the menu's current state |
| `Menu_ClearSubScreen` | Clears the sub-screen's step and cursor, back to the menu (static, defined before its callers: they keep v0 free of their own temporaries across the call) |
| `step_disc_source_screen` | The disc or hard disk screen (where the game reads its files): fades in, Circle (0x10) takes the choice, left and right (4, 8) switch it, fades out and leaves; ... |
| `RecordsMenu_Draw` | The records menu drawn: its boxes, the picked line lit, title and prompts (as File 2's draw_records_menu) |
| `func_00552840` | The record page drawn: its boxes with the page's tab lit, the scroll bar (pieces of 16 down its length), the title for the kind of play, the prompts, and the ... |
| `clear_collection_menu_context` | Clears the collection menu's state |
| `begin_collection_catalogue_ten_update` | Steps of the menu's state machine |
| `finish_collection_catalogue_delay` | Counts a wait down and moves the collection menu to its next step when it ends |
| `initialize_collection_purchase_dialogue` | Moves the collection menu to the next step and sets a one-frame wait |
| `finish_collection_purchase_delay` | Counts a wait down and, when it ends, moves the purchase dialogue on with "no" as the default answer |
| `finish_collection_insufficient_points` | Counts a wait down and then returns the menu to step 3 once the not-enough-points notice has been shown |
| `finish_collection_purchase_close_delay` | Counts a wait down and moves the purchase dialogue on to its next step |
| `tick_collection_cursor_blink_countdown` | Counts the cursor's blink timer down to zero |
| `animate_collection_modal_open_or_close` | One frame of the collection modal's cover fade, with sound: opening (closing 0) takes the cover's alpha from 0xFF down to 0, closing (closing 1) takes it from ... |
| `MenuText_DrawList` | Draws n menu texts in color: the textured ones from their font entry (D_00559690), the others as filled boxes |
| `Options_RunScreen` | The options screen: sets its work up from the task (picking itemCount and extended by flag 0x52 and D_003065A1), runs it (step_options_menu); while unk15C is ... |
| `step_pad_settings_screen` | The controller settings screen: Circle (0x10) accepts, 0x4000 restores the defaults, up and down pick a line, left and right change it (turning vibration on ... |
| `MarkerTravel` | How far the brightness marker moves for v steps |
| `step_brightness_screen` | The brightness screen: left and right (4, 8) set the brightness (two a step below 0x80 and from it, one above), shown as it goes; Circle (0x10) keeps it, ... |
| `step_position_screen` | The screen position screen: the directions (held: 8 right, 4 left, 2 down, 1 up) move the picture, 0x4000 centres it, Circle (0x10) keeps it |
| `step_save_data_screen` | The save data screen: save, load, or auto save on and off (left and right on the third line); Circle (0x10) leaves |
| `HddInstall_RunScreen` | The demo screen's pages: sets its work up, runs the pages (HddInstall_RunPage) until page 100, then goes back to the title |
| `HddInstall_DrawFrame` | Draws the page's boxes (6 once past page 10, 15 before) and its heading centred |
| `HddInstall_DrawProgress` | A page of the demo: its boxes, the bar (page 10 has none), the two prompts and the heading |
| `PageCount` | A count as a page shows it (at most 9999) |
| `PlayPage` | The record pages, each filling gRecordPageLines's lines for one file's block of the save and returning how many there are |
| `Collection_FirstPlayPage` | Returns the first play-record page (calls PlayPage with 1) |
| `ScenarioPage` | Each of the five scenarios' two counts, its records' nine counts in four columns, and its items |
| `format_single_play_scenario_clear` | Returns the single-player scenario clear records page |
| `ItemPage` | The use of items (func_0034D3C0's shares) and the file's six counts |
| `format_single_play_battle` | Returns the single-player battle records page |
| `format_single_play_special_achievement` | Page 4 of file 1's records: the scenarios with either set of flags, their four times and four amounts |
| `FoundPage` | The descriptions found: each scenario's 20 (from 160), then the first 160 in eight groups |
| `format_single_play_special_item` | Returns the single-player special item records page |
| `Records_FormatNetworkPlay` | File 0's pages |
| `format_network_play_scenario_clear` | Returns the network-play scenario clear records page |
| `format_network_play_battle` | Returns the network-play battle records page |
| `format_network_play_special_records` | Page 4 of file 0's records: as format_single_play_special_achievement, with each time and amount in two columns |
| `format_network_play_special_item` | Returns the network-play special item records page |
| `test_collection_entry_available_bit` | 1 when who (-1: the first) has bit in D_00305DF4 |
| `handle_collection_grid_category` | The records list's controls: up and down move the entry (a page of 16 from unk10), left and right jump eight, L1 and R1 change the list; 0x20 opens the record ... |
| `run_collection_purchased_soundtrack` | The record window: opens, picks a record (unk2D from unk2E) and turns its pages (D_005A4082), shows one (a movie or a picture) with 0x20, and closes |
| `apply_purchased_collection_unlocks` | Leaving the records: marks what the records seen unlock (the second and fifth lists), then saves |
| `test_collection_entry_purchased_bit` | The same in gSystemSaveSeen (the records seen) |
| `MenuText_DrawGradientBoxes` | Draws a coloured rectangle for each of n menu text boxes |
| `draw_collection_return` | The yes/no window over the records (unk35 2: with the cursor and the question) |
| `draw_collection_animated_modal_frame` | Draws the collection screen's popup frame, growing it from a thin line to its full size as it opens |
| `build_single_play_record_page` | Builds the records page of a single-play category and sets its scroll bar from the number of lines |
| `draw_collection_segmented_scrollbar` | Draws the collection screen's scrollbar as a stack of segments at the scroll position |
| `draw_record_page_fraction` | A record's page drawn, with the page's number and the pages in all |
| `draw_collection_purchase_yes_no_price` | The record's window over the records (unk35 2: with the yes/no cursor, the question, the record's text and cost), and the not-enough-points message (unk36) |
| `draw_collection_costume_preview` | The record window drawn (unk35 1: without its text) |
| `draw_collection_sound_browser_track_rows` | The record list window (unk35 1: without its list): the picked line lit with its scroll bar, four records with the number of times each was seen, and the ... |
| `build_network_play_record_page` | Builds the records page of a network-play category and sets its scroll bar from the number of lines |
| `Records_RunScreen` | Records_RunScreen: the Records screen of the Collection menu, one frame at a time |
| `open_collection_purchase_modal_animation` | A menu screen's step: plays the purchase modal's opening fade (the cover goes from opaque to clear), then goes on |
| `close_collection_purchase_modal` | Plays the purchase modal's closing fade (the cover goes from clear to opaque), then hands control back to the collection screen |
| `draw_collection_catalogue_navigation` | The help line: three texts and three button pictures |
| `update_collection_catalogue` | The record's page: its step, the menu's drawing, the record's text when it is bought or seen, a note when seen, and otherwise its cost in full width digits (up ... |
| `dispatch_collection_state` | Runs the screen's step, and while it shows the records (screens 2-7) restarts the movie every 30 minutes |
| `initialize_collection_menu_points` | Screen 0: starts the records: 30 frames, the save's number, sound and movie |
| `advance_collection_opening_delay` | Screen 1: draws while the wait runs |
| `dispatch_collection_purchase_dialogue` | Runs the purchase dialogue's current step and draws the menu: background, heading, entry grid, points and, from step 2, the yes/no price box |
| `animate_collection_points_deduction` | Counts value down to low (button 0x20 at once); then marks the record picked as seen |
| `handle_collection_purchase_yes_no` | The records' buying question: left/right moves, 0x20 buys the entry when the points cover it (setting the count down's speed) or says they don't, 0x20 on "no" ... |
| `run_collection_costume_information_modal` | The records' message window: opens, waits for 0x10, closes, then back to screen 2 |
| `draw_collection_movie_group_or_clip_list` | The grouped records' window (unk35 2): while picking a group (steps 3 and 10), four groups' names, the cursor and the two prompts; while picking a record (step ... |
| `run_collection_purchased_movie_group` | The records' list window: opens, picks a list (recordList, shown from firstList), then one of its records (listRecord from firstRecord), plays it ... |
| `run_collection_prerecorded_movie` | The records' sound and movie player: stops the menu's movie, plays record recordList/listRecord's, waits for it (or buttons 0x10 or 0x20), then restarts the ... |
| `run_collection_exit_yes_no_modal` | The records' yes/no screen: opens, moves between the answers, on "yes" goes on (else plays the leaving sound and goes back to screen 9 after 30 frames), closes ... |
| `run_collection_purchased_picture_viewer` | The records list: up (8) and down (4) move, 0x10 goes back |
| `set_collection_entry_purchased_bit` | Marks record bit as seen by who (-1: all three) |
| `build_purchased_picture_page_counts` | Counts the pages of the records seen (unk20), and places the page shown (unk22) and record (unk24) on entry unk6, or on the first one seen |
| `step_purchased_picture_pages` | Turns to the page before (up) or after, moving to the next record seen when the record's pages run out |
| `build_purchased_movie_groups` | Groups the unlocked entries of D_0055BA50, and places the cursor on entry pick's line, four groups and four lines shown |
| `build_purchased_sound_collection_rows` | Lists the unlocked entries of D_0055BEF0 and places the cursor on unk6, four lines shown |
| `draw_collection_grid_of_sixteen` | The pictures list's page: sixteen cells (two rows of eight) from entry unk10, each with its picture (a lock until it is open), its number and its price, under ... |
| `draw_collection_category_tabs` | The list tabs: all five dim, then the picked list's two pictures lit |

### [collection_f2.c](collection_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Collection_Start` | Starts the Collection menu in the task's memory: the shop's work, then its own (gCollectionWork) with the draw buffers, and the list file loaded after them ... |
| `CollectionChoice_Draw` | The Collection menu's screen: its title and two entries (the one not picked is greyed), the frame and the centred heading, then the four lines about the picked ... |
| `CollectionChoice_RunTask` | The task of the choice screen (COLLECTION or DATA CONVERT): fades in, waits for a choice (left or right picks, confirm takes it, cancel leaves) and fades out, ... |
| `Collection_RunTask` | The Collection's task: sets the menu's work up, waits until the task is ready before going to the list (Collection_ReturnToList), then runs the screen the mode ... |
| `Collection_RequestExit` | Asks the task to shut down: clears the effect work, sets the task's step to 4 and loads font 6 |
| `CollectionPictures_Enter` | Moves the collection menu to mode 2 with the given selection and removes its two draw callbacks |
| `CollectionPreview_Enter` | Moves the collection menu to mode 3 with the given selection |
| `Collection_ReturnToList` | Goes back to the list screen (mode 1, nothing picked) and sets the task's step to 2 |
| `CollectionChoice_DrawText` | The small title and the two plain lines COLLECTION and DATA CONVERT, the picked one lit; CollectionChoice_Draw draws the full choice screen with its sprites |
| `CollectionPictures_Setup` | Sets up the collection screen's work area: clears its counters and reserves its video memory |
| `Collection_SwitchScreen` | L1 goes to the previous screen number and R1 to the next one; R1 wraps from 6 to 2, and L1 from 2 goes to the list (1) |
| `Collection_BuildPictureFileName` | Builds the file name of entry i's picture from its name, or leaves it empty |
| `Collection_ReadStick` | The left stick as d-pad bits into stick |
| `LimitHigh` | Keeps \*v from going past max, or below min |
| `SetFloored` | Stores x in \*v, but never less than min |
| `KeepCovered` | Moves a picture's place \*v so that its size size still reaches edge |
| `PullBack` | Subtracts by from \*v |
| `CollectionPictures_Leave` | Hands the picked entry back to the list screen (the shop list shows it again), swaps the draw callbacks back and frees the picture's video memory |
| `CollectionPictures_Draw` | Draw callback of the picture screen: in its steps 5, 10 and 11 draws the picture, then the frame unless the player hid it |
| `DrawMenuLines` | The NULL-ended lines from (x, y), 0x16 apart |
| `CollectionFrame_Draw` | The menu's frame at (x, y): its boxes, the first w by h, then its lines |
| `CollectionPreview_Draw` | Draw callback of the preview screen (CollectionPreview_Setup registers it): the list behind it, black bars, in step 4 the entry's 3D parts, the arrows and the ... |
| `CollectionPreview_Setup` | Sets up the collection menu's entry list and registers its draw callback |
| `CollectionPreview_Leave` | CollectionPreview_Leave: closes the preview and goes back to the list it was opened from |
| `CollectionPreview_LoadItems` | CollectionPreview_LoadItems: notes which 3D models the picked Collection entry is made of |
| `CollectionPreview_Run` | The Collection's preview screen: shows the picked entry's items, loading them one model at a time, then lets the player turn them, show or hide the help, move ... |
| `CollectionEntry_DrawText` | Prints the picked entry's text |
| `Collection_PumpFileRequest` | Moves the queued file request on: opens the file, reads it in the background and copies it when done |
| `CollectionPicture_PrepareSlot` | Takes slot's loaded picture: its size and pixels, halving the CLUT's alphas to the GS's range |
| `CollectionPicture_DrawPackets` | Draws the picture's GS packet (two buffers in turn) when there is one |
| `Collection_RequestFile` | Starts a request for a slot, unless one is already running |
| `Collection_FileStatus` | Returns the state of a slot's request: 0 loading, 1 loaded and -1 for none or unknown |
| `Collection_CancelPressed` | Tells whether the cancel button (the one that leaves a Collection screen) was pressed |
| `Collection_Close` | Closes the Collection menu: saves the shop's points, frees its memory, stops the music streams and resets its pointer |
| `CollectionPicture_AddClutPacket` | The GS packet that sends the picture's 256-colour CLUT |
| `CollectionPicture_AddPixelsPacket` | The GS packet that sends the picture's pixels (8 bits each) |
| `func_00546870` | Writes the picture's draw packet at p: the texture set-up and one textured sprite of the picture, scaled to the screen width, placed from the picture's own x ... |
| `CollectionPicture_BuildPackets` | Builds both draw packets for the loaded picture |
| `CollectionPicture_SetTint` | Sets the tint colour of the picture in both of its draw packets |

### [collection_subtitles_f2.c](collection_subtitles_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_LoadPicture` | Loads the picture file of the chosen scenario into the buffer; 0 when it fails |
| `MovieSubtitles_Start` | MovieSubtitles_Start: gets a movie's subtitles ready before the movie plays |
| `SubtitlePack_Append` | Appends the source's records to the destination, moving their offsets (65535 for none) to the destination's base; an empty last record of the destination is ... |
| `SubtitlePack_ReadHeader` | Reads a packed file's header into a table: its base, then past the blocks of chunk lists to the record count and the records |
| `MovieSubtitles_RunFrame` | Once a frame while a movie plays: shows the next subtitle on its frame and ends the box |
| `MovieSubtitles_Tick` | Once a frame: counts frames (two at 30 fps) and runs the notice's timer |
| `CardMessageBox_Draw` | The message box (its 15 pieces) and its three lines, one of two sets of lines by the box's kind |

### [collection_unlocks_f2.c](collection_unlocks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0054D140` | Copies the second list's row i's two texts into the screen's |
| `Collection_UnlockPicture` | Marks entry i's picture as unlocked in the picture table |
| `CollectionEntry_MarkUnlockedFiles` | Marks the files that entry i's items unlock in the system save |
| `func_0054D8C0` | Sets bit n of the second unlock byte |
| `func_0054D8F0` | Sets bits in the first unlock byte |
| `Unlock_SetFlag` | Sets flag n in both of the two unlock flag tables |
| `func_0054DC70` | The same as the row text copy for the second list, for the first list |
| `UnlockList_Build` | Lists the unlocked items of the second screen, keeping the picked one in view |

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
| `CollectionFlagsA_IsSet` | CollectionFlagsA_IsSet: says whether a mark is on in the first table of marks (D_003130D8) |
| `Collection_IsFlagSet` | Collection_IsFlagSet: says whether a mark is on in the second table of marks (gCollectionFlags) |
| `Collection_SetFlagBit` | Collection_SetFlagBit: switches a mark on in the second table |
| `Collection_ClearFlag` | Collection_ClearFlag: switches a mark off in the second table |

### [gallery_caption_tables_f1.c](gallery_caption_tables_f1.c)

**File 1 only.**

### [lists_f2.c](lists_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UiElem_InitFromDef` | Sets one picture of the screen (element e) up from its description d: its place, size and texture area, kept as its starting place too, and its colour |
| `CollectionFlagsD_Test` | Out: not 0 when bit n of the save's message flags (D_00311D58) is set, so that message has been found |
| `func_00551840` | Gets the select screen ready when it opens: makes its work (0xAD00 bytes, after the loaded event list, on a 64-byte boundary), notes the task that opened it, ... |
| `player_entry_opened_bit` | Out: not 0 when bit `bit` of row `row` of the save's opened table (D_00312758, 0x964 bytes a row) is set |
| `CollectionFlagsC_Test` | Out: not 0 when bit n of row `row` of the save's event flags (D_00311D80) is set: event n has been found in scenario `row` |
| `CollectionRecord_GetEntryValue` | Out: value k of entry i in block `block` of record row `row` (D_00311E20): one of a scenario's saved numbers |
| `CollectionRecord_GetValue` | Out: value i of block `block` of record row `row` (D_00311E20) |
| `build_select_listsF2` | Sets the select screen up when it opens: clears the players' earlier picks in gBootInfo, reads three unlock bits, builds the lists of extra characters, ... |
| `PickList_SumCounts` | Out: how many entries the eight pick lists hold in all |
| `PickList_Add` | Adds entry id to pick list `row`, unless it is already there or the list (32 places) is full |
| `func_00552120` | Out: not 0 when bit n of the save's unlock flags (D_00311D40) is set: extra character n is unlocked |
| `PickList_Rebuild` | Empties the eight pick lists, then puts every unlocked extra character (of 128, from the table D_0035A080) in the list its entry names, noting each one in the ... |
| `build_row_entry_lists` | Lists the costumes each of the eight characters can wear: costume 0 always, then each of costumes 1 to 7 the save has opened (bits of the save's byte 8 + ... |
| `build_extra_item_lists` | Fills each scenario's second item list (the messages found): for scenarios 1 to 11 the found ones of its own twenty messages (from id 0xA0); then for scenarios ... |
| `go_to_scenario_stepF2` | Sends the select screen to the scenario step (state 8), at its start |
| `func_00552B70` | Sends a screen task to its step 9, with both of its counters at 0 |
| `func_00552B90` | Sends a screen task to its step 10, with both of its counters at 0 |
| `go_to_mode_list_step` | Sends the select screen to the mode list (state 0xB), at its start |
| `func_00552BD0` | Sends a screen task to its step 12, with both of its counters at 0 |
| `func_00552BF0` | Puts a character in action 13, at its first step |
| `func_00552C60` | Sends the select screen to state 0xF, at its start |
| `Scenario_ItemListMode` | Out: which list the scenario step shows: 1 the events found (step 3), 2 the messages found (step 6), 0 the scenario's description |
| `draw_scenario_stepF2` | Draws the scenario step of the select screen, every frame (a render callback): the wheel of scenario names, and below it either the chosen scenario's ... |
| `run_character_stepF2` | The character step of the select screen (state 9), one frame at a time: the player turns a wheel of the eight characters with left and right, picks a costume ... |
| `character_item_list_mode` | Out: which list the character and partner steps show: 1 the events found (step 6), 2 the messages found (step 7), 0 none |
| `func_00554870` | The select screen's drawing for the character, partner and state 15 steps (9, 10 and 15), registered as a render callback: it calls the drawing of the step the ... |
| `draw_character_stepF2` | Draws the character step and the partner step (select states 9 and 10), every frame |
| `get_pick_list_entry` | Out: entry i of pick list `row` |
| `find_unlock_file_index` | Out: the place in the extra characters' table (D_0035A080, ending at id 999) of the one whose id is n - 1, or -1 for none (n 0 or not found) |
| `draw_select_step_15F2` | Draws select state 15, the extra characters (the people the save has unlocked beyond the eight), every frame |
| `run_partner_stepF2` | Select state 10, the partners' step, one frame at a time: the character step's wheel again, once for the second character and once for the third ... |
| `wait_scene_stream_ready` | Waits until a scene's movie, or its music, has loaded and can start |
| `Title_SaveDemoOptionsF2` | Keeps a copy of the player's options (button layout, vibration, sound, volumes, screen position, brightness, language) when the options screen opens, so a ... |
| `copy_options_from_screen` | Puts the options copy kept by Title_SaveDemoOptionsF2 back into the player's options (File 2's Title_RestoreDemoOptions does the same job) |
| `draw_install_overlay` | Draws the hard disk install screens every frame, once the title screen is past its first step: the progress page (pages 3 to 10) or the prompt pages |
| `Options_RunScreen` | File 2's options screen, one frame at a time |
| `HddInstall_RunScreen` | File 2's hard disk install screens, one frame at a time: it fades in, runs the install pages (HddInstall_RunPage) until they reach page 100 (done), fades out ... |
| `Menu_ClearSubScreen` | Clears the yes/no question's notes (its answer, step and counters) before a question opens |
| `step_screen_position_screen` | The screen position option, one frame at a time: the player moves the whole picture on the TV. Holding left and right moves it across one step at a time (-10 ... |
| `step_sound_screen` | The sound option, one frame at a time: up and down pick a line (output, music volume, effects volume, back), left and right change it, and each change is heard ... |
| `step_pad_settings_screen` | The controller option, one frame at a time: two lines, the button layout (A to F, six layouts) and vibration (on or off) |
| `draw_screen_position_screen` | Draws the screen position option every frame: its boxes, a centred title and two help lines, then how far the picture is moved across and down (the down value ... |
| `LowerBrightness` | One step darker for the brightness value \*v (off, its distance from the middle value 0x80): a step of 2 below the middle and of 1 above it, never going under ... |
| `RaiseBrightness` | One step brighter for the brightness value \*v (off, its distance from the middle value 0x80): a step of 2 below the middle and of 1 above it, never going past ... |
| `step_brightness_screen` | The brightness option, one frame at a time: left and right make the picture darker or brighter (0x39 to 0xA3, 0x80 the middle), and the change shows at once |
| `Travel` | Out: how far the brightness marker moves for v steps (D_00249220 dots a step) |
| `func_0055D0C0` | Draws the brightness option every frame (a render callback): its boxes, the marker on the bar moved by the value (a step below the middle counts half), the ... |
| `step_data_screen` | The data option, one frame at a time: save the options to the memory card (line 0), load them (line 1), and autosave on or off (line 2) |
| `func_0055DF80` | Draws the sound option every frame (a render callback): its boxes (the chosen line lit), the two volume bars (lit up to each volume, music then effects), and ... |
| `draw_data_screen` | Draws the data option every frame |
| `func_0055EF20` | The hard disk option (on the longer options list), one frame at a time: whether the game reads its files from the hard disk or from the disc |
| `draw_file_source_prompt` | Draws the hard disk option every frame: its boxes, the mark on the chosen answer, and its lines (the line for the other answer is left out), with the two lines ... |
| `CentreX` | Out: where text msg starts so that it is centred on the 640-dot screen, at 10 dots a letter |
| `draw_quit_confirm_screen` | Draws the question "leave the game for the network settings program?" every frame: three lines of text, the two answers (the chosen one in a second colour) and ... |
| `step_quit_confirm_screen` | The network settings line of the options, one frame at a time: a yes/no question |
| `yn_scecom_reboot` | Leaves the game for another program on the disc: the network settings program (cdrom0:\NTGUI2\YN_FILEJ.BIN) |
| `draw_install_prompt` | draw_install_prompt: draws the frame and the title of the "install to hard disk" screens |
| `draw_install_progress` | Draws an install page every frame: its boxes, the progress bar (as long as the share copied; page 10 has none) with the moving picture beside it and its two ... |
| `Shop_DrawPoints` | Draws a number (w->value, 0 or more) in the collection's digit pictures (ids 0x15 to 0x1E), from the right: each digit 16 dots left of the one after it |
| `StartWheelMove` | Starts the wheel turning towards the next entry: hides the arrows, plays the turn sound and starts every entry's move (8 frames) |
| `skip_empty_wheel_row` | When the wheel stops on a row with nothing in it, turns it on to the next row (the previous one when it turns back) and starts that move |
| `remove_picked_id` | Takes entry id out of pick list `row`, moving the entries after it up one place |
| `setup_wheel_element` | Sets picture n of the wheel screen up before the wheel is built: the names 0 to 8 hidden at the wheel's third place, the places 9 to 0x12 hidden at their own ... |
| `set_choice_picture` | Sets the picture of choice element 0x5F for kind k (0 the character, 1 and 2 the partners), from its description, when that element is in use |
| `setup_rank_elements` | Gets the scenario step's pictures ready for its events list: hides the wheel and its pieces, shows the list's frame and record marks for the chosen scenario's ... |
| `setup_choice_rank_elements` | Gets the character step's pictures ready for the events list: as setup_rank_elements, for the choice screen's own pictures (0x39 to 0x5D and 0x6A), and hides ... |
| `func_0055B3B0` | Starts each entry of the wheel on its way to the next place (the previous one when turning back): where it starts and stops (the wheel is 680 dots round, ... |
| `step_wheel_off_entry` | Turns the wheel off an entry that cannot be picked now: place 9 never; place 8 (the extra characters) only when some are unlocked; the entry already taken by ... |
| `draw_screen_pieces` | Draws the memory card screen's background every frame: the moving panel and the pieces listed in D_0056A030, with picture 0xC |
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
| `Records_RunScreenF2` | The records menu, one frame at a time: up and down pick one of its two lists, confirm (0x20) opens it, the back button leaves |
| `func_00562A20` | The records lists, one frame at a time, by the page the player is on (RW->unk6): pages 0 to 2 are the lists (left and right change the page, up and down scroll ... |
| `draw_records_menu` | Draws the records menu every frame: its boxes, the chosen line lit, the title and the help lines |
| `func_00563450` | Draws the records list's last page every frame: its boxes, the title, the two help lines, six lines of the list from the top shown, the chosen entry's text and ... |
| `func_005638A0` | Draws the records lists every frame: the frame, the tabs (the chosen one lit), the scroll bar, the title, the help lines for the page, then the page's lines ... |
| `LeaveList` | Starts the list's rows sliding out, the last row first |
| `step_main_menu_list` | The difficulty step of the select screen (state 0xB), one frame at a time: the rows slide in one by one, up and down move the cursor, confirm picks a ... |
| `run_select_step_15F2` | Select state 15, the extra characters, one frame at a time: a wheel of eight places, each with a row of the unlocked extra characters |

### [listscreen_f2.c](listscreen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemId` | Returns the id of entry i of a list |
| `Collection_LoadPictures` | Loads the screen's pictures (rescache 0x2600 on) from its packed file |
| `Collection_FreeModels` | Frees the screen's models (those it made when keep is 0) and its textures |
| `Collection_ResetView` | The view's start: the eye 550 back, looking at 105 up |
| `Shop_CountPoints` | Starts the count from the points (at most 999999999), then runs it |
| `Shop_RunState` | The shop screen's frame: opens (its drawing turned on), waits, then runs its state |
| `Shop_DrawScreen` | The shop screen's drawing callback: its frame, then by state the lists, the picked entry's text and cost, or the windows over them |
| `Shop_ChangeList` | Moves to the next or previous list (five of them), keeping the picked row and its page in range |
| `Shop_BrowseStep` | The browsing state: the left stick's directions move the pick (4, 8 by one, 1, 2 by a row of eight), 0x800 and 0x400 the list, 0x20 opens the picked entry, ... |
| `Shop_BuyStep` | The buying screen: opens its window, asks, counts the points down, closes |
| `Shop_ConfirmPurchase` | The yes/no prompt: buys when the points cover the cost (the count down's speed from it), else says no |
| `Shop_CountPointsDown` | One step of the points counting down to unk34; button 0x20 jumps there |
| `Shop_AnimateWindow` | The window's opening (closing 0) or closing animation; 1 when done |
| `Shop_DrawScrollBar` | A scroll bar: a knob of rows - steps blocks (at least one) at x, placed pos of the way down h from y |
| `Shop_DrawTabs` | The list tabs: all five dim, then the picked one's two pictures lit |
| `func_0054B2A0` | The shop's list drawn: the window, the tabs, the list's title, the scroll bar, the cursor, and the page's sixteen entries in two rows of eight, each with its ... |
| `Shop_DrawBuyWindow` | @bug: y is set only when the first line shows (the original's delay slot sets it either way) |
| `func_0054BC60` | One of the yes/no window's boxes (D_00568890[k]) growing open: across over unk70, down over unk74, faded by alpha |
| `Shop_PicturesStep` | The items' screen: opens, picks a group, then one of its rows, shows it, closes |
| `At16` | Returns halfword i of a table |
| `Shop_SoundPlayerStep` | The unlocked items' screen: picks one and its setting, and applies it (those below 6 after a fade) |
| `Shop_LeaveStep` | The leaving prompt: yes fades out and leaves the shop, no goes back |
| `Shop_ApplyAndLeave` | Leaving the shop: applies the bought items (rows 1 and 4), saves if anything changed, then fades out |

### [record_tables_f1.c](record_tables_f1.c)

**File 1 only.**

### [record_tables_f2.c](record_tables_f2.c)

**File 2 only.**

### [wheel_pictures_f2.c](wheel_pictures_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `fill_wheel_pictures` | fill_wheel_pictures: chooses the pictures on the turning wheel of a Collection list |

Made by `tools/signs.py`.
