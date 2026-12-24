# Title screen

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **title screen**

**This folder:** The title screen, the menus before a game, the demos.

Built into DEMO.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [demo_const_tables_f1.c](demo_const_tables_f1.c)

**File 1 only.**

### [demo_const_tables_f2.c](demo_const_tables_f2.c)

**File 2 only.**

### [demo_param_tables_f1.c](demo_param_tables_f1.c)

**File 1 only.**

### [demo_param_tables_f2.c](demo_param_tables_f2.c)

**File 2 only.**

### [demo_sound_tables_f1.c](demo_sound_tables_f1.c)

**File 1 only.**

### [demo_sound_tables_f2.c](demo_sound_tables_f2.c)

**File 2 only.**

### [menu_pictures_f2.c](menu_pictures_f2.c)

**File 2 only.**

### [objmot_f2.c](objmot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_motion_tracks_to_loop` | Makes every motion track of o loop when it reaches its end: sets the loop flag (byte 0xC of the track, in both banks, 0x1F0 and 0x370) to 1 |
| `advance_motion_track` | As GAME's Actor_AdvanceTrackFrame: moves a motion track on by speed frames |
| `blend_motion_track` | As GAME's blend_actor_motion_track: mixes track's blend in (and, on track 0, the root's place, from the saved place while 0x10 is set) and counts its frames ... |
| `step_motion_track` | As GAME's advance_track_and_extract_motion; in File 2's demo, a motion running past its end while the demo work's 0xD5 is set also puts the character back at ... |
| `step_motion_tracks` | As GAME's Actor_AdvanceMotionTracks, without its first call: advances o's motion tracks by speed (track 0 last) |
| `Viewer_TakeRootDelta` | As GAME's consume_model_root_translation_delta: the root bone's motion since last frame into R(o)[0-2] |
| `save_track_pose_for_blend` | As GAME's Char_CopyMotionTrackBones: copies the track's live bones into the saved set that blend_motion_track mixes from |
| `Viewer_Start` | Starts the viewer: all 1 only resets it; else its choices, models (gCharacterModelSlots), characters (gPlayers) and the first file |
| `func_00549650` | Sets up the viewer's lights: the second light set, fog and colours, light mode 2 |
| `place_viewer_characters` | Sets up the Collection viewer's characters (gCollectionWork's objs): all of them, or only the first (the rest hidden), standing at their places of row unk3E - ... |
| `format_motion_file_name` | The picked motion file's name (into name) by unkDB |
| `pick_motion_file_kind` | Picks unkDB (which motion file) from unkD2 and unkD3 and hands it to format_motion_file_name |
| `load_motion_file` | Loads the picked motion file and gives the first five characters its motions and (by unkDB) its roster; 1 once it is in |
| `Viewer_SetUpCharacter` | Gives a viewer character the picked model (unkA9: its costume and file, 0xFF the kind's own), its size, slot and render states, then its first motion; -1 for ... |
| `ClampLow` | Raises a value to low when it is below it |
| `ClampHigh` | Lowers a value to high when it is above it |
| `Viewer_UpdateCamera` | The viewer's camera: the stick moves in and out, the held buttons shift it |
| `Viewer_ResetCharacter` | Resets a viewer's character: its draw flags, status and the camera, then its first step |
| `update_viewer_character` | A viewer character's frame: keeps where it was, then its step and update_viewer_matrix |
| `step_viewer_character` | The character's step (act[2]): the first starts motion 0x64, the next (0x63) plays it on unless flag 0x37 is set or unkCC holds it |
| `Viewer_DrawCharacters` | Draws the viewer's characters (the drawing callback) |
| `draw_viewer_model_parts` | Draws o's shown model parts (as SUBMAIN's Model_DrawParts, without its sorted and env parts); a, b and color aren't used |
| `get_viewer_skin_work_area` | As SUBMAIN's Model_GetSkinWorkArea, with the current pass in the demo work |
| `Viewer_PoseSkeleton` | As SUBMAIN's Character_PoseSkeleton, also keeping the position at 0x80 |
| `update_viewer_matrix` | As GAME's Char_UpdateMatrix, without its pose call: the character's world matrix (at 0x50) from its angles and position, with the frame's pushes applied |
| `lift_viewer_root` | Moves a viewer character's root up while its bone 21 is above it (by its model's height, or `gravity` alone for type 2) |
| `Viewer_StepMotion` | Steps the viewer's motion by d (100 steps become one) to the next one o has tracks for; past either end twice, the motion is cleared |
| `aim_viewer_camera` | Puts the viewer's eye dist away from D_00568730 (level with it) and points the camera (gCameraPos, gCameraTarget) from there |
| `scale_viewer_first_block` | As SUBMAIN's skeleton scaling, when the model has its first block |
| `start_track_motion` | Starts motion (a number in the motion set ms) on track `layer` of o from frame start, blending over blend frames |
| `start_track_motions` | Starts motion on o's tracks from its first motion set (two tracks for kinds 3 and 4) |

### [own1_f2.c](own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Collection_ReturnToMainMenu` | Loads font 6, removes two draw callbacks, resets the fades and goes back to the main menu |
| `Shop_GoToState4` | Sends the shop to its state 4, at its first step |
| `Shop_GoToState5` | Sends the shop to its state 5, at its first step |
| `Shop_BackToState2` | Sends the shop to its state 2, at step 2 |
| `Collection_SetFlag` | Sets bit n of a row of the second flag table when on is 1, else clears it |
| `Shop_DrawTitle` | Draws five pictures and the shop's title text, centred at the top |
| `Collection_UnlockEntry` | Passes the number that belongs to entry n (0 to 10) to the function for its group |
| `Title_RestartAtSub2` | Sends the title screen to sub-state 2 and clears its steps and timers |
| `Title_DrawPictureB` | Draws two sprites of the picture loaded under key 0xB |
| `func_0054FAA0` | Runs func_0034E0C0 unless feature 0xE is on |
| `Title_GetSecondUnlockBit` | Returns bit n of the second unlock byte |
| `Unlocks_TestBit0` | Returns bit 0 of the first unlock byte |
| `Unlocks_TestBit2` | Returns bit 2 of the first unlock byte |
| `SelectScreen_Leave` | Removes four draw callbacks, runs three system frames, resets the fades and leaves the select screen |
| `Select_HideElem89` | Hides the screen's element 0x59 |
| `Select_ShowElem89` | Shows the screen's element 0x59 |
| `Choice_HideGroup` | Hides the choice screen's elements 0x39 to 0x5D and 0x6A (the choice screen's are elements 128 and up) |
| `Choice_HideElem84` | Hides the choice screen's element 0x54 |
| `Title_ClearScreenWork` | Clears palette entry 0 and the 0xAD00-byte work area at D_0031381C, and keeps the area's address |
| `Lists_StopMusicAndMovie` | Stops stream channel 0 in the way the music's state asks for, then runs Movie_Destroy |
| `Lists_StopAudioAndFont` | Drops the title menu's work, stops the three stream channels and loads font 6 |
| `draw_shaded_boxes` | Draws n boxes (the items' places) shaded with four corner colours |
| `MenuText_DrawList` | File 2's take on File 1's title menu drawing (collection_f1.c MenuText_DrawList): fonts D_0056A160, textures from the demo work's list at 0x20, entry 0x3B left ... |
| `draw_collection_layout_spritesF2` | File 2's draw_collection_layout_sprites: n items of 0xE bytes, pictures from font, plain boxes (kind 1) or boxes drawn by draw_filled_rectangle (kind 2), then ... |
| `Layout_DrawSpritesOwnTex` | draw_collection_layout_spritesF2 with the font's texture ids as given (not from 0x2600) |

### [own2_f2.c](own2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_scrolling_menu_background` | Draws the scrolling menu background (shared by the options, install, shop and records screens): the picture loaded under key 9 at the two scroll offsets, which ... |
| `draw_scrolling_menu_background_part` | The same as draw_scrolling_menu_background, not on page 5 steps 2 and 3 |
| `draw_filled_rectangle` | A filled rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's width; as Sprite2D_DrawTexRectAtDepth without a ... |
| `Sprite_DrawScrollStrip` | Draws a 512-texel-wide strip of the current texture in the sprite's rectangle, starting u texels in: the scrolling menu background's two halves |

### [scene_f2.c](scene_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `clamp_color` | clamp_color: adds an amount to one part of a colour (red, green, blue or see-through) and keeps the answer between 0 and 255, the range a colour part can hold |
| `publish_secondary_scene_color` | publish_secondary_scene_color: hands the scene's second set of lighting to the drawing code, for the 3D models shown in the title screen's demo |

### [select_layout_f1.c](select_layout_f1.c)

**File 1 only.**

### [select_layout_f2.c](select_layout_f2.c)

**File 2 only.**

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Collection_BuffersReadyHook` | Collection_BuffersReadyHook: does nothing |
| `CollectionScreen4_Leave` | Does nothing: leaving the Collection's page 4 needs no work |
| `CollectionScreen4_Run` | Runs the Collection's page 4 for a frame, one of the three pages with nothing of their own: it only lets L1 and R1 move to another page ... |
| `CollectionScreen5_Leave` | Does nothing: leaving the Collection's page 5, one of the three empty pages, needs no work |
| `CollectionScreen5_Run` | Runs the Collection's page 5 for a frame, one of the three pages with nothing of their own: it only lets L1 and R1 move to another page |
| `CollectionScreen6_Leave` | Does nothing: leaving the Collection's page 6, one of the three empty pages, needs no work |
| `CollectionScreen6_Run` | Runs the Collection's page 6 for a frame, one of the three pages with nothing of their own: it only lets L1 and R1 move to another page |
| `Render_EmptyCallbackF2` | Render_EmptyCallbackF2: does nothing |
| `ModeList_Leave` | Closes the select screen's last list and starts the game: stops drawing the select screen's steps (func_00554870), lets three frames pass, puts the screen ... |
| `Unlocks_TestBit3` | Says whether one of the extras the save can unlock is unlocked: the mark worth 8 in the unlock byte D_00311D53 (which extra it is is not known yet; the select ... |
| `Choice_ShowElem84` | Shows piece 212 of the select screen again (128 + 84: the screen's second group of pictures starts at 128) when the player goes from the messages list back to ... |
| `is_hdd_option_disabled` | Says whether the hard disk option is switched off by developer switch 0x52 (switch number 82) |

### [title.c](title.c)

| Function | What it does |
|---|---|
| `return_to_main_menu` | Puts the title back on its main menu (state 1): keeps the cursor as the saved choice and clears the launch flag |
| `open_select_screen_directly` | Moves the title screen to state 2, substate 5 and clears its menu data |
| `release_title_keys_and_effects` | Releases the common UI keys 1 to 6 and clears the effect work when the title's task ends |
| `init_title_task` | Starts the title task: loads the overlay, clears the title work in the Options work memory and begins at state 0 (the intro); a game that returns to the title ... |
| `Title_RunTaskStep` | Runs the title task's current step |
| `run_title_frame` | Reads the first pad's buttons into the title screen's work area and runs the handler for its current state |
| `run_title_intro` | Runs the handler for the title screen's current substate |
| `Title_RestartAtSub0` | Sets the title screen to its first sub-mode and clears its step and counters |
| `Title_RestartAtSub1F2` | Sends the title screen to sub-state 1 and clears its step, counters and the skip flag |
| `restart_intro_at_opening_movie` | Sends the intro back to the part with the opening movie and title (sub 2); File 2 goes back to its first part (sub 0) and keeps skip |
| `check_and_latch_start_pressed` | Returns 1 and sets the skip flag when START (pad 0x8000) was pressed this frame |
| `draw_title_picture` | A picture with texture handle tex |
| `DrawPicAt` | Draws picture tex with sprite src (copied into s) in the given colour |
| `draw_title_logo` | The title pictures: the logo (0), or the three title parts (1) |
| `run_splash_screen` | Sub 0: the splash, 160 frames (start skips to the last 20) |
| `Title_RestartAtSub1` | Sets the title screen to its second sub-mode and clears its step and counters |
| `enter_main_menu_state` | To the main menu |
| `draw_press_start` | "PRESS START", pulsing |
| `stop_movie_and_set_wait` | Stops the movie: wait 10 frames for it, 1 if none is running |
| `start_opening_movie_if_enabled` | Starts the opening's movie (Movie_PlayTitle, in SUBMAIN; a good guess from where run_opening_movie_and_title calls it) unless feature 0xE is disabled |
| `Render_EmptyCallback` | A render callback that draws nothing |
| `Title_CheckButtonCode` | File 2: from 0xC3501 on gShopPoints, watches the buttons for the code D_00568C10; 1 when entered |
| `run_opening_movie_and_title` | Intro part 2: plays the opening movie, then shows the title picture |
| `run_attract_movies` | Attract mode: plays the two demo movies in turn, each with its own sound, then goes back to the intro |
| `func_0054FE60` | File 2's sub 0: its first movie and sound; start skips it |
| `run_main_menu` | State 1, the main menu: moves the cursor with up and down and, when an entry is confirmed, keeps it as the chosen entry for state 2 |
| `Menu_StartMovieIfEnabled` | Starts the main menu's background movie (Movie_StartMenuLoop, in SUBMAIN) unless feature 0xE is disabled |
| `Title_BlinkChoice` | Highlight the chosen entry (blinks it) |
| `draw_main_menu_entries` | The menu pictures: the frame opens, flashes, the entries appear; then the highlight |
| `Title_DrawMenuLabels` | The menu's labels, centred, the chosen one in another colour |
| `run_chosen_menu_entry` | Runs the screen of the main-menu entry that was picked (chosenEntry), then starts the chosen game once that screen has set the launch flag |
| `run_single_player_entry` | Main menu entry 0: the first sub-menu (two choices), then the select screen |
| `load_then_run_select_screen` | On its first step loads the selection screen, afterwards runs it |
| `draw_start_submenu` | The sub-menu's pictures: its frame and two entries (the second one depends on D_00301D7F) |
| `Title_DrawPictureMenu` | File 2's menu like draw_start_submenu's with 16 pictures, its two entries from their own sprites |
| `Title_DrawTwoEntryMenu` | File 2's two-entry menu, the entries centred |
| `Title_DrawPictureMenuCb` | File 2: draws its two-entry menus while the state's sub is 1 or 2 |
| `Title_DrawMenuParts` | Draws the title screen's parts and the memory card message box while it is in sub-modes 1 and 2 |
| `load_prize_pictures` | Loads the 0x44 prize pictures (resource ids 0x2600 on) |
| `run_menu_entry_2` | Main menu entry 2 in File 2: a two-choice screen drawn from a render callback; it returns to the title when cancelled or after 0x708 frames without input |
| `load_select_screen` | Clears the selection screen's work area and loads its textures, including the save picture |
| `run_select_state_machine` | The select screen: first the save data question, then the screens of the select itself |
| `Title_LeaveSelectScreen` | Leaving the select screen: stop the music, free select.tex |
| `draw_save_picture` | Draws the save picture sprite of the selection screen, when it is loaded |
| `build_select_lists` | Sets the select screen up: its pictures, and the save files with their items |
| `place_scenarios_on_wheel` | Puts the files (scenarios) on the wheel, the current one in front |
| `start_scenario_wheel_turn` | Starts a turn of the wheel (dir 1: backwards) |
| `run_scenario_step` | Select step 8: choose a scenario |
| `go_to_character_step` | Puts the title menu in state 9 with no selection |
| `hide_scenario_wheel_arrows` | Hides the wheel's arrows |
| `show_scenario_wheel` | Back from the item list to the wheel |
| `show_scenario_item_list` | The current file's item list |
| `step_scenario_wheel_turn` | One frame of the wheel's turn |
| `ScenarioWheel_FadeArrow` | The wheel's arrows (pictures 0x24, 0x25): fade in, hold, fade out |
| `draw_scenario_step` | Draws the scenario wheel (the files), or the item list |
| `Sprite2D_DrawTexRectAtDepth` | A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), as main's Sprite2D_DrawTexRectScreen with its depth passed in |
| `Title_DrawColourGrid` | Draws a 7 by 8 grid of the colours D_0055B210 and a red line across it at y 0xC0-0xC1 |
| `draw_select_pictures` | Draws n of the select screen's pictures: blend mode by kind, mirrored (c) or flipped (d) |
| `Title_HideArrowsAndHighlights` | Hides the arrows and the characters' highlights |
| `go_to_scenario_step` | Puts the title menu in state 8 with no selection |
| `go_to_partner_step` | Puts the title menu in state 10 with no selection |
| `hide_character_item_list` | The character's item list off, and on |
| `show_character_item_list` | Shows the selection screen's elements and highlights the entry of the current file |
| `CharScreen_PlacePictures` | The character screen's pictures: which are shown at first, and where |
| `place_character_portraits` | Puts the characters' portraits on the wheel, the chosen one in the middle |
| `CharWheel_FadeArrow` | The character wheel's arrows (pictures 0x17, 0x18): fade in, hold, fade out |
| `step_character_wheel_turn` | One frame of the character wheel's turn |
| `run_character_step` | The select screen's character step (state 9): turns the character wheel, goes on to the partner step on confirm and back to the scenario step on cancel |
| `start_character_wheel_turn` | Starts a turn of the character wheel (sub 0: to the right) |
| `draw_character_step` | Draws the character screen (or the item list, sel 6) |
| `run_partner_step` | The select screen's partner step (state 10): chooses whether the player gets partners (gBootInfo.partnerCount is 0 or 2), goes on to the difficulty step on ... |
| `go_to_difficulty_step` | Puts the title menu in state 11 with no selection |
| `SelectOpen` | Moves n of the pictures in or out |
| `draw_partner_step` | Draws the partner screen |
| `draw_difficulty_step` | Draws the difficulty screen |
| `start_chosen_game` | The title is done: free its textures and start what was chosen |
| `Title_ApplyDemoOptions` | Copies the demo work's 16 bytes at 0xC (File 2: 0x14) to gSavedOptions, then apply_saved_options |
| `request_launch_of_entry_one` | Asks for the chosen game to start at the end of this frame (the launch flag) |
| `run_menu_entry_3` | Runs the title screen's next step for its work area |
| `release_prize_pictures` | Releases the assets under keys 0x2600 and up (0x44 of them) and compacts memory |
| `Title_StopDemoMusicAndMovie` | Stops the demo's music (by how it was started) and the movie |
| `Title_MoveListCursor` | Moves a list's cursor by `step` for the pad bits 1 (back) and 2 (on), staying within 0..n-1; plays sound 2 when it moved |
| `Title_MoveListCursorWrap` | The same for the pad bits 4 and 8, wrapping around at the ends |
| `DemoCut_StartOpening` | Demo cut 0: plays the opening movie and readies the music file "E3-Bio_Mix.adx" (paused) on the second ADX player; -1 when the file isn't there |
| `DemoCut_StartEnding` | Demo cut 0x46: plays the ending movie (Movie_PlayEnding(1)) and readies the music file "demo/s414000a.adx" (paused) on the second ADX player; -1 when the file ... |
| `DemoCut_Start` | Starts the demo's cut scene n (0 and 0x46: the title's music files): its room, movie, and the voices and music queued after it |
| `is_demo_cutscene_done` | Moves the demo's music on while Movie_IsRunning is 0: 1 once it is done with |
| `is_demo_stream_ready` | The same as is_demo_cutscene_done once the movie has finished (Movie_GetState is 2); for the second kind, the movie first starts when ... |
| `run_menu_entry_4` | Runs Options_RunScreen |
| `change_debug_number` | Changes the debug number picked by w->unkD with the repeating buttons: by 1, 10 (0x100) or 100 (0x200), wrapping at 1000 |
| `Title_SaveDemoOptions` | Saves the options for the demo's screen, keeping them in range, then puts them back (Title_RestoreDemoOptions) |
| `Title_RestoreDemoOptions` | Puts the options the demo saved back |
| `run_entry_three_page` | The demo screen's task step: sets its work up after the title's, then runs Records_RunScreen (File 2: Records_RunScreenF2, with its background scrolling ... |
| `draw_text_with_colour_tags` | Prints text at (x, y) a word at a time: spaces advance half a line height per character, a new line starts lineH lower, and &lt;c0> to &lt;c3> change the colour |
| `DrawChoice` | The choice's two answers, the picked one lit, with a mark between them |
| `Puzzle_Draw` | The sliding puzzle drawn: n by n tiles from the picture (-1: the hole), 32 or 40 pixels, and while frame is set the corner frame |
| `slide_puzzle_tile` | Slides the tile next to the hole into it, from the side dir names (0 below, 1 above, 2 right, 3 left), with the sound when asked |
| `run_sliding_puzzle` | The sliding puzzle's step: (0) starts at picture 0 on a 4 by 4 grid, (1) sets up the picture's corner and size and shuffles it, (2) slides by the pad until ... |

### [title_f2.c](title_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_StartMovieIfEnabledF2` | File 2's Menu_StartMovieIfEnabled: starts the main menu's background movie loop (Movie_StartOptionsLoop) unless feature 0xE is disabled |
| `Title_RunSelectTask` | A screen's task step: step 0 clears the effect work and sets the screen up (func_00551840), step 1 runs it every frame (run_select_state_machineF2) |
| `func_00550C90` | A task step like Title_RunSelectTask's for another screen: step 0 sets it up (Title_ClearScreenWork), step 1 runs it every frame (func_0055BC70) |
| `run_select_state_machineF2` | The select screen, every frame: reads the pad, goes back to the title after 9000 idle frames, runs the step the screen is on (set-up, the scenario, character, ... |
| `run_scenario_stepF2` | Select step 8: choose a scenario on the wheel |
| `Wheel_Layout` | Lays the wheel out from the picked entry (those off screen hidden, the picked one in its own colour), and shows the entry before it when it reaches onto the ... |
| `ScenarioWheel_FadeArrowF2` | Fades element 0x24 or 0x25 (the scenario wheel's arrows) in, holds it and fades it out again, over and over; File 2's twin of ScenarioWheel_FadeArrow |
| `Wheel_ShowEntries` | Lays the wheel out, then shows entries 0x24 on for as many as there are, 0x23-0x3D, and hides 0x3E-0x63 and the two fading ones (0x24, 0x25) |
| `CharWheel_FadeArrowF2` | Fades element 0x18 or 0x19 (the character wheel's arrows) in, holds it and fades it out again, over and over; File 2's twin of CharWheel_FadeArrow (whose ... |
| `Title_MoveListCursorF2` | Moves cursor cur back by step on pad bit 1 and forward on bit 2, within 0 to n - 1, and sounds when it moved; the same code as File 1's Title_MoveListCursor |
| `Cursor_MoveClamped` | Moves cursor cur back by step on pad bit 4 and forward on bit 8, within 0 to n - 1, and sounds when it moved |

### [title_tables_f1.c](title_tables_f1.c)

**File 1 only.**

### [title_tables_f2.c](title_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
