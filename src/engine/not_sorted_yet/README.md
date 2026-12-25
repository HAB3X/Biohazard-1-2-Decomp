# Not sorted yet

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **not sorted yet**

**This folder:** Code whose place nobody has worked out yet.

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
| `get_stage_list_value` | Looks up a named value for the current scenario (f2_D_00359CD0 holds a list of names and values per scenario) and returns it; -1 when the scenario has no list ... |
| `func_00344AE0` | Runs func_1D30E0, an empty function in File 2's main program (File 2's copy of Ingame_RunEmptyHook) |
| `Ingame_StartDrawingF2` | Starts drawing a game in File 2: clears the frame's drawing jobs and the shadow list, puts the movie picture back to full screen, hands each frame to ... |
| `MsgScreen_StartDrawing` | Starts drawing the message screen in File 2: the same as Ingame_StartDrawingF2, but each frame goes to draw_message_screen and the camera is left as it is |
| `get_angles_between_actors` | Works out the up-down and left-right angles from character a to character b and writes them to ang |
| `queue_drop_shadow` | Adds a character (obj) to the list of drop shadows drawn this frame (16 at most), with the light's place (D_003134D0) at that moment |
| `play_movie_sound` | Starts the sound of ending movie n (0 to 8) on music stream 0 and its subtitles |
| `Ending_Start` | Plays ending movie n (0: the default one, with no sound of its own) and starts its sound first |
| `Scenario_IsSpecial` | Answers 1 when scenario n is 0x15, 0x16, 0x17, 0x1B, 0x1D or 0x1E, else 0 |
| `Records_CopyLogF2` | Copies the game's record log (the list of things that happened, for the results screen) into the saved list (D_00866EC0) and counts them in D_0024B544 |
| `does_object_match_char_id` | Answers 1 when character o is the one id names, else 0 |
| `SuspendedGame_Clear` | Clears the suspended game (the saved game in progress, gSuspendedGame, 0x7800 bytes) |
| `Results_AddToSystemSave` | Adds a finished game to the system save's results block: block 0 from the results after a game, block 1 from the offline screens |
| `func_0034FD70` | Answers 0 only when the game was cleared, scenario 5 is chosen and results block 1 has exactly one clear of it (this first clear); else 1 |
| `Score_CalcTotalF2` | Works out the game's total score (File 2's version of Score_CalcTotal) for scenario k: points plus 10 per file read, plus 500 for a clear (100 in scenario 3 ... |
| `Score_CalcScenarioF2` | Works out the game's scenario score (File 2's version of Score_CalcScenario) for scenario k: points plus 10 per file read, plus 500 for a clear (100 in ... |
| `Records_GetClearRate` | Answers how many of every 100 games the player cleared (results block player), over all 16 scenarios and 4 difficulties; 0 when no game was played |
| `CountPlaysS16` | Counts the games the player (results block) played over all scenarios and difficulties |
| `get_shot_tally_percents` | Turns the player's eight slot tallies into percentages for the records screen: out[1] to out[7] get each slot's share; out[0] gets what is left of 100 |
| `Records_GetCharacterPercents` | Turns the player's games by character (nine counts: eight characters and one more slot) into percentages for the records screen |
| `Save_GetTallyPercents` | Turns the player's four other tallies into percentages for the records screen: the first three get their share and the fourth what is left of 100 |
| `CountPlays` | Counts the games the player (results block) played over all scenarios and difficulties |
| `Records_GetAverageVirusPercent` | Answers the player's average virus percent per game (at most 100) for the records screen; 0 when no game was played |
| `Score_GetTimeFactorF2` | Answers the score's time factor for scenario k: the faster the game, the bigger the factor |
| `Unlocks_CheckAll` | Checks every COLLECTION unlock and marks the ones now earned |
| `unlock_collection_entry` | Unlocks the COLLECTION entry that this game earned (func_7D4ED0 names its list and number; nothing when none): marks it got and, the first time, fresh, and ... |

### [helpers_stubs_f2.c](helpers_stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_ReleaseMovieF2` | Effect_ReleaseMovieF2: frees the memory of a movie that was shown as a special effect |
| `func_0034A870` | func_0034A870: does nothing, and nothing in either game calls it or keeps its address: an empty function left in the game |
| `func_0034E2F0` | func_0034E2F0: does nothing, and nothing in either game calls it or keeps its address: an empty function left in the game |
| `func_0034E300` | func_0034E300: does nothing, and nothing in either game calls it or keeps its address: an empty function left in the game |

### [own1_f2.c](own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `flAllocMemoryS` | Allocates memory of the given size from the file memory system |
| `forward_analog_select_switch` | Stores the setting that fixes the analog mode (calls tarPADFixedAnalogSelectSwitch) |
| `signal_semaphore_from_interrupt` | Signals a semaphore from an interrupt callback |
| `tick_sync_counter` | Asks for the display swap (D_00281E10), or, while the delay D_0024AC1C runs, counts that down instead |
| `open_archive_member_by_name` | Opens an archive member by name in one of two archives and returns its handle, or 0 when it is not found |
| `reset_session_state` | Clears the options and session state (0x100 bytes from gOptions) and the heap checkpoints |
| `release_room_resources` | Releases the room's models, motions and cached resources, including overlay 2's groups when it is loaded |
| `Options_SetFrameWait` | Sets the game's frame rate and keeps it in the options (gOptions.halfRate): 0 is 60 frames a second, 1 is 30 |
| `set_starting_flag_bits` | Sets the flag bits listed in three byte lists |
| `pad0_is_dualshock2` | Whether pad 0 is a DualShock 2 (analog with pressure: flags 0x73) |
| `func_001B2A80` | Forgets the area each enemy group's kinds were collected for and the first two models, and fills gRoomEnemyKinds with 0xFF. Nothing in the C or the asm calls ... |
| `f2_func_001B2B50` | Collects the enemy kinds and models one enemy group of the room's enemy sets has now |
| `func_001B2B20` | File 2's RoomEnemies_CollectKinds: the enemy kinds and models the room's enemy sets use, for each of the three enemy groups |
| `free_image_buffer` | Frees the image buffer, if there is one |
| `set_text_no_shadow` | Turns the shadow of the current draw list's text off (nonzero) or on |
| `func_001BB080` | Whether the full-screen fade with a float level (LevelFade in fade.c) has reached its end (0x63) |
| `build_update_patch_buffers_once` | Once, builds the snapshot buffers and records their addresses |
| `draw_transition_panel_10` | Draws the transition panel texture for cache slot 10 |
| `release_list_screen_assets` | Releases the list screen's assets (calls release_list_channels_and_flush) |
| `get_message_table_entry_text` | Returns the first message string of entry n of the message table, decoded, or NULL when there is no table |
| `get_message_string_second` | Returns the second message string of entry n of the message table, decoded, or NULL when there is no table |
| `func_001C2920` | Sets the first word of the menu list entry to 1 |
| `get_card_job_save_block` | Returns the address of the save screen work's first 0x40000-byte buffer (SaveScreenWork.buf1 in save_screens.c) |
| `restore_saved_options_from_block` | Restores the saved option settings from a block |
| `copy_game_state_from_block` | Copies the 0x1474-byte game state from a block |
| `verify_save_block_84d0` | Verifies the 0x84D0-byte save in the save screen work's second buffer (SaveScreenWork.buf2 and its mode); returns -1 when the check fails and 0 when it passes |
| `verify_and_restore_update_patch_block` | Verifies a 0x10050-byte save block and, when valid, restores the snapshot buffers from it; returns -1 on failure |
| `verify_and_restore_flag_block` | Verifies a 0x3FCC8-byte save block and, when valid, restores the flag sets from it; returns -1 on failure |
| `get_session_status_code` | Returns the session's error or status code, offset by 0x64 when the second code is set, or 0 when neither is set |
| `CngExitSession_online` | Shuts the online network library down |
| `run_movie_step_if_mode_one` | Runs a movie step when the movie mode is 1 |

### [own2_f2.c](own2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `release_all_motion_resources` | Frees every loaded set of character motions (the stored animations): the characters' own, the extra and paired stores, and the event scenes' motions |
| `reset_update_patch_pointers` | Points the current update patch, its work copy and its record at the game's own three areas for them |
| `verify_and_restore_save_sections` | Checks part 0 of a save just read from the memory card and, when it is sound, puts its options and its system save back into the game |
| `set_bit_in_array` | Turns on switch n of a bit array |
| `get_save_screen_text` | Returns text n of the save screens in the language the options choose |
| `draw_text_list_fixed_lines` | Draws the notice the game shows at start-up when no DualShock 2 is in the first controller port: the lines of the list D_0021F0A0, one under the other (20 ... |
| `set_alpha_render_state_two` | Sets the drawing's see-through setting (alpha) to mode 2 |
| `restore_flag_sets_from_save` | Adds what a save just read has unlocked to the game's system save |
| `clear_extra_save_block` | Empties the extra save block (the 0x140 bytes with the save's summary text) |
| `func_001CCAF0` | Starts the online game itself once every player is ready: sets how full the send queue may get before the connection counts as stuck (D_00249564 bytes left ... |
| `reset_data_check_state` | Gets ready to check the update patch again: clears step_dnas_data_check's step, its two counters and its answer, then loads the INSDNAS program part (overlay ... |
| `step_dnas_data_check` | Runs one step of checking the update patch with DNAS (File 2's twin of File 1's UpdatePatch_LoadStep) |
| `test_bit_in_array` | Answers 1 when switch n of a bit array is on, 0 when it is off |
| `set_bits_from_byte_list` | Turns on the switches of a bit array whose numbers are listed in n bytes at src |
| `save_block_has_extra_text` | Answers 1 when part 1 of a save has summary text (its extra block, at +0x8390, is not empty), 0 when it does not |
| `clear_four_option_pairs` | Clears four pairs of option values (the bytes at +0xE0 and the halfwords at +0xE4 of gOptions) when the game starts up |
| `clear_slots_over_limit` | Empties each of the 32 entries of D_002F7450 in use (first halfword not 0) whose number at +0xB is above limit |
| `load_save_sections_from_block` | Copies part 1 of a save just read into the game: the suspended game (0x7800 bytes) and the extra block |
| `load_scenario_sound_bank` | Loads the sound set (bank) of the scenario being played into sound slot 13 |
| `load_overlay_4_or_6` | Loads one program part (overlay) for the online check: NETDNAS (4) when a is 0, INSDNAS (6) otherwise |
| `release_list_channels_and_flush` | Frees the list screen's pictures and sounds (asset keys 1 to 4 and 10) and packs the free memory together |
| `register_lobby_texture_slots` | Frees the lobby's pictures (asset keys 0x4000 to 0x401C and 0x4100) and packs the free memory together |
| `count_pending_send_bytes` | Answers how many bytes are still waiting to be sent in the online game's two send queues, or 0 when D_003181D6 is 7 (what 7 is not known yet) |
| `func_001B87B0` | Answers a sound number offset for a character: from table D_73DED1 when it wears another model (+0xBC8 not 0), else from table D_73E000 by its character ... |
| `Actor_PlayKindSound` | Plays one of a character's motion sounds (footstep-like sounds for kinds 0 and 1, picked at random from two; one sound for kinds 2 and 3; two at random for ... |
| `store_save_sections_to_block` | Fills part 1 of a save about to be written: the suspended game (0x7800 bytes at +0x10) and the extra block (0x140 bytes at +0x8390), each cleared first |
| `store_update_patches_to_block` | Fills part 2 of a save about to be written: the update patch (0x8000 bytes at +0x10) and its record (0x40 bytes at +0x10010) |
| `start_timed_text` | Starts the lines of speech for Collection movie n that time their text without a file (see collection_subtitles_f2.c): clears the text work and loads the ... |
| `merge_save_flags_into_game_state` | Adds what a save just read has unlocked to the game's system save (fill_save_flag_sets does the opposite), then marks each group of items the player now has in ... |
| `fill_save_flag_sets` | Fills a save's unlock lists from the game's system save before it is written (merge_save_flags_into_game_state does the opposite) |
| `set_default_flag_bits` | Turns on the first switches of each of the five unlock lists at +0x13A8 of the system save: how many comes from the table D_002493F8 |
| `set_new_game_flags` | Gives a new system save what the player has from the start: the first switches of both sets of five unlock lists, the starting unlock bytes and words, and some ... |
| `request_voice_member` | Loads voice n from the voice archive into voice slot id (0 to 4) and records which one is there (n plus 1), or 0 when loading fails |
| `start_voice_member_5_stream` | Plays voice 5 on sound stream 1 unless the stream is already playing |
| `fill_and_sign_save_image` | Fills all three parts of a save about to be written and encodes each (see the top of this file) |
| `load_update_patches_from_block` | Puts the update patch of a save just read in place: lays out the patch (0x8000 bytes), its record (0x100) and its work area in the memory at D_0031383C[0], ... |
| `verify_and_restore_save_block` | Checks a whole save just read and, when it is sound, keeps a copy, fills its unlock lists from the system save and encodes the copy again |
| `write_and_sign_save_part` | Fills one part of a save about to be written and encodes it: the part the card screen's mode (+0xF8) names (0, 1 or 2; see the top of this file) |
| `start_new_game_state` | Empties the system save and sets what a brand-new one starts with (File 2's version) |
| `build_save_summary_text` | Writes the summary a save shows on the card screen into the extra block: the scenario's name, the room's name and the player's character (or the other model ... |
| `check_first_pad_ready` | Checks the controller in the first port at start-up |
| `draw_fullscreen_fade_rect` | Draws the full-screen fade (a 640 by 448 cover of one colour that black-outs use) when it is on, in its colour and see-through amount |
| `start_card_job_two` | Starts memory card job 2 for the current save file: sets the job's two values, the file's path and its size from the card's file table |
| `WeaponSound_QueueBank` | Queues the sounds (sound bank "weapon%02d") of the item in the character's hand to load into the character's weapon sound slot (its number plus 8), and tells ... |
| `Actor_InViewRoomGroup` | Answers 1 when the actor is of one of the world's three grouped kinds and its room is in the same group (by that kind's room table) as the room in view, 0 ... |
| `WeaponSound_LoadBank` | Loads the sounds (sound bank "weapon%02d") of the item in the character's hand into the character's weapon sound slot (its number plus 8) at once |
| `load_character_voice_bank` | Loads a character's voice sounds into its voice slot (its number plus 4): the file is named by the character, or by the other model it wears (one fixed name ... |
| `blend_layer_motion` | Blends one animation layer of a model's bones between its current pose (weight t) and the pose kept before (1 minus t) |
| `blend_layer_pose` | Blends every bone of layer id, from bone n on, between its current pose (weight t) and the pose save_layer_pose kept (weight inv): its size, its turn (the ... |
| `f2_func_001B29F0` | Forgets the player motion set loaded |
| `CollectionSlot_Clear` | Empties one 0x820-byte Collection slot and marks it unused (0xFFFF at +0x810) |

### [own3_f2.c](own3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_list_entries_in_column` | Draws the lines of save screen text 0x48 ("saving writes over the scenario's save data") one under the other, 20 pixels apart, 80 pixels below the save ... |
| `play_sound_table_entry` | Stops all sound and the three music streams, then plays what entry b of sound table a says: a bank 12 sound (kind 1), a stream (kind 3), or a voice (kinds 4 to ... |
| `start_save_of_file_n` | Points the memory card job at extra file n of its save layout (entry n + 4): its path and size, and a bit in the job's mask for each of the other extra files |
| `draw_fade_overlay` | Draws the full-screen fade (gLevelFade) in its colour, with its level (0.0 to 1.0) as the see-through amount, when it is up and not 0 |
| `draw_brightness_overlay` | Draws the brightness option over the whole screen each frame: 0x80 draws nothing; above 0x80 adds white (strength level - 0x80), below it darkens with black ... |
| `draw_screen_effects_f2` | Draws the frame's screen effects each frame: clears the screen to black once, draws the full-screen fade to black when not in a game (gOptions.inGame 0), then ... |
| `draw_save_yes_no_choice` | Draws the save screen's yes/no line, the chosen answer in red: the line's start (D_00243830 when gOptions.unk3 is 2, else D_00243838), then YES, "/" and NO ... |
| `load_next_timed_text` | Loads the next entry of a timed message list: its start and end frames, and up to two of its message texts (decoded from the list's strings) |
| `TimedText_Update` | Runs the timed message list one frame: waits for the entry's start frame, shows its lines until its end frame, then loads the next one; an entry below 0 ends ... |
| `card_confirm_msg37` | The save screen's question "quit without saving the main data?" (text 0x37, or 0x35 "quit the game without saving" in a game) |
| `card_confirm_msg37_twin` | The same question as card_confirm_msg37, for another of the save screens' states (the same code) |
| `card_confirm_msg38` | The save screen's question "quit without loading the main data?" (text 0x38) |
| `card_confirm_msg38_twin` | The same question as card_confirm_msg38, for another of the save screens' states (the same code) |
| `card_confirm_msg47_with_list` | The question "save your play so far?" (text 0x47), with text 0x48's warning below it when offline |

### [own4_f2.c](own4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_cockpit_pictures` | Loads the cockpit pictures (the on-screen status pictures) from data\rom\scene\pit_tex\cockpit.tex as pictures 0x2600 to 0x2603, then, unless it is cached ... |
| `load_init_tex_pictures` | Loads the pictures of the init.tex bundle into the resource cache: at most four, the last one under the id 0xA. Runs when the front end's transition screen is ... |
| `load_demo_common_pictures` | The same bundle read for the ids 1 up: each picture's cache entry is stored in the array given |
| `Profile_DecodeInPlace` | Decodes a profile container in place: each halfword after the 16-byte header is xored with a running key (the key starts at the halfword at 2 and steps by x \* ... |
| `update_flagged_player_objects` | Once the game is idle, updates each player object that is flagged and clears its flag |
| `update_following_room_sound` | Keeps a bank 2 sound on its source: starts it at the source's position (or with none, and stops following), then every 5 frames (6 times a second) sets its ... |
| `request_bank0_event_sound` | Asks for a sound effect from bank 0: 0x50 or 0x51 in three of the game's modes, else 0 or 1, plus 2 when the player's first counter is under 40 percent of the ... |
| `load_npc_motion_table_if_allowed` | Loads the motion table of the character with this id (one of the ids listed in D_00247710, ended by -1) into the roster grid, from the file named after the id ... |
| `count_text_cells` | Counts the cells a text takes on screen: a two-byte (Japanese) letter counts 2, a line break none, the two three-letter tags &lt;p> and &lt;c> (the strings at ... |
| `count_text_cells_by_encoding` | Counts the cells (letter places) a text takes on screen, for the text's encoding |
| `RoomSounds_EndAndClearF2` | File 2's RoomSounds_EndAndClear, for leaving the room: each of the four active slots whose sound does not loop plays its end sound (the next sound, id + 1) at ... |
| `encode_profile_container` | Encodes a profile container in place (the decoder is Profile_DecodeInPlace): 16 random bytes, the header halfwords, then each halfword of the rest is added to ... |
| `start_object_stream` | Starts the sound stream with this id (0 to 0xC7; a higher id plays 0) on channel ch + 1 for the object o, from the stream slot the object names (4 when its ... |
| `load_select_pictures` | Loads the pictures of the third picture bundle under the ids 0x4200 up and stores each one's cache entry in the array given |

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
| `func_001A0990` | Stores a value in a graphics state word |
| `func_001A8A90` | Returns 1 |
| `func_001AC0A0` | Returns 0 |
| `func_001AC0B0` | Empty function |
| `func_001AC0C0` | Empty function |
| `func_001AC0D0` | Empty function |
| `func_001AC0E0` | Empty function |
| `func_001AC0F0` | Empty function |
| `Sound_SendRequests` | Sends the queued sound commands to the driver (calls SdrSendReq) |
| `func_001AC9C0` | Calls SoundBank_ServiceQueueF2 and returns its result |
| `func_001AEDF0` | Clears byte 0xD of the options |
| `func_001AF180` | Empty function |
| `func_001B0420` | Returns byte 0xB of the options |
| `func_001B3450` | Empty function |
| `func_001B3800` | Empty function |
| `func_001B3810` | Empty function |
| `func_001B3820` | Returns 0 |
| `func_001B7A80` | Empty function |
| `func_001B98E0` | Calls File 2's stop_stream_channel with the same arguments |
| `func_001BA950` | Empty function |
| `func_001BBD90` | Returns a boot state byte |
| `DataCheck_Reset` | Calls reset_data_check_state |
| `Boot_RunStep` | Runs one step of the boot sequence |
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
| `func_001CCB60` | Empty function |
| `func_001CCB70` | Empty function |
| `CngExitSession` | Empty function |
| `func_001D30E0` | Empty function |

Made by `tools/signs.py`.
