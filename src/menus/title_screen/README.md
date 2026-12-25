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
| `set_motion_tracks_to_loop` | Makes every motion track of character o start over when it reaches its end (the loop byte at 0xC of each track, in both sets of tracks, 0x1F0 and 0x370) |
| `advance_motion_track` | Moves a motion track on by speed frames (a copy of GAME's Actor_AdvanceTrackFrame) |
| `Value` | Gives x back unchanged |
| `blend_motion_track` | Mixes a track from the pose saved when its motion started into the new motion's pose, a little more each frame, so the character changes motion smoothly (a ... |
| `step_motion_track` | Plays a track on by speed frames and poses its bones (a copy of GAME's advance_track_and_extract_motion) |
| `step_motion_tracks` | Plays all of o's motion tracks on by speed frames, track 0 last (a copy of GAME's Actor_AdvanceMotionTracks, without its first call) |
| `Viewer_TakeRootDelta` | Takes how far the root bone moved since last frame into the character's movement (R(o)[0-2]), then clears it (a copy of GAME's ... |
| `save_track_pose_for_blend` | Keeps a copy of the track's current bones, the pose blend_motion_track mixes from (a copy of GAME's Char_CopyMotionTrackBones) |
| `Viewer_Start` | Starts the COLLECTION 3D viewer |
| `Viewer_SetUpLights` | Sets up the viewer's lights |
| `place_viewer_characters` | Puts the viewer's characters at their places |
| `format_motion_file_name` | Writes the motion file's name for file kind k into the viewer's name: the model test tables (0, 1, 11), a player's own or shared motions (2 to 5), sub motions ... |
| `pick_motion_file_kind` | Picks the motion file kind (modelFile) from the viewer's choices unkD2 and unkD3, then writes its name |
| `load_motion_file` | Loads the picked motion file and gives the first five characters its motions |
| `Viewer_SetUpCharacter` | Gives a viewer character the picked model and size, then its first motion |
| `ClampLow` | Raises a value to low when it is below it |
| `ClampHigh` | Lowers a value to high when it is above it |
| `Viewer_UpdateCamera` | Moves the viewer's camera |
| `Viewer_ResetCharacter` | Puts a viewer character back to its starting state: clears its draw flags, status and timers, runs its first frame, scales its skeleton, takes the root's place ... |
| `update_viewer_character` | A viewer character's frame: keeps where it was, clears the frame's marks, runs its step and its world matrix |
| `step_viewer_character` | The character's step (act[2]): step 0 starts the standing motion (0x64) looping and goes to step 0x63; step 0x63 plays it on each frame, unless the viewer ... |
| `Viewer_DrawCharacters` | Draws the viewer's characters |
| `draw_viewer_model_parts` | Draws o's shown model parts (as SUBMAIN's Model_DrawParts, without its sorted and environment parts) |
| `get_viewer_skin_work_area` | Gives pass n's 8 KB skin work area in the viewer's memory (0x2BF000 on) |
| `Viewer_PoseSkeleton` | Poses a shown character's skeleton for drawing: keeps its place (at 0x80), sizes it, lifts the root when needed and poses the bones (as SUBMAIN's ... |
| `update_viewer_matrix` | Builds the character's world matrix (at 0x50) from its turn and place, after the frame's pushes (a copy of GAME's Char_UpdateMatrix, without its pose call) |
| `lift_viewer_root` | Lifts a character's root while its bone 21 sits higher than it should above its place, so tall poses do not sink in the floor |
| `Viewer_StepMotion` | Steps the viewer to the next motion that the character has, d away (100 or -100 jump 100 at once, then single steps) |
| `aim_viewer_camera` | Puts the viewer's eye dist away from the first character's place (D_00568730), level with it, and points the camera (gCameraPos, gCameraTarget) from there, ... |
| `scale_viewer_first_block` | Sizes the model's skeleton (its first block's matrix) to the character's size, when the model has one (as SUBMAIN's skeleton scaling) |
| `start_track_motion` | Starts a motion on one of o's tracks |
| `start_track_motions` | Starts a motion on all of o's tracks from its first motion set: two tracks for kinds 3 and 4, else one per layer the set has |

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
| `Collection_UnlockEntry` | Unlocks collection entry n (0 to 10): entries 0 to 4 pass a number to the function of their group (func_0054D8C0 or func_0054D8F0), entries 5 to 10 set unlock ... |
| `Title_RestartAtSub2` | Sends the title screen to sub-state 2 and clears its steps and timers |
| `Title_DrawPictureB` | Draws two sprites of the picture loaded under key 0xB. Name: worked out from what it does |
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
| `MenuText_DrawList` | Draws n menu items: a picture item (kind 0) shows part of one of the menu's pictures, tinted color and mirrored when flip is set; any other kind is a plain ... |
| `draw_collection_layout_spritesF2` | File 2's draw_collection_layout_sprites: n items of 0xE bytes, pictures from font, plain boxes (kind 1) or boxes drawn by draw_filled_rectangle (kind 2), then ... |
| `Layout_DrawSpritesOwnTex` | draw_collection_layout_spritesF2 with the font's texture ids as given (not from 0x2600) |

### [own2_f2.c](own2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_scrolling_menu_background` | Draws the scrolling menu background: the picture loaded under key 9, as two strips at their scroll offsets, which each frame's step moves on and wraps at 512 |
| `draw_scrolling_menu_background_part` | The same as draw_scrolling_menu_background, except on page 5 of the menus at its steps 2 and 3, where it draws nothing |
| `draw_filled_rectangle` | Draws a rectangle filled with one colour (r->color, at half brightness for the chip) at depth z (0 is the far end; a negative z wraps to the near end), its x ... |
| `Sprite_DrawScrollStrip` | Draws a strip 512 texels (pixels of the picture) wide from the current picture into the sprite's rectangle, starting u texels in: one of the scrolling menu ... |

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
| `return_to_main_menu` | Puts the title back on its main menu (state 1) with the cursor on the entry the player last chose, and clears the "start the game" flag |
| `open_select_screen_directly` | Skips the title and opens the select screen at once (state 2, sub 5), used when a finished game comes back to the select screen |
| `release_title_keys_and_effects` | Runs when the title task ends: frees the menu's shared pictures (keys 1 to 6) and stops the per-frame drawing jobs |
| `init_title_task` | The title task's first frame |
| `Title_RunTaskStep` | The title task's job, once a frame: step 0 sets the title up (init_title_task), step 1 runs it (run_title_frame) |
| `run_title_frame` | One frame of the title screen |
| `run_title_intro` | State 0, the intro: runs its current part |
| `Title_RestartAtSub0` | Sends the intro back to its first part (the logo splash) and clears the step and the counters |
| `Title_RestartAtSub3` | Sends File 2's intro to its fourth part (the logo splash) and clears the step and the counters |
| `Title_RestartAtSub1F2` | Sends File 2's intro to its second part (the opening movie and title), clears the step and the counters, and forgets that START was pressed |
| `restart_intro_at_opening_movie` | Sends the intro back to the opening movie and title, clearing the step and the counters |
| `check_and_latch_start_pressed` | Out: 1 when the player pressed START this frame (pad bit 0x8000), and it notes the press in w->skip; else 0 |
| `draw_title_picture` | Draws one title picture: sprite s from the texture tex, with see-through edges and no depth test |
| `DrawPicAt` | Draws title picture src in the given colour (0xAARRGGBB: the first byte is how solid it is), copying the sprite into s first |
| `draw_title_logo` | Draws the title pictures: which 0 is the company logo of the splash; 1 is the title screen itself, in three parts (a dark background, the grey logo, and the ... |
| `run_splash_screen` | Intro part 0: the logo splash |
| `Title_RestartAtSub1` | Sends File 1's intro to part 1 (the attract movies) and clears the step and the counters |
| `enter_main_menu_state` | Goes to the main menu (state 1) from the intro, clearing the step, the counters and the START note |
| `draw_press_start` | Draws "PRESS START", fading in and out: its see-through level follows a sine wave, one swing every 43 frames (about 1.4 seconds) |
| `stop_movie_and_set_wait` | Stops the movie and sets how long to wait for it to close: 10 frames (a third of a second), or 1 when movies are switched off |
| `start_opening_movie_if_enabled` | Starts the opening movie (Movie_PlayTitle), unless movies are switched off (feature 0xE) |
| `Render_EmptyCallback` | A drawing job that draws nothing; the opening movie's part takes it off the list when it ends |
| `Title_CheckButtonCode` | Watches the buttons for File 2's secret code on the title screen |
| `run_opening_movie_and_title` | Intro part 2 (File 2: part 1): the opening movie, then the title screen with "PRESS START". After 16 seconds (0x3C0 frames) without START the intro moves on to ... |
| `run_attract_movies` | The attract movies, played when nobody presses START: one of two demo movies with its own music, taking turns each time (w->demo) |
| `func_0054FE60` | File 2's intro part 0: its first movie with the music "demo/opening.adx". START or the end of the movie goes on to the opening movie and title |
| `run_main_menu` | State 1, the main menu |
| `Menu_StartMovieIfEnabled` | Starts the main menu's background movie (Movie_StartMenuLoop), unless movies are switched off |
| `Title_BlinkChoice` | Starts the blink of the entry under the cursor, unless the menu's animated pictures are off or it is already blinking |
| `draw_main_menu_entries` | Draws the main menu's pictures and animates them, one frame at a time: the frame opens up, a flash runs across it, the background and frame fade to their ... |
| `Title_DrawMenuLabels` | Writes the main menu's entry names as text, centred, from entry first for n entries, the one under the cursor in another colour |
| `run_chosen_menu_entry` | State 2: runs the screen of the main-menu entry the player chose: 0 the game start sub-menu, 1 the network game, 2 the COLLECTION (File 1: a shop of prizes ... |
| `run_single_player_entry` | Main menu entry 0: a sub-menu with two choices, then what the choice opens |
| `load_then_run_select_screen` | Opens the select screen: on its first frame loads its pictures (load_select_screen), then runs it each frame |
| `draw_start_submenu` | Draws File 1's game start sub-menu: the logo and the two choices, the one under the cursor blinking and then white |
| `Title_DrawPictureMenu` | Draws File 2's collection sub-menu: the logo and two choices with their own pictures (gCollectionChoiceSpriteA, gCollectionChoiceSpriteB), the one under the ... |
| `Title_DrawTwoEntryMenu` | Draws File 2's game start sub-menu: the logo and two choices, each centred across the screen, the one under the cursor blinking and then white |
| `Title_DrawPictureMenuCb` | File 2's drawing job for the collection sub-menu: draws it while the player is choosing (sub 1 or 2) |
| `Title_DrawMenuParts` | File 2's drawing job for the game start sub-menu: draws it, and the memory card message box, while the player is choosing (sub 1 or 2) |
| `load_prize_pictures` | Loads the 68 (0x44) pictures of File 1's COLLECTION from data\rom\tex\etc\prize\ (prizes, gallery pictures, screenshots and costumes) and keeps each one under ... |
| `run_menu_entry_2` | File 2's main menu entry 2, the collection: a sub-menu of two choices, then the screen chosen (0 the collection, 1 CollectionChoice_RunTask) |
| `load_select_screen` | Gets File 1's select screen ready: black background, a clean select work, its 27 pictures from select.tex (key 0x4200), and the memory card picture save.tm2 |
| `run_select_state_machine` | File 1's select screen, one frame at a time |
| `Title_LeaveSelectScreen` | Leaving the select screen: stops the music and frees its pictures (0x1C of them; File 2: 0x24) |
| `draw_save_picture` | Draws the memory card picture (save.tm2) on the select screen while the card is in use, when it was loaded |
| `build_select_lists` | Sets File 1's select screen up from the save |
| `place_scenarios_on_wheel` | Puts the scenario pictures on the wheel, the chosen one (s->cur) in front and the others along the row from the place tables (gWheelX x, gWheelY y, gWheelWidth ... |
| `start_scenario_wheel_turn` | Starts a turn of the scenario wheel by one place (dir 1: backwards) |
| `run_scenario_step` | Select step 8 (File 1): the player chooses a scenario on the wheel |
| `go_to_character_step` | Goes to the select screen's character step (state 9), at its start |
| `hide_scenario_wheel_arrows` | Hides the scenario wheel's two arrows and stops their pulsing |
| `show_scenario_wheel` | Back from the event list to the scenario wheel: puts the wheel back, shows its pictures and hides the list's |
| `show_scenario_item_list` | Shows the chosen scenario's event list in place of the wheel: hides the wheel's pictures, shows the list's and the scenario's own heading (83 to 87), sizes the ... |
| `step_scenario_wheel_turn` | One frame of a turn of the scenario wheel: each picture still moving slides on, grows or shrinks toward its new place, stands on the same floor line (y 0x110), ... |
| `ScenarioWheel_FadeArrow` | Makes a wheel arrow pulse: it fades in, stays for 16 frames (about half a second), fades out, and starts again |
| `draw_scenario_step` | Draws the scenario step: the scenario pictures around the one in front (the picture of a scenario that is not opened yet animates), the screen's other ... |
| `Sprite2D_DrawTexRectAtDepth` | Draws a textured rectangle at depth z, so that pictures on the select screen can sit in front of or behind each other |
| `Title_DrawColourGrid` | Draws the brightness chart of the options' BRIGHTNESS ADJUST screen (step_brightness_screen): 8 rows of 7 colour boxes (gColourGridColours, each row darker ... |
| `draw_select_pictures` | Draws n of the select screen's pictures (elements), starting at e, skipping hidden ones |
| `Title_HideArrowsAndHighlights` | Hides the character wheel's two arrows and the eight characters' highlights, and stops their pulsing |
| `go_to_scenario_step` | Goes to the select screen's scenario step (state 8), at its start |
| `go_to_partner_step` | Goes to the select screen's partner step (state 10), at its start |
| `hide_character_item_list` | Hides the event list on the character step (pictures 56 to 92 of the character set) |
| `show_character_item_list` | Shows the event list on the character step: its pictures, the chosen scenario's heading (77 to 81), the scroll bar sized for it, and the list from the top |
| `CharScreen_PlacePictures` | Sets up picture n of the character step when the step opens: whether it shows at first, and where |
| `place_character_portraits` | Puts the characters' portraits on the wheel, the one under the cursor in the middle (two places in from the left), and notes each place |
| `CharWheel_FadeArrow` | Makes a character wheel arrow pulse: it fades in, stays for 16 frames (about half a second), fades out, and starts again |
| `step_character_wheel_turn` | One frame of a turn of the character wheel: each portrait slides along a sine curve toward its new place |
| `run_character_step` | Select step 9 (File 1): the player chooses a character on the wheel, and a costume (or which extra character) with up and down |
| `reset_character_wheel` | Sets the character wheel at rest with the first character in front: the cursor and the costume back to 0, each portrait's place on the wheel, and its place on ... |
| `start_character_wheel_turn` | Starts a turn of the character wheel by one place (sub 0: to the right) |
| `draw_character_step` | Draws the character step: the wheel, the chosen character's big picture and profile (five lines of text), the cursor's shine, and the costume name (or the ... |
| `run_partner_step` | Select step 10 (File 1): asks whether the player wants partners |
| `go_to_difficulty_step` | Goes to the select screen's difficulty step (state 11), at its start |
| `run_difficulty_step` | Select step 11 (File 1): the player chooses the difficulty: EASY and NORMAL at first, HARD and VERY HARD once unlocked (bits 4 and 8 of ... |
| `SelectOpen` | Moves n of the select screen's boxes on by one frame: a box opening (anim 1) grows by a fifth, a box closing (anim 2) shrinks by a fifth, each between 0 and 1 |
| `draw_partner_step` | Draws the partner step: the player's character, the boxes (opening and closing, a fifth a frame), and while the player chooses, the cursor on Yes or No with ... |
| `draw_difficulty_step` | Draws the difficulty step: the player's character, the heading boxes, the four row boxes (each as wide as it is open), and while the player chooses, the cursor ... |
| `start_chosen_game` | The title is done: leaves for what the player chose |
| `Title_ApplyDemoOptions` | Puts the options the options screen kept (16 bytes of its work) back into the game's saved options and applies them |
| `request_launch_of_entry_one` | Main menu entry 1, the network game: sets the launch flag at once, so the title leaves for the network screens at the end of this frame |
| `run_menu_entry_3` | Main menu entry 3: runs the records screen (run_entry_three_page) |
| `release_prize_pictures` | Frees the 68 prize pictures (resource numbers 0x2600 on) and tidies the memory they used |
| `Title_StopDemoMusicAndMovie` | Stops the COLLECTION's movie and its music, by the way the music was started (gDemoMusicState 2: a stream of its own; 1: the second music player) |
| `Title_MoveListCursor` | Moves a list's cursor by `step` lines with up (pad bit 1) and down (pad bit 2), staying inside the list of n |
| `Title_MoveListCursorWrap` | Moves a list's cursor by `step` with left (pad bit 4) and right (pad bit 8), going round at the ends |
| `DemoCut_StartOpening` | Demo scene 0: plays the opening movie and gets its music ("E3-Bio_Mix.adx") ready, paused, on the second music player |
| `DemoCut_StartEnding` | Demo scene 0x46: plays the ending movie and gets its music ("demo/s414000a.adx") ready, paused, on the second music player |
| `DemoCut_Start` | Starts movie n of the COLLECTION's movie viewer (run_collection_prerecorded_movie): 0 is the opening, 0x46 the ending, and 1 to 0x45 the game's cut scenes ... |
| `is_demo_cutscene_done` | Watches a COLLECTION movie while it closes |
| `is_demo_stream_ready` | Watches a COLLECTION movie while it starts |
| `run_menu_entry_4` | Main menu entry 4: runs the options screen |
| `change_debug_number` | Changes the number of partner w->subSel on the debug partner screen (D_002F88CC) with up and down: by 1, by 10 while button 0x100 is held, by 100 while button ... |
| `Title_SaveDemoOptions` | Keeps a copy of the game's options when the options screen opens, putting any out-of-range value back to its default (button type 0 to 5, volumes at most 7, ... |
| `Title_RestoreDemoOptions` | Puts the options the options screen kept back into the game's options |
| `run_entry_three_page` | Main menu entry 3, the records screen |
| `draw_text_with_colour_tags` | Writes text at (x, y) a word at a time |
| `DrawChoice` | Writes the hard disk page's Yes and No, the chosen one in red, with the mark between them |
| `HddInstall_RunPage` | Main menu entry 5 (File 1's and File 2's hard disk install), one frame |
| `Puzzle_Draw` | Draws the sliding puzzle the player can play during the hard disk install: its labels, the tiles of the picture (4 by 4 tiles of 40 dots, or 5 by 5 of 32), ... |
| `slide_puzzle_tile` | Moves a tile of the sliding puzzle into the hole, from the side dir gives (0 below, 1 above, 2 right, 3 left) |
| `run_sliding_puzzle` | The sliding puzzle, one frame |

### [title_f2.c](title_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_StartMovieIfEnabledF2` | File 2's Menu_StartMovieIfEnabled: starts the main menu's background movie loop (Movie_StartOptionsLoop) unless feature 0xE is disabled |
| `Title_RunSelectTask` | A screen's task step: step 0 clears the effect work and sets the screen up (func_00551840), step 1 runs it every frame (run_select_state_machineF2) |
| `func_00550C90` | A task step like Title_RunSelectTask's for another screen: step 0 sets it up (Title_ClearScreenWork), step 1 runs it every frame (func_0055BC70) |
| `run_select_state_machineF2` | The select screen, every frame: reads the pad, goes back to the title after 9000 idle frames, runs the step the screen is on (set-up, the scenario, character, ... |
| `run_scenario_stepF2` | Select step 8: choose a scenario on the wheel |
| `Wheel_Layout` | Lays the scenario wheel's 35 entries out from the picked one (w->cur), each in its place from the gWheelX, gWheelY, gWheelWidth and gWheelHeight tables: an ... |
| `ScenarioWheel_FadeArrowF2` | Fades element 0x24 or 0x25 (the scenario wheel's arrows) in, holds it and fades it out again, over and over: the alpha (see-through amount, 0 to 255) follows a ... |
| `Wheel_ShowEntries` | Lays the wheel out, then sets which elements show |
| `CharWheel_FadeArrowF2` | Fades element 0x18 or 0x19 (the character wheel's arrows) in, holds it and fades it out again, over and over, as ScenarioWheel_FadeArrowF2 does (16 frames in, ... |
| `Title_MoveListCursorF2` | Moves cursor cur back by step on pad bit 1 and forward on bit 2, within 0 to n - 1, and sounds when it moved; the same code as File 1's Title_MoveListCursor |
| `Cursor_MoveClamped` | Moves cursor cur back by step on pad bit 4 and forward on bit 8, within 0 to n - 1, and sounds when it moved |

### [title_tables_f1.c](title_tables_f1.c)

**File 1 only.**

### [title_tables_f2.c](title_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
