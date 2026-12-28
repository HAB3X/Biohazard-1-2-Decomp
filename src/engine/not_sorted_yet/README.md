# Not sorted yet

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **not sorted yet**

**This folder:** Code whose place nobody has worked out yet.

## How it works

- Functions whose place is not settled yet. They will move into the right folder once what they do is clear.
- Among them: drop shadows (up to 16 a frame), angles between two characters, the scores after a game (points, 10 for each file read, 500 for a clear) and clearing the suspended game (30 KB).
- Nothing here should be read as final; check the function's own comment.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [archive_pictures_f2.c](archive_pictures_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_archive_pictures_to_memory` | load_archive_pictures_to_memory: loads two pieces of data from two packed files on the disc into memory the caller gives |

### [helpers_own1_f2.c](helpers_own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `get_stage_list_value` | Looks up a message movie's file number by its name for the current scenario (the table f2_D_00359CD0 holds, per scenario, a list of movie names and their file ... |
| `func_00344AE0` | Runs func_1D30E0, an empty function in File 2's main program (File 2's copy of Ingame_RunEmptyHook; func_1D30E0 is the short name of func_001D30E0 in ... |
| `Ingame_StartDrawingF2` | Starts drawing a game in File 2: clears the frame's drawing jobs and the shadow list, takes the screen-sized block of graphics memory the in-game pictures ... |
| `MsgScreen_StartDrawing` | Starts drawing the message screen in File 2: clears the frame's drawing jobs and the shadow list, takes the in-game pictures' block of graphics memory (as ... |
| `get_angles_between_actors` | Works out the up-down and left-right angles from character a to character b (65,536, 0x10000, is one full turn) and writes them to ang |
| `queue_drop_shadow` | Adds a character (obj) to the list of drop shadows drawn this frame (16 at most), with the light's place at that moment (D_003134D0, the place of the light the ... |
| `play_movie_sound` | Starts the sound of ending movie n (0 to 8) on music stream 0 and its subtitles |
| `Ending_Start` | Plays ending movie n (0: the default one, with no sound of its own) and starts its sound first; you see the scenario's ending |
| `Scenario_IsSpecial` | Answers 1 when scenario n is one of the bonus scenarios: Showdown 1, 2 or 3 (21, 22, 23) or Elimination 3, 1 or 2 (27, 29, 30; include/enums/scenario.h), else 0 |
| `Records_CopyLogF2` | Copies the game's record log (the list of things that happened, for the results screen) into the saved list (D_00866EC0, up to 2 KB) and counts them in ... |
| `does_object_match_char_id` | Answers 1 when character o is the one id names, else 0 |
| `SuspendedGame_Clear` | Clears the suspended game (the saved game in progress, gSuspendedGame, 30 KB, 0x7800 bytes) |
| `Results_AddToSystemSave` | Adds a finished game to the system save's results block: block 0 from the results after a game, block 1 from the offline screens |
| `func_0034FD70` | Answers 0 only when the game was cleared, scenario 5 is chosen and results block 1 has exactly one clear of it (this first clear); else 1 |
| `Score_CalcTotalF2` | Works out the game's total score (File 2's version of Score_CalcTotal) for scenario k: points plus 10 per file read, plus 500 for a clear (100 in scenario 3 ... |
| `Score_CalcScenarioF2` | Works out the game's scenario score (File 2's version of Score_CalcScenario) for scenario k: points plus 10 per file read, plus 500 for a clear (100 in ... |
| `Records_GetClearRate` | Answers how many of every 100 games the player cleared (results block player), over all 16 scenarios and 4 difficulties; 0 when no game was played |
| `CountPlaysS16` | Counts the games the player (results block) played over all scenarios and difficulties |
| `get_shot_tally_percents` | Turns the player's eight slot tallies (the records' tallies added each game, unk908; what they count is not proven: the name's "shot" is a guess) into ... |
| `Records_GetCharacterPercents` | Turns the player's games by character (nine counts: the eight characters, and games by a player whose unkBB4 is set, not identified yet) into percentages for ... |
| `Save_GetTallyPercents` | Turns the player's four other tallies (unk92C: four counts added each game; what they count is not known yet) into percentages for the records screen: the ... |
| `CountPlays` | Counts the games the player (results block) played over all scenarios and difficulties |
| `Records_GetAverageVirusPercent` | Answers the player's average virus percent per game (at most 100) for the records screen; 0 when no game was played |
| `Score_GetTimeFactorF2` | Answers the score's time factor for scenario k: the faster the game, the bigger the factor |
| `Unlocks_CheckAll` | Checks every COLLECTION unlock and marks the ones now earned; you then find them new in the COLLECTION. Each entry of each unlock list (the table D_0035DA40) ... |
| `unlock_collection_entry` | Unlocks the COLLECTION entry that this game earned online; you find it new in the COLLECTION. A GAME.BIN function not identified yet (func_7D4ED0) gives the ... |

### [helpers_stubs_f2.c](helpers_stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_ReleaseMovieF2` | Effect_ReleaseMovieF2: frees the memory of an effect movie (a short looping movie shown as a moving picture on a surface of the scene) |
| `func_0034A870` | func_0034A870: does nothing, and nothing in either game calls it or keeps its address: an empty function left in the game |
| `func_0034E2F0` | func_0034E2F0: does nothing, and nothing in either game calls it or keeps its address: an empty function left in the game |
| `func_0034E300` | func_0034E300: does nothing, and nothing in either game calls it or keeps its address: an empty function left in the game |

### [own1_f2.c](own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `flAllocMemoryS` | Allocates memory of the given size from the file memory system |
| `forward_analog_select_switch` | Turns on or off the lock on the controller's ANALOG button (Sony's pad library, tarPADFixedAnalogSelectSwitch): while it is on, pressing ANALOG cannot switch ... |
| `signal_semaphore_from_interrupt` | Signals a semaphore (a counter that lets a waiting job go on) from an interrupt callback (a short job the console runs the moment a piece of hardware calls for ... |
| `tick_sync_counter` | Asks for the next finished picture to be shown on the TV (sets the switch D_00281E10), or, while the delay D_0024AC1C runs, counts that down by one instead |
| `open_archive_member_by_name` | Opens a file inside one of two archives (the disc's big files of game data) by name and returns its handle (the number that names the open file), or 0 when it ... |
| `reset_session_state` | Clears the options and session state (256 bytes, 0x100, from gOptions) and the memory marks (the saved places the game frees memory back to) |
| `release_room_resources` | Releases the room's models, motions and cached resources, including overlay 2's groups when it is loaded (an overlay is a part of the game's program loaded ... |
| `Options_SetFrameWait` | Sets the game's frame rate and keeps it in the options (gOptions.halfRate): 0 is 60 frames a second, 1 is 30 |
| `set_starting_flag_bits` | Turns on the save switches a new game starts with: three lists of switch numbers (D_0021C000, D_0024AD34, D_0021C0B0) into three switch rows (D_003130EC, ... |
| `pad0_is_dualshock2` | Answers 1 when the first controller is a DualShock 2: the port is in use as a controller (type 1) and reports the analog kind 0x73 (sticks on, buttons that ... |
| `func_001B2A80` | Forgets the area each enemy group's kinds were collected for and the first two models (the 4 bytes at D_490C24), and fills gRoomEnemyKinds with 0xFF (none) so ... |
| `f2_func_001B2B50` | Collects the enemy kinds and models one enemy group (1 to 3) of the room's enemy sets has now, so the room loads what its enemies need |
| `func_001B2B20` | File 2's RoomEnemies_CollectKinds: the enemy kinds and models the room's enemy sets use, for each of the three enemy groups |
| `free_image_buffer` | Frees the second font's memory (D_0024AD48, its memory handle), if there is one, and marks the font not loaded (gOptions.fontLoaded = 0), so the next screen ... |
| `set_text_no_shadow` | Turns the shadow of the current draw list's text off (nonzero) or on |
| `func_001BB080` | Answers 1 when the full-screen fade that steps by a level number (LevelFade in fade.c) has reached its last step, 99 (0x63), else 0 |
| `build_update_patch_buffers_once` | Checks the update patch with DNAS once (step_dnas_data_check; the update patch is game code the server can send to fix the game) |
| `draw_transition_panel_10` | Draws the transition panel picture (the start-up cache's picture 10), when it is loaded, at its place on screen (the rectangle D_0021CC40) |
| `release_list_screen_assets` | Releases the list screen's pictures and sounds (it only calls release_list_channels_and_flush) |
| `get_message_table_entry_text` | Returns the first message string of entry n of the message table, decoded, or NULL when there is no table |
| `get_message_string_second` | Returns the second message string of entry n of the message table, decoded, or NULL when there is no table |
| `func_001C2920` | Sets the first 4-byte number of the timed text work (D_003160B0, the lines of speech under a movie, which start_timed_text fills) to 1 |
| `get_card_job_save_block` | Returns the address of the save screen work's first buffer (256 KB, 0x40000 bytes; SaveScreenWork.buf1 in save_screens.c) |
| `restore_saved_options_from_block` | Restores the saved option settings from a block |
| `copy_game_state_from_block` | Copies the system save (gSystemSave: the records and unlocks, 5,236 bytes, 0x1474) from a block of a save just read |
| `SaveData_VerifyScenarioPart` | Verifies part 1 of the save (34,000 bytes, 0x84D0: the suspended game and the summary) in the save screen work's second buffer (SaveScreenWork.buf2 and its ... |
| `verify_and_restore_update_patch_block` | Verifies part 2 of the save (65,616 bytes, 0x10050: the update patch) and, when valid, restores the update patch from it; returns -1 on failure |
| `verify_and_restore_flag_block` | Verifies a save block of 261,320 bytes (0x3FCC8) and, when valid, restores the save switches (the flag sets) from it, which start 264 bytes (0x108) into the ... |
| `get_session_status_code` | Returns the online session's code: D_00318334 plus 100 (0x64) when that is set, else D_00325930, else 0 when neither is set |
| `CngExitSession_online` | Shuts the online network library down (CngExitSession_online: Cng is the in-game network library; it only calls CnInetNetworkCleanup_online) |
| `run_movie_step_if_mode_one` | Runs the movie player's frame step (update_movie) when the switch gOptions.unk15 is 1 (the switch that says the movie player is in use) |

### [own2_f2.c](own2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `release_all_motion_resources` | Frees every loaded set of character motions (the stored animations): the characters' own, the extra and paired stores, and the event scenes' motions |
| `reset_update_patch_pointers` | Makes the game use its own three areas again for the current update patch, its work copy and its record |
| `verify_and_restore_save_sections` | Checks part 0 of a save just read from the memory card and, when it is sound, puts its options and its system save back into the game |
| `set_bit_in_array` | Turns on switch n of a bit array |
| `get_save_screen_text` | Returns text n of the save screens in the language the options choose |
| `draw_text_list_fixed_lines` | Draws the notice the game shows at start-up when no DualShock 2 is in the first controller port: the lines of the list D_0021F0A0, one under the other (20 ... |
| `set_alpha_render_state_two` | Sends the drawing's blend setting (how a picture mixes with what is behind it, the ALPHA setting) number 2 to the graphics chip |
| `restore_flag_sets_from_save` | Adds what a save just read has unlocked to the game's system save |
| `clear_extra_save_block` | Empties the extra save block (the 320 bytes, 0x140, with the save's summary text) |
| `func_001CCAF0` | Starts the online game itself once every player is ready: sets how full the send queue may get before the connection counts as stuck (to the byte count ... |
| `reset_data_check_state` | Gets ready to check the update patch again: clears step_dnas_data_check's step, its two counters and its answer, then loads the INSDNAS program part (overlay ... |
| `step_dnas_data_check` | Runs one step of checking the update patch with DNAS (File 2's twin of File 1's UpdatePatch_LoadStep) |
| `test_bit_in_array` | Answers 1 when switch n of a bit array is on, 0 when it is off |
| `set_bits_from_byte_list` | Turns on the switches of a bit array whose numbers are listed in n bytes at src |
| `save_block_has_extra_text` | Answers 1 when part 1 of a save has summary text (its extra block, 33,680 bytes, 0x8390, into the part, is not empty), 0 when it does not |
| `clear_four_option_pairs` | Clears four pairs of option values (four 1-byte values 224 bytes, 0xE0, into gOptions and four 2-byte values after them) when the game starts up ... |
| `clear_slots_over_limit` | Empties each of the 32 records of the table D_002F7450 (140 bytes each) in use (first 2-byte value not 0) whose number 11 bytes in is above limit |
| `load_save_sections_from_block` | Copies part 1 of a save just read into the game: the suspended game (30 KB, 0x7800 bytes) and the extra block |
| `load_scenario_sound_bank` | Loads the sound set (bank) of the scenario being played into sound slot 13 |
| `load_overlay_4_or_6` | Loads one program part (overlay) for the online check: NETDNAS (4) when a is 0, INSDNAS (6) otherwise |
| `release_list_channels_and_flush` | Frees the list screen's pictures and sounds (the assets numbered 1 to 4 and 10: the name's "channels") and packs the free memory together |
| `register_lobby_texture_slots` | Frees the lobby's pictures (the assets numbered 0x4000 to 0x401C and 0x4100) and packs the free memory together |
| `count_pending_send_bytes` | Answers how many bytes are still waiting to be sent in the online game's two send queues, or 0 when the connection state D_003181D6 is 7 (what 7 is not known ... |
| `func_001B87B0` | Answers a sound number offset for a character: when it wears another model (its other-model number, kept 3,016 bytes, 0xBC8, into it, is not 0) from the ... |
| `Actor_PlayKindSound` | Plays one of a character's motion sounds (footstep-like sounds for kinds 0 and 1, picked at random from two; one sound for kinds 2 and 3; two at random for ... |
| `store_save_sections_to_block` | Fills part 1 of a save about to be written: the suspended game (0x7800 bytes at +0x10) and the extra block (0x140 bytes at +0x8390), each cleared first |
| `store_update_patches_to_block` | Fills part 2 of a save about to be written: the update patch (0x8000 bytes at +0x10) and its record (0x40 bytes at +0x10010) |
| `start_timed_text` | Starts the lines of speech for movie n that time their text without a file (see collection_subtitles_f2.c): clears the timed text work (D_003160B0, 544 bytes) ... |
| `merge_save_flags_into_game_state` | Adds what a save just read has unlocked to the game's system save (fill_save_flag_sets does the opposite), then marks each group of items the player now has in ... |
| `fill_save_flag_sets` | Fills a save's unlock lists from the game's system save before it is written (merge_save_flags_into_game_state does the opposite) |
| `set_default_flag_bits` | Turns on the first switches of each of the five unlock lists that start 5,032 bytes (0x13A8) into the system save: how many in each comes from the table ... |
| `set_new_game_flags` | Gives the system save the starting unlocks: the first switches of both sets of five unlock lists, the starting unlock bytes and words, and four fixed values |
| `request_voice_member` | Loads voice n from the voice archive into voice slot id (0 to 4) and records which one is there (n plus 1), or 0 when loading fails |
| `start_voice_member_5_stream` | Plays voice 5 on sound stream 1 unless the stream is already playing |
| `fill_and_sign_save_image` | Fills all three parts of a save about to be written and encodes each (see the top of this file) |
| `load_update_patches_from_block` | Puts the update patch of a save just read in place: lays out the patch (32 KB, 0x8000 bytes), its record (256 bytes, 0x100) and its work area in the patch ... |
| `verify_and_restore_save_block` | Checks a whole save just read and, when it is sound, keeps a copy, fills its unlock lists from the system save and encodes the copy again |
| `write_and_sign_save_part` | Fills one part of a save about to be written and encodes it: the part the card screen's mode names (0, 1 or 2; kept 248 bytes, 0xF8, into the card screen's ... |
| `start_new_game_state` | Empties the system save and sets what a brand-new one starts with (File 2's version) |
| `build_save_summary_text` | Writes the summary a save shows on the card screen into the extra block: the scenario's name, the room's name and the player's character (or the other model ... |
| `check_first_pad_ready` | Checks the controller in the first port at start-up |
| `draw_fullscreen_fade_rect` | Draws the full-screen fade (a 640 by 448 cover of one colour that black-outs use) when it is on, in its colour and see-through amount |
| `start_card_job_two` | Starts memory card job 2 for the current save file: sets the job number (D_00308E18 = 2), clears its state (D_00308DA4, MemcardWork, D_00308D84), keeps its two ... |
| `WeaponSound_QueueBank` | Queues the sounds (sound bank "weapon%02d") of the item in the character's hand to load into the character's weapon sound slot (its number plus 8), and tells ... |
| `Actor_InViewRoomGroup` | Answers 1 when the actor belongs to one of the room's three enemy groups (its type byte matches that group's type in gWorldState.type) and its room is in the ... |
| `WeaponSound_LoadBank` | Loads the sounds (sound bank "weapon%02d") of the item in the character's hand into the character's weapon sound slot (its number plus 8) at once |
| `load_character_voice_bank` | Loads a character's voice sounds into its voice slot (its number plus 4): the file is named by the character, or by the other model it wears (one fixed name ... |
| `blend_layer_motion` | Blends one animation layer of a model's bones between its current pose (weight t) and the pose kept before (1 minus t) |
| `blend_layer_pose` | Blends every bone of layer id, from bone n on, between its current pose (weight t) and the pose save_layer_pose kept (weight inv): its size, its turn (the ... |
| `f2_func_001B29F0` | Forgets which player motion set is loaded (gWorldState.playerMotions = 0), so the next room loads its own set again |
| `CollectionSlot_Clear` | Empties one COLLECTION model slot (2,080 bytes, 0x820) and marks it unused (0xFFFF in its number, 2,064 bytes, 0x810, in) |

### [own3_f2.c](own3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_list_entries_in_column` | Draws the lines of save screen text 0x48 ("saving writes over the scenario's save data") one under the other, 20 pixels apart, 80 pixels below the save ... |
| `play_sound_table_entry` | Stops all sound and the three music streams, then plays what entry b of sound table a says: a sound from sound bank 12 (a bank is a set of short sounds loaded ... |
| `McAct_PickExtraFile` | Points the memory card job at extra file n of its save layout (entry n + 4): its path and size |
| `draw_fade_overlay` | Draws the full-screen fade (gLevelFade) in its colour, with its level (0.0 to 1.0) as the see-through amount, when it is up and not 0 |
| `draw_brightness_overlay` | Draws the brightness option over the whole screen each frame |
| `draw_screen_effects_f2` | Draws the frame's screen effects each frame |
| `draw_save_yes_no_choice` | Draws the save screen's yes/no line, the chosen answer in red: the line's start (one of two short texts, D_00243830 when the option gOptions.unk3 is 2, else ... |
| `load_next_timed_text` | Loads the next entry of a timed message list: its start and end frames, and up to two of its message texts (decoded from the list's strings) |
| `TimedText_Update` | Runs the timed message list one frame: waits for the entry's start frame, shows its lines until its end frame, then loads the next one; an entry below 0 ends ... |
| `card_confirm_msg37` | The save screen's question "quit without saving the main data?" (text 0x37, or 0x35 "quit the game without saving" in a game) |
| `card_confirm_msg37_twin` | The same question as card_confirm_msg37 (save screen state 8), for state 12: the one the save screens move to after a save is written over (SaveScreen_Rewrite) ... |
| `card_confirm_msg38` | The save screen's question "quit without loading the main data?" (text 0x38) |
| `card_confirm_msg38_twin` | The same question as card_confirm_msg38 (save screen state 9), for state 13: the one the save screens move to after a save's unlocks are loaded ... |
| `card_confirm_msg47_with_list` | The question "save your play so far?" (text 0x47), with text 0x48's warning below it when offline |

### [own4_f2.c](own4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_cockpit_pictures` | Loads the cockpit pictures (the on-screen status pictures) from data\rom\scene\pit_tex\cockpit.tex as pictures 0x2600 to 0x2603 (picture numbers in the picture ... |
| `load_init_tex_pictures` | Loads the pictures of the init.tex bundle (file name D_002478B0) into the picture cache (the store of loaded pictures by number): at most four, numbered from ... |
| `load_demo_common_pictures` | Loads the pictures of another picture bundle (the file D_00247810 names, not init.tex) into the picture cache as numbers 1 up: every picture but the bundle's ... |
| `Profile_DecodeInPlace` | Unscrambles one part of a memory card save in place (own2_f2.c's top calls them parts; "profile container" is the old name) and checks it |
| `update_flagged_player_objects` | Runs a GAME.BIN update not identified yet (func_543780) on each player whose request switch is on, then turns the switch off |
| `update_following_room_sound` | Keeps a room sound from sound bank 2 (a set of short sounds loaded together) on its source: starts it at the source's position (or with none, and stops ... |
| `request_bank0_event_sound` | Plays a sound effect from sound bank 1, with no place (request_bank1_sound_no_owner with none): sound 80 or 81 (0x50, 0x51) in Elimination 3, 1 and 2 ... |
| `load_npc_motion_table_if_allowed` | Loads the motions of the character with this id into the shared motion store (gMotionStores), when the id is in the list of allowed ids (D_00247710, ended by ... |
| `count_text_cells` | Counts the cells (letter places) a text takes on screen: a two-byte (Japanese) letter counts 2, a line break none, and the two four-letter tags "&lt;p?>" and ... |
| `count_text_cells_by_encoding` | Counts the cells (letter places) a text takes on screen, for the text's encoding |
| `RoomSounds_EndAndClearF2` | File 2's RoomSounds_EndAndClear, for leaving the room: each of the four active slots whose sound does not loop plays its end sound (the next sound, id + 1) at ... |
| `encode_profile_container` | Scrambles one part of a memory card save in place before it is written (Profile_DecodeInPlace undoes it) |
| `start_object_stream` | Starts the sound stream with this id (0 to 199, 0xC7; a higher id plays 0) on channel ch + 1 for the object o, from a voice slot: a player character (its type, ... |
| `load_select_pictures` | Loads the pictures of the select screen's picture bundle (the file D_002478D0 names) into the picture cache as numbers 0x4200 up, and stores each one's cache ... |

### [stubs_f1.c](stubs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `return_one_stub` | return_one_stub: always answers 1 |

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_frame_wait` | Stores how many v-blanks (the TV's 60 pictures a second) each frame lasts beyond one, D_00281E08 (the swap code's nextSwapWait): 0 for 60 frames a second, 1 ... |
| `func_001A0990` | Sets gClays, the address of the table of model parts ready to draw (a "clay" is Capcom's word for a model part made ready for the graphics chip; mesh_packets.c ... |
| `func_001A8A90` | Returns 1 |
| `func_001AC0A0` | Returns 0 |
| `func_001AC0B0` | Empty function |
| `func_001AC0C0` | Empty function |
| `func_001AC0D0` | Empty function |
| `func_001AC0E0` | Empty function |
| `func_001AC0F0` | Empty function |
| `Sound_SendRequests` | Sends the queued sound commands to the sound driver (the program on the sound chip's own processor that plays the sounds; it only calls SdrSendReq) |
| `func_001AC9C0` | Runs one step of the sound bank load queue (SoundBank_ServiceQueueF2: it loads the next sound bank waiting to be loaded) and returns its result |
| `func_001AEDF0` | Clears the option byte gOptions.unkD (13 bytes in; what the setting is is not known yet) |
| `func_001AF180` | Empty function |
| `func_001B0420` | Returns the option byte gOptions.unkB (11 bytes in) |
| `func_001B3450` | Empty function |
| `func_001B3800` | Empty function |
| `func_001B3810` | Empty function |
| `func_001B3820` | Returns 0 |
| `func_001B7A80` | Empty function |
| `func_001B98E0` | Starts music or speech: passes its three values (n, the stream; fid, the file in the archive; ptid, the archive part) to f2_func_001AD420, File 2's ... |
| `func_001BA950` | Empty function |
| `func_001BBD90` | Returns the byte D_00307FD0, which the start-up code keeps (which of its states it holds is not known yet) |
| `DataCheck_Reset` | Gets ready to check the update patch again (it only calls reset_data_check_state) |
| `Boot_RunStep` | Runs one step of the start-up sequence (it only calls Boot_SequenceStep) |
| `func_001BFBE0` | Empty function |
| `get_options_menu_text` | Returns the current language's entry of gOptionsMenuTexts |
| `get_button_action_names` | Returns the current language's list of the controller settings' action names (appeal shift, reload, move/select ...) (read from the disc) |
| `get_button_layout_lists` | Returns the current language's list of six lists of three button actions in different orders (read from the disc) |
| `get_brightness_screen_text` | Returns the current language's entry of gBrightnessScreenTexts |
| `get_screen_adjust_text` | Returns the current language's entry of gScreenAdjustTexts |
| `get_sound_settings_text` | Returns the current language's entry of gSoundSettingsTexts |
| `get_save_load_settings_text` | Returns the current language's entry of gSaveLoadSettingsTexts |
| `get_hdd_settings_text` | Returns the current language's entry of gHddSettingsTexts |
| `get_costume_names` | Returns the current language's list of NORMAL, TYPE-B ... TYPE-F (read from the disc) |
| `get_character_profile_text` | Returns the current language's list of a character's profile (name, job, age, height and weight) (read from the disc) |
| `get_difficulty_names` | Returns the difficulty names in the current language (the save summary shows the saved one) |
| `get_extra_rule_names` | Returns the extra rule names (default, no partner, infinity, nightmare) in the current language |
| `QuitConfirm_GetText` | Returns the current language's entry of gQuitConfirmTexts |
| `get_button_hint_text` | Returns the current language's entry of gButtonHintTexts |
| `get_in_game_options_text` | Returns the current language's entry of gInGameOptionsTexts |
| `SaveConfirm_GetText` | Returns the current language's entry of gSaveConfirmTexts |
| `get_achievement_list_text` | Returns the current language's list of achieved items and obtained SP items, CHARACTER, DIFFICULTY, PLAY TIME (read from the disc) |
| `get_character_log_basic_text` | Returns the current language's list of basic data: play time, result points, moved distance, survival rate (read from the disc) |
| `get_character_log_scenario_text` | Returns the current language's entry of gCharacterLogScenarioTexts |
| `get_character_log_battle_text` | Returns the current language's entry of gCharacterLogBattleTexts |
| `get_character_log_achievement_text` | Returns the current language's entry of gCharacterLogAchievementTexts |
| `get_character_log_sp_item_text` | Returns the current language's entry of gCharacterLogSpItemTexts |
| `get_character_log_menu_text` | Returns the current language's entry of gCharacterLogMenuTexts |
| `get_character_log_tab_text` | Returns the current language's list of tab names: basic, battle and cooperation, scenario (read from the disc) |
| `get_violence_warning_text` | Returns the current language's list of 'this game contains violent scenes and grotesque expressions' (read from the disc) |
| `func_001C50A0` | Save screen 4 (SaveScreen_RunF2 runs it with the save work): ends at once |
| `func_001CCB60` | Empty function: the step of state 7 in the online session's table of state steps (_jump_tbl, which mcsls_move runs each frame) |
| `func_001CCB70` | Empty function: the step of state 8 in the online session's table of state steps (_jump_tbl, which mcsls_move runs each frame) |
| `CngExitSession` | Does nothing (CngExitSession: Cng is the in-game network library; "exit session"; File 2's copy is empty) |
| `func_001D30E0` | Empty function |

Made by `tools/signs.py`.
