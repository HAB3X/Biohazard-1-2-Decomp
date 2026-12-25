# Title screen

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **title screen**

**This folder:** The title screen, the menus before a game, the demos.

## How it works

- The title screen, the menus before a game, the demos, and a 3D viewer for models and motions.
- title.c loads the character select pictures from select.tex; File 1's screen takes 27 pictures from it. The pack holds 35 TIM2 pictures, each packed with the game's own LZ scheme: from caprado's notes, not checked against our code (docs/FORMATS.md, Texture packs).
- Left alone, the title plays a demo movie (engine/movies).
- The viewer lights a model with three lights and black fog from 100 to 4300 game units, and plays its motion tracks on by a set number of frames.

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
| `set_motion_tracks_to_loop` | Makes every motion track of character o start over when it reaches its end |
| `advance_motion_track` | Moves a motion track (one motion playing on a character) on by speed frames |
| `Value` | Gives x back unchanged |
| `blend_motion_track` | Mixes a motion track (one motion playing on the character) from the pose saved when its motion started into the new motion's pose, a little more each frame, so ... |
| `step_motion_track` | Plays a motion track on by speed frames and poses the character's bones to match |
| `step_motion_tracks` | Plays all of o's motion tracks on by speed frames, track 0 last |
| `Viewer_TakeRootDelta` | Takes how far the root bone (the body's centre bone) moved since last frame into the character's movement for the frame (the first three numbers of its ... |
| `save_track_pose_for_blend` | Keeps a copy of the bones that a motion track (one motion playing on the character) moves: the pose blend_motion_track mixes from |
| `Viewer_Start` | Starts the COLLECTION's 3D viewer, the part of the COLLECTION (File 2's gallery of unlocked extras) that shows a character or other model turning on screen |
| `Viewer_SetUpLights` | Sets up the 3D viewer's lights: three lights with their colours and places, black fog from 100 to 4300 game units from the eye, and the ambient light (the dim ... |
| `place_viewer_characters` | Puts the viewer's characters at their places, as the viewer starts |
| `format_motion_file_name` | Writes the motion file's name for file kind k into the viewer's name, as the viewer picks a file to load |
| `pick_motion_file_kind` | Picks which kind of motion file to load (modelFile, the kinds format_motion_file_name lists) from two of the viewer's choices, then writes the file's name |
| `load_motion_file` | Loads the picked motion file and gives the first five characters its motions (the viewer has five places) |
| `Viewer_SetUpCharacter` | Gives a viewer character the picked model and size, then its first motion |
| `ClampLow` | Raises a value to low when it is below it |
| `ClampHigh` | Lowers a value to high when it is above it |
| `Viewer_UpdateCamera` | Moves the 3D viewer's camera as the player holds the stick or the direction buttons |
| `Viewer_ResetCharacter` | Puts a viewer character back to a plain state, runs its frame and aims the camera |
| `update_viewer_character` | A viewer character's frame: keeps where it was and how it was turned, clears two status marks of the last frame (0x2000, and 0x10100 in its flags), runs its ... |
| `step_viewer_character` | The viewer character's motion step, every frame (update_viewer_character calls it) |
| `Viewer_DrawCharacters` | Draws the 3D viewer's characters, every frame a preview is open (CollectionPreview_Draw calls it, and it is taken off the drawing list when the preview closes) |
| `draw_viewer_model_parts` | Draws o's shown model parts, for Viewer_DrawCharacters every frame |
| `get_viewer_skin_work_area` | Gives the memory where drawing pass n keeps its bone positions for bending the model's skin: 8 KB a pass, eight passes, starting 0x2BF000 bytes into the ... |
| `Viewer_PoseSkeleton` | Poses a shown character's skeleton for drawing: keeps a copy of its place (unk80), sizes it, lifts the root when needed and poses the bones |
| `update_viewer_matrix` | Works out where the character stands and how it faces, as one table of 16 numbers (a matrix, at byte 0x50 of its record) that the drawing code uses to place ... |
| `lift_viewer_root` | Lifts a character's root (the body's centre bone) while its bone 21 sits higher than a limit above its place, so tall poses do not sink in the floor |
| `Viewer_StepMotion` | Steps the viewer to the next motion that the character has, d away (100 or -100 jump 100 at once, then single steps) |
| `aim_viewer_camera` | Puts the viewer's eye dist game units away from the first character's place (the first row of the places table, D_00568730), level with it, and points the ... |
| `scale_viewer_first_block` | Sizes the whole model to the character's size: it sets the size in the first part of the skeleton, which every other bone hangs from |
| `start_track_motion` | Starts a motion on one of o's motion tracks (one motion playing on the character) |
| `start_track_motions` | Starts motion `motion` on all of o's tracks from its first motion set, and notes the motion's number on each track |

### [own1_f2.c](own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Collection_ReturnToMainMenu` | Closes the COLLECTION and brings the main menu back: the player sees the COLLECTION's choice screen go and the main menu appear |
| `Shop_GoToState4` | Opens the COLLECTION's movie player (the shop's state 4) at its first step, when the player confirms the movie list while browsing (Shop_BrowseStep) |
| `Shop_GoToState5` | Opens the COLLECTION's sound player (the shop's state 5) at its first step, when the player confirms the music list while browsing (Shop_BrowseStep) |
| `Shop_BackToState2` | Takes the shop back to browsing its lists (state 2), at that state's step 2, once a window has closed: after the movie player, the sound player or the "leave?" ... |
| `Collection_SetFlag` | Turns mark n of list `row` on (on 1) or off in the COLLECTION's second table of marks (gCollectionFlags: one on/off mark per entry, a row per list) |
| `Shop_DrawTitle` | Draws the shop's title, every frame the shop or a 3D preview is open: five pictures from the layout table D_005658CE, then the title text (D_00568480's first ... |
| `Collection_UnlockEntry` | Unlocks bought extra n (0 to 10) when the player leaves the shop (Shop_ApplyAndLeave) |
| `Title_RestartAtSub2` | Sends File 2's title screen on to its attract movies (part 2 of the intro) at the first step, clearing the part's steps and counters |
| `Title_DrawPictureB` | Draws two sprites (flat pictures) of the picture stored under number 0xB, smoothly sampled |
| `func_0054FAA0` | Starts File 2's opening movie (func_0034E0C0) unless movies are switched off (switch 0xE): File 2's twin of start_opening_movie_if_enabled |
| `Title_GetSecondUnlockBit` | Says whether unlock n is open in the second unlock byte (D_00311D55: eight on/off marks of what the player has opened up): not 0 when it is |
| `Unlocks_TestBit0` | Says whether the first mark (value 1) of the first unlock byte (D_00311D53) is on |
| `Unlocks_TestBit2` | Says whether the third mark (value 4) of the first unlock byte (D_00311D53) is on |
| `SelectScreen_Leave` | Leaves File 2's select screen (scenario, character and difficulty choices): it stops the four jobs that draw its steps each frame (the scenario step, ... |
| `Select_HideElem89` | Hides element 89 (0x59) of the select screen, one of the pictures of its scenario step |
| `Select_ShowElem89` | Shows element 89 (0x59) of the select screen, one of the pictures of its scenario step |
| `Choice_HideGroup` | Hides a group of the select screen's pictures: elements 185 to 221 and 234 (numbers 57 to 93 and 106 of its second group, which starts at element 128) |
| `Choice_HideElem84` | Hides element 212 of the select screen (number 84 of its second group, which starts at element 128) |
| `Title_ClearScreenWork` | Gets the memory card load screen ready, as func_00550C90 opens it from the single player menu: sets the background colour to 0, clears the 0xAD00 bytes ... |
| `Lists_StopMusicAndMovie` | Stops the music and the movie before the COLLECTION plays a movie (Shop_PlayMovie) |
| `Lists_StopAudioAndFont` | Leaves the options or hard disk install screen: forgets the title menu's working memory (D_0024B08C), stops the three channels of sound played from the disc ... |
| `draw_shaded_boxes` | Draws n boxes (the items' places) shaded from four corner colours, every frame the COLLECTION's movie list or sound player shows |
| `MenuText_DrawList` | Draws n menu items: a picture item (kind 0) shows part of one of the menu's pictures, tinted color and mirrored when flip is set; any other kind is a plain ... |
| `draw_collection_layout_spritesF2` | File 2's draw_collection_layout_sprites: draws n layout items (14 bytes each, 0xE): kind 0 a part of a picture from font (the table of picture parts; the ... |
| `Layout_DrawSpritesOwnTex` | The same as draw_collection_layout_spritesF2, except that the picture numbers in font are used as they are (not counted from the screen's group, 0x2600) |

### [own2_f2.c](own2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_scrolling_menu_background` | Draws the scrolling menu background: the picture stored under number 9, as two strips at their scroll offsets, which each frame's step moves on and wraps at ... |
| `draw_scrolling_menu_background_part` | The same as draw_scrolling_menu_background, except while the options menu's work (D_0023BE40) is on page 5 (its unk1) at step 2 or 3 (its unk4): then it draws ... |
| `draw_filled_rectangle` | Draws a rectangle filled with one colour (r->color, at half brightness, as the graphics chip counts colour) at depth z (0 is the far end; a negative z wraps to ... |
| `Sprite_DrawScrollStrip` | Draws a strip 512 texels (dots of the picture) wide from the current picture into the screen box s describes, starting u texels in: one of the scrolling menu ... |

### [scene_f2.c](scene_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `clamp_color` | clamp_color: adds an amount to one part of a colour (red, green, blue or see-through) and keeps the answer between 0 and 255, the range a colour part can hold |
| `publish_secondary_scene_color` | publish_secondary_scene_color: hands the scene's second light colour and its three lights to the drawing code, for the models in the COLLECTION's 3D viewer |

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
| `ModeList_Leave` | Closes the select screen's last list and starts the game: stops drawing the select screen's character and partner steps (func_00554870), lets three frames ... |
| `Unlocks_TestBit3` | Says whether one of the extras the save can unlock is unlocked: the mark worth 8 in the first unlock byte (eight on/off marks of what the player has opened up) |
| `Choice_ShowElem84` | Shows piece 212 of the select screen again (128 + 84: the screen's second group of pictures starts at 128) when the player goes from the messages list back to ... |
| `is_hdd_option_disabled` | Says whether the hard disk option is switched off by developer switch 0x52 (switch number 82) |

### [title.c](title.c)

| Function | What it does |
|---|---|
| `return_to_main_menu` | Puts the title back on its main menu (state 1) with the cursor on the entry the player last chose, and clears the "start the game" mark (launch); it also ... |
| `open_select_screen_directly` | Skips the title and opens the select screen at once (state 2, the chosen entry's screen, at its sub-step 5, the select screen itself), used when a finished ... |
| `release_title_keys_and_effects` | Runs when the title task ends: frees the menu's shared pictures (stored under numbers 1 to 6) and stops the jobs the drawing code runs every frame |
| `init_title_task` | The title task's first frame (the title task is the job the game runs every frame while the title is up) |
| `Title_RunTaskStep` | The title task's job, once a frame while the title is up (the task is the job the game's task list runs each frame; its step is how far it has got): step 0 ... |
| `run_title_frame` | One frame of the title screen |
| `run_title_intro` | State 0, the intro: runs its current part |
| `Title_RestartAtSub0` | Sends the intro back to its first part (the logo splash) and clears the step and the part's counters (the timer, the "PRESS START" pulse, and two notes, unk3 ... |
| `Title_RestartAtSub3` | Sends File 2's intro to its fourth part (the logo splash) and clears the step and the counters |
| `Title_RestartAtSub1F2` | Sends File 2's intro to its second part (the opening movie and title), clears the step and the counters, and forgets that START was pressed |
| `restart_intro_at_opening_movie` | Sends the intro back to the opening movie and title, clearing the step and the counters |
| `check_and_latch_start_pressed` | Out: 1 when the player pressed START this frame (the START button's value 0x8000 in the pressed buttons), and it notes the press in w->skip; else 0 |
| `draw_title_picture` | Draws one title picture: sprite s (a flat 2D picture) from the texture tex (a picture loaded for the graphics chip), with see-through edges, and without noting ... |
| `DrawPicAt` | Draws title picture src in the given colour (0xAARRGGBB: the first byte is how solid it is), copying the sprite into s first |
| `draw_title_logo` | Draws the title pictures: which 0 is the company logo of the splash; 1 is the title screen itself, in three parts (a dark background, the grey logo, and the ... |
| `run_splash_screen` | Intro part 0: the logo splash |
| `Title_RestartAtSub1` | Sends File 1's intro to part 1 (the attract movies) and clears the step and the part's counters (the timer, the "PRESS START" pulse, and the unread notes unk3 ... |
| `enter_main_menu_state` | Goes to the main menu (state 1) from the intro, clearing the step, the counters (the timer, the "PRESS START" pulse, and the unread notes unk3 and unkA) and ... |
| `draw_press_start` | Draws "PRESS START", fading in and out: its see-through level follows a sine wave, one swing every 43 frames (about 1.4 seconds) |
| `stop_movie_and_set_wait` | Stops the movie and sets how long to wait for it to close: 10 frames (a third of a second), or 1 when movies are switched off |
| `start_opening_movie_if_enabled` | Starts the opening movie (Movie_PlayTitle), unless movies are switched off (feature 0xE) |
| `Render_EmptyCallback` | A drawing job that draws nothing |
| `Title_CheckButtonCode` | Watches the buttons for File 2's secret code on the title screen |
| `run_opening_movie_and_title` | Intro part 2 (File 2: part 1): the opening movie, then the title screen with "PRESS START". After 32 seconds (0x3C0 frames, 960 at 30 a second) without START ... |
| `run_attract_movies` | The attract movies, played when nobody presses START: one of two demo movies with its own music, taking turns each time (w->demo) |
| `func_0054FE60` | File 2's intro part 0: the first movie the player sees after the logos, the game's opening film (PS2opening.sfd, started by Movie_StartOpeningOnce), with the ... |
| `run_main_menu` | State 1, the main menu |
| `Menu_StartMovieIfEnabled` | Starts the main menu's background movie (Movie_StartMenuLoop), unless movies are switched off |
| `Title_BlinkChoice` | Starts the blink of the entry under the cursor, unless the menu's animated pictures are off (developer switch 0x52) or it is already blinking |
| `draw_main_menu_entries` | Draws the main menu's pictures and animates them, one frame at a time: the background and frame fade to their colours, the entries appear grey, and the entry ... |
| `Title_DrawMenuLabels` | Writes the main menu's entry names as text, centred, from entry first for n entries, the one under the cursor in another colour (yellow; the others grey) |
| `run_chosen_menu_entry` | State 2: runs the screen of the main-menu entry the player chose: 0 the game start sub-menu, 1 the network game, 2 the COLLECTION (File 1: a shop of prizes ... |
| `run_single_player_entry` | Main menu entry 0: a sub-menu with two choices, then what the choice opens |
| `load_then_run_select_screen` | Opens the select screen: on its first frame loads its pictures (load_select_screen), then runs it each frame |
| `draw_start_submenu` | Draws File 1's game start sub-menu: the logo and the two choices, the one under the cursor blinking and then white |
| `Title_DrawPictureMenu` | Draws File 2's collection sub-menu: the logo and two choices, each with its own picture: 0 the collection itself, 1 the screen that offers COLLECTION or DATA ... |
| `Title_DrawTwoEntryMenu` | Draws File 2's game start sub-menu: the logo and two choices (0 the select screen, 1 the memory card load screen), each centred across the screen, the one ... |
| `Title_DrawPictureMenuCb` | File 2's drawing job for the collection sub-menu (a drawing job is a small function the drawing code calls every frame) |
| `Title_DrawMenuParts` | File 2's drawing job for the game start sub-menu (a drawing job is a small function the drawing code calls every frame) |
| `load_prize_pictures` | Loads the 68 (0x44) pictures of File 1's COLLECTION from data\rom\tex\etc\prize\ (prizes, gallery pictures, screenshots and costumes) and keeps each one under ... |
| `run_menu_entry_2` | File 2's main menu entry 2, the collection: a sub-menu of two choices, then the screen chosen (0 the collection, 1 the screen that offers COLLECTION or DATA ... |
| `load_select_screen` | Gets File 1's select screen ready: black background, its working memory cleared, its 27 pictures from select.tex (stored under number 0x4200), and the memory ... |
| `run_select_state_machine` | File 1's select screen, one frame at a time |
| `Title_LeaveSelectScreen` | Leaving the select screen: stops the music and frees its pictures (28 of them, 0x1C; File 2: 36, 0x24) |
| `draw_save_picture` | Draws the memory card picture (save.tm2) on the select screen while the card is in use, when it was loaded |
| `build_select_lists` | Sets File 1's select screen up from the save |
| `place_scenarios_on_wheel` | Puts the scenario pictures on the wheel, the chosen one (s->cur) in front and the others along the row from the place tables (gWheelX x, gWheelY y, gWheelWidth ... |
| `start_scenario_wheel_turn` | Starts a turn of the scenario wheel by one place (dir 1: backwards) |
| `run_scenario_step` | Select step 8 (File 1): the player chooses a scenario on the wheel |
| `go_to_character_step` | Goes to the select screen's character step (state 9), at its start |
| `hide_scenario_wheel_arrows` | Hides the scenario wheel's two arrows (elements 36 and 37) and stops their pulsing |
| `show_scenario_wheel` | Back from the event list to the scenario wheel: puts the wheel back, shows its pictures and hides the list's |
| `show_scenario_item_list` | Shows the chosen scenario's event list in place of the wheel: hides the wheel's pictures, shows the list's and the scenario's own heading (83 to 87), sizes the ... |
| `step_scenario_wheel_turn` | One frame of a turn of the scenario wheel: each picture still moving slides on, grows or shrinks toward its new place, stands on the same floor line (0x110: ... |
| `ScenarioWheel_FadeArrow` | Makes a wheel arrow pulse: it fades in, stays for 16 frames (about half a second), fades out, and starts again |
| `draw_scenario_step` | Draws the scenario step: the scenario pictures around the one in front (the picture of a scenario that is not opened yet animates), the screen's other ... |
| `Sprite2D_DrawTexRectAtDepth` | Draws a textured rectangle at depth z, so that pictures on the select screen can sit in front of or behind each other |
| `Title_DrawColourGrid` | Draws the brightness chart of the options' BRIGHTNESS ADJUST screen (step_brightness_screen): 8 rows of 7 colour boxes, each 92 by 16 dots (0x5C by 0x10; ... |
| `draw_select_pictures` | Draws n of the select screen's pictures (elements), starting at e, skipping hidden ones |
| `Title_HideArrowsAndHighlights` | Hides the character wheel's two arrows and the eight characters' highlights, and stops their pulsing |
| `go_to_scenario_step` | Goes to the select screen's scenario step (state 8), at its start |
| `go_to_partner_step` | Goes to the select screen's partner step (state 10), at its start |
| `hide_character_item_list` | Hides the event list on the character step (pictures 56 to 92 of the character set) |
| `show_character_item_list` | Shows the event list on the character step: its pictures, the chosen scenario's heading (77 to 81), the scroll bar sized for it, and the list from the top |
| `CharScreen_PlacePictures` | Sets up picture n of the character step when the step opens: whether it shows at first, and where |
| `place_character_portraits` | Puts the characters' portraits on the wheel, the one under the cursor in the middle (two places in from the left), and records each portrait's place number (0 ... |
| `CharWheel_FadeArrow` | Makes a character wheel arrow pulse: it fades in, stays for 16 frames (about half a second), fades out, and starts again |
| `step_character_wheel_turn` | One frame of a turn of the character wheel: each portrait slides along a sine curve toward its new place |
| `run_character_step` | Select step 9 (File 1): the player chooses a character on the wheel, and a costume (or which extra character) with up and down |
| `reset_character_wheel` | Sets the character wheel at rest with the first character in front: the cursor and the costume back to 0, each portrait's place on the wheel, and its place on ... |
| `start_character_wheel_turn` | Starts a turn of the character wheel by one place (sub 0: to the right) |
| `draw_character_step` | Draws the character step: the wheel, the chosen character's big picture and profile (five lines of text), the cursor's shine, and the costume name (or the ... |
| `run_partner_step` | Select step 10 (File 1): asks whether the player wants partners |
| `go_to_difficulty_step` | Goes to the select screen's difficulty step (state 11), at its start |
| `run_difficulty_step` | Select step 11 (File 1): the player chooses the difficulty: EASY and NORMAL at first, HARD and VERY HARD once unlocked (the marks worth 4 and 8 in ... |
| `SelectOpen` | Moves n of the select screen's boxes on by one frame: a box opening (anim 1) grows by a fifth, a box closing (anim 2) shrinks by a fifth, each between 0 and 1 |
| `draw_partner_step` | Draws the partner step: the player's character, the boxes (opening and closing, a fifth a frame), and while the player chooses, the cursor on Yes or No with ... |
| `draw_difficulty_step` | Draws the difficulty step: the player's character, the heading boxes, the four row boxes (each as wide as it is open), and while the player chooses, the cursor ... |
| `start_chosen_game` | The title is done: leaves for what the player chose |
| `Title_ApplyDemoOptions` | Puts the options the options screen kept (16 bytes of its work) back into the game's saved options and applies them |
| `request_launch_of_entry_one` | Main menu entry 1, the network game: sets the launch mark (w->launch, "start now") at once, so the title leaves for the network screens at the end of this frame |
| `run_menu_entry_3` | Main menu entry 3: runs the records screen (run_entry_three_page) |
| `release_prize_pictures` | Frees the 68 prize pictures (resource numbers 0x2600 on) and tidies the memory they used |
| `Title_StopDemoMusicAndMovie` | Stops the COLLECTION's movie and its music, by the way the music was started (gDemoMusicState): 2, read straight from the disc as it plays on music channel 1 ... |
| `Title_MoveListCursor` | Moves a list's cursor by `step` lines with the up and down buttons (in pad, the buttons pressed or repeating), staying inside the list of n |
| `Title_MoveListCursorWrap` | Moves a list's cursor by `step` with the left and right buttons (in pad, the buttons pressed or repeating), going round at the ends |
| `DemoCut_StartOpening` | Demo scene 0: plays the opening movie and gets its music ("E3-Bio_Mix.adx") ready, paused, on the second music player |
| `DemoCut_StartEnding` | Demo scene 0x46: plays the ending movie and gets its music ("demo/s414000a.adx") ready, paused, on the second music player |
| `DemoCut_Start` | Starts movie n of the COLLECTION's movie viewer (run_collection_prerecorded_movie): 0 is the opening, 0x46 the ending, and 1 to 0x45 the game's cut scenes ... |
| `is_demo_cutscene_done` | Watches a COLLECTION movie while it plays |
| `is_demo_stream_ready` | Watches a COLLECTION movie while it starts |
| `run_menu_entry_4` | Main menu entry 4: runs the options screen |
| `change_debug_number` | Changes the number of partner w->subSel on the developers' partner screen (the numbers are kept in D_002F88CC) with up and down: by 1, by 10 while a button the ... |
| `Title_SaveDemoOptions` | Keeps a copy of the game's options when the options screen opens, putting any out-of-range value back to its default (button type 0 to 5, else 0; volumes at ... |
| `Title_RestoreDemoOptions` | Puts the options the options screen kept back into the game's options (d->unk2C holds the button type) |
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
| `Menu_StartMovieIfEnabledF2` | File 2's Menu_StartMovieIfEnabled: starts the main menu's background movie loop (Movie_StartOptionsLoop), unless movies are switched off (developer switch 0xE) |
| `Title_RunSelectTask` | Opens File 2's select screen (scenario, character and difficulty choices) when the player starts a game from the main menu (run_single_player_entry) |
| `func_00550C90` | Opens File 2's memory card load screen from the single player menu (run_single_player_entry, choice 1): the player sees the card screen and loads a saved game |
| `run_select_state_machineF2` | The select screen, every frame: reads the pad, goes back to the title after 9000 idle frames (5 minutes at 30 a second), runs the step the screen is on ... |
| `run_scenario_stepF2` | Select step 8: choose a scenario on the wheel |
| `Wheel_Layout` | Lays the scenario wheel's 35 entries out from the picked one (w->cur), each in its place from the gWheelX, gWheelY, gWheelWidth and gWheelHeight tables: an ... |
| `ScenarioWheel_FadeArrowF2` | Fades element 0x24 or 0x25 (the scenario wheel's arrows) in, holds it and fades it out again, over and over: the alpha (see-through amount, 0 to 255) follows a ... |
| `Wheel_ShowEntries` | Lays the wheel out, then sets which elements show |
| `CharWheel_FadeArrowF2` | Fades element 24 or 25 (0x18, 0x19: the character wheel's arrows) in, holds it and fades it out again, over and over, as ScenarioWheel_FadeArrowF2 does (16 ... |
| `Title_MoveListCursorF2` | Moves cursor cur back by step when up is pressed (value 1 in pad) and forward on down (2), within 0 to n - 1, and sounds when it moved; the same code as File ... |
| `Cursor_MoveClamped` | Moves cursor cur back by step when left is pressed (value 4 in pad) and forward on right (8), within 0 to n - 1, and sounds when it moved |

### [title_tables_f1.c](title_tables_f1.c)

**File 1 only.**

### [title_tables_f2.c](title_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
