# Menus

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **menus**

**This folder:** The lobby's menus and options.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [afs_files.c](afs_files.c)

| Function | What it does |
|---|---|
| `Lobby_ClearFrameCallbacks` | Lobby_ClearFrameCallbacks: stops everything the lobby asked to be run every frame |
| `load_single_resource` | load_single_resource: loads one picture for the lobby from the disc (its file name is the text at D_005F80F0) and keeps it as picture number 0x4100, unless a ... |

### [boottask_f2.c](boottask_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `NetTask_WaitThenStartOnline` | NetTask_WaitThenStartOnline: the task that runs the network settings screens |
| `NetTask_ConnectAndRun` | NetTask_ConnectAndRun: the task that runs the online lobby |
| `BootTask_Connect` | BootTask_Connect: gets the lobby going after the network settings are chosen |
| `NetTask_Frame` | NetTask_Frame: one frame of the network settings screens: reads the USB keyboard, then runs the screens |

### [character_select_f1.c](character_select_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `init_sprite_layout` | Sets picture n's shown flag and where it starts: the eight marks hidden at one place, the eight carousel pictures at their slots; pictures 23 and 24 only get ... |
| `CharSelect_SetPortraits` | Takes each of the eight pictures' texture place (u, v) from the characters in rotated order (starting two before the first slot), up to the first empty one, ... |
| `init_char_carousel` | Starts the carousel's slide by one slot: each room's old and new x (D_005ED2C0) and its speed for 8 frames; the one going round the end also crosses its own ... |
| `advance_char_carousel` | One frame of the carousel's slide: moves each room by its speed times the sine of its swing, wrapping the end one round the screen, and stops each at its new ... |
| `restore_char_carousel` | Restores the carousel of eight characters: puts them in order from the saved first one and sets each one's x position from a table |
| `TitlePictures_Glow` | Pictures 0x17 and 0x18 glow in a sine: up to full, held for 16 frames, down to nothing, and again |
| `CharSelect_HideGlow` | Stops the glow of the two arrows and the eight marks and hides them (the lobby's Title_HideArrowsAndHighlights) |
| `CharSelect_RunChoice` | The character screen's choosing step: left and right turn the carousel, up and down pick a costume, cancel goes back and confirm (or 9000 frames without a ... |
| `CharSelect_Draw` | Draws the character screen: the pictures (the chosen character's lit, the others grey), the chosen character's five lines of text with a shadow, the frame ... |

### [cng01.c](cng01.c)

| Function | What it does |
|---|---|
| `request_modal_close_by_id_or_all_marker` | request_modal_close_by_id_or_all_marker: asks for a message box to be closed |

### [config_name_entry.c](config_name_entry.c)

| Function | What it does |
|---|---|
| `ConfigName_RunEditor` | Runs the name editor for one configuration: builds its page, shows the keyboard, stores the accepted name after censoring it, and returns 1 two frames later |
| `ConfigName_ConfirmOrRename` | Asks to confirm a configuration (yes or back), then opens its name editor when it can be renamed |
| `ConfigName_NameNew` | Names a new configuration from scratch: name it, choose to keep or retype it, and on cancel ask what to do with the ones already saved |

### [connection_text_f1.c](connection_text_f1.c)

**File 1 only.**

### [connection_text_f2.c](connection_text_f2.c)

**File 2 only.**

### [countdown_and_sprites.c](countdown_and_sprites.c)

| Function | What it does |
|---|---|
| `Net_DrawCountdown` | Draws the countdown (seconds left, two digits at most) centred on the lower screen |
| `SaveNetFile_ForLobby` | Saves the network settings (CNFile) to the memory card from the lobby, one step a frame, with the lobby's own message boxes; returns 1 once saved, -1 when the ... |
| `SaveNetFileBr` | Saves the network settings (CNFile) to the memory card from the web browser, one step a frame, with the browser's message box; returns 1 once saved, -1 when ... |
| `emit_scaled_sprite` | A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's width, sent with the given packet header |
| `emit_scaled_sprite_with_depth` | Draws a scaled browser sprite at the depth the caller gives, with the browser's own sprite settings |
| `Browser_EmitSolidRect` | Draws a scaled browser rectangle in one colour at the depth the caller gives (0 is the far plane, negative wraps to the near end) |
| `Prim_Tri` | Draws a flat triangle at the far plane (zMax), x scaled to the screen's width; always 1 |
| `Sprite_DrawScaledAlt` | The same rectangle with the second packet header; only File 1 has this copy |

### [end_of_netwk_short.c](end_of_netwk_short.c)

| Function | What it does |
|---|---|
| `QuickEntry_Enter` | Step 2 of the quick entry (screen 13): sends our short record, enters the chosen room (up to 0x708 frames for the answer in unk979), asks for ... |
| `QuickEntry_MakeRoom` | The quick entry's own room, File 2's order: makes a room on the floor, reads the floor's room rules and copies them to the found rooms, sends our short record ... |
| `show_notice_then_return_to_menu` | Shows the notice step by step: closes the keyboard and opens the notice text, waits 8 frames, then up to 0x708 frames or a button press, then closes it and ... |
| `MatchStart_Run` | The match-start steps (unk10): fades out, asks the server, plays the floor's music, brings the other players' avatars into the room ... |
| `init_auto_frontend_mode13` | Restarts the front end on screen 13 at its first step, clearing its step counters, the background, the lobby area and floor and the plaza list |
| `enter_auto_frontend_mode13` | Moves the front end to screen 13 at step 1 (the lobby area stays), clearing the step counters, the floor and the plaza list |
| `init_auto_room_exit` | Sets up the room exit: clears the background and the busy flag, closes the keyboard and marks state 2; with reopen it also sets two more flags |
| `LobbyEntry_OnResult` | Answer to the lobby request awaited as 5: on success enters the automatic front-end mode 13; otherwise closes the modal box 0x4C and resets to front-end mode 11 |
| `PlazaList_OnResult` | As consume_room_browse_results, for the plaza list shown with a wait: done or failed, it goes on to the next screen step (gNetFrontStep2) with D_0062EBA0[0] at ... |
| `PlazaListShort_OnResult` | The answer to the short plaza-list request: on success fills PlazaInfo (each plaza's number, name and status, fewer fields than PlazaList_OnResult reads) and ... |
| `on_user_mini_data_answer` | Answer to the player's mini-data upload: once it ends with success or -1, clears the awaited request and moves the lobby screen on one step |
| `on_room_entry_answer` | Answer to the room-entry request: on success moves the lobby screen on one step; otherwise fetches the server's message, restarts step 4 and goes to step 5 to ... |
| `RoomLeave_OnResult` | Answer to the lobby request awaited as 0x13 (File 1) or 0x14 (File 2): on success restarts step 4 and goes to step 7; otherwise returns to screen mode 4 |
| `func_005D3010` | Answer to the lobby request awaited as 9 (File 1) or 10 (File 2): on success marks it done and moves one step on; on -1 fetches the server's message and goes ... |
| `RoomRules_OnResult` | Answer to the lobby request awaited as 0xA (File 1) or 0xB (File 2): on success moves one step on; on -1 goes back to step 1 of the second step counter with a ... |
| `func_005D3170` | Answer to the lobby request awaited as 0xB: clears it and moves the lobby screen on one step |
| `func_005D31C0` | Answer to the lobby request awaited as 0xD: clears it and moves the lobby screen on one step |
| `RoomMembers_TakeAllRooms` | Answer to the room-member request: clears the member buffer and, on success, reads the member list of each of the four rooms |
| `RoomMembers_TakeAnswer` | Answer to the room-member request: on success reads who has joined the current floor's room into the plaza list; otherwise clears that floor's entry |
| `MatchEntry_TakeJoinAnswer` | Answer to the match-entry join request: on success reads the last received number and the joining user; otherwise clears both |
| `on_match_entry_answer` | Answer to the match-entry request: on success moves one step on; otherwise goes back to step 0 of the third counter and step 3 of the second |
| `func_005D3450` | Answer to the lobby request awaited as 0x18 (File 1) or 0x19 (File 2): on success restarts step 4 and moves one step on; otherwise returns to screen mode 4 |
| `UiElem_SetFromDef` | Sets element e up from picture d, shown, with no tint; kept as its starting place too (the netwk copy of the title screens' element set-up, without its fourth ... |
| `CharSelect_Init` | Sets up the character-select screen: the start sounds, font 6 and its text list, a black background, the boot information's four player slots cleared (one ... |
| `release_char_selection_assets` | Stops the three music streams, frees the character selection's textures and reloads the lobby font |
| `DemoWork_Setup` | Clears the 0x218-byte demo workspace, stores v in it, and loads the common demo textures when v is 0 |
| `StartFadeOut` | Moves to the next step, restarts the frame count and starts the area fade |
| `func_005D4A70` | A screen's steps: waits for its menu (unless skipped) to choose 5, plays out for 0x78 frames and returns 1 |
| `Lobby_DrawPicture` | Draws texture tex (when it is set) on the 2D sprite s: one textured rectangle on the screen |
| `DemoWork_StepPictures` | The opening pictures, a step a frame: sets the four pictures up, opens the frame, fades the flash out while it widens, lets the colours settle, waits 60 ... |
| `BsMcSetupIDPW` | Sets up the new account fields from the typed ones for the page chosen (loginSave); page 0x52 clears them all |
| `Account_SaveChanged` | Writes the changed account into the save file (at 0x960 and 0x96B), keeping the old fields to put back if the save (SaveNetFileBr) fails |
| `func_005D5B30` | Sets the dialog box kind to 4 and stores v in its value field |
| `FriendList_MergeFound` | For each pending contact row, checks whether the friend list already holds it and updates it; moves on one step (refilling the friend timers if any was found) |
| `FriendList_ScanPlayers` | Takes in the four players of the match: their comment into the friend list (counting the meeting), or, for a new one that MatchPlayer_Get allows, a row of the ... |
| `FriendList_SaveStep` | Waits for SaveNetFile_ForLobby and closes the window as it answered; 1 once done |
| `show_notice_one_second` | Shows modal message 0x7A, waits 60 frames, closes the modal (id 0x4C) and moves on to the next step |
| `LobbyList_TakeReply` | The lobby list's reply: asks for each lobby's status, name and explanation, or shows the server's message |
| `LobbyList_Step` | The lobby list screen: asks for the lobbies, waits, then enters the chosen one |
| `PlazaList_Request` | Opens the plaza list: clears the 30 entries, numbers them and asks the server for them |

### [end_of_netwk_small.c](end_of_netwk_small.c)

| Function | What it does |
|---|---|
| `do_nothing_a` | do_nothing_a: does nothing |
| `init_auto_frontend_mode12` | init_auto_frontend_mode12: sends the lobby to its screen 12, starting from that screen's first step, with the background reset |
| `do_nothing_b` | do_nothing_b: does nothing |
| `dispatch_contact_reconcile` | dispatch_contact_reconcile: brings the friend list up to date, one step at a time: 0 clear the screen, 1 look through the players met, 2 add the ones found to ... |
| `presence_list_reset` | presence_list_reset: the first step of bringing the friend list up to date: removes the old on-screen pieces, switches on the dark layer and fades the screen in |
| `leave_joined_room_after_fade` | leave_joined_room_after_fade: takes the player out of a lobby room |

### [error_html_tables_f1.c](error_html_tables_f1.c)

**File 1 only.**

### [error_html_tables_f2.c](error_html_tables_f2.c)

**File 2 only.**

### [front_end_menu_widgets_f1.c](front_end_menu_widgets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FrontMenu_NextState` | FrontMenu_NextState: moves the lobby's main menu on to its next state and builds the on-screen pieces of the screen that comes next |
| `func_005C0490` | func_005C0490: writes a caption (the text D_005FAB20) in 24-dot letters just above an on-screen piece |
| `func_005C0E70` | func_005C0E70: writes the same caption above a piece of the full ranking list, for a row with no record |
| `func_005C1060` | func_005C1060: hides an on-screen piece and writes two fixed captions (D_005FAB50 and D_005FAB60) at set places on the screen |
| `FrontEnd_GoToScreen10` | FrontEnd_GoToScreen10: sends the lobby to its screen 10, starting from that screen's first step |
| `Screen_MakeKindWidgets` | Screen_MakeKindWidgets: builds the on-screen pieces of one kind of lobby screen |

### [front_end_setup_f2.c](front_end_setup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Screen_GfxReset` | Resets the screen's graphics and turns the font back on |
| `Menu_State3Step` | Runs the connecting screen |
| `FrontEnd_ClearFlags` | Clears the online front end's two state flags |
| `FrontEnd_Setup` | Sets the online front end up from scratch: clears its work, sets up sound, palette, avatars and overlay callbacks, and installs draw_overlay_pool_and_avatars ... |
| `FrontEnd_Restart` | Sets the online front end up again without reloading the lobby connection's data |
| `FrontEnd_LoadAssets` | Loads the front end's picture, font and conversion dictionary, a step a frame |
| `Lobby_RunFrontEnd` | Runs one frame of the lobby front end |
| `FrontEnd_OpenGameStart` | Frees the lobby's pictures and effects and goes to the game start screen |
| `read_boot_state_byte` | Returns the low byte of the main program's boot state |
| `SoftkeyTextureSet` | SoftkeyTextureSet: soft key texture set |
| `SetBlendingMode` | SetBlendingMode: set blending mode |
| `draw_two_overlay_chains` | Updates and draws the two overlay chains |
| `get_boot_state` | Returns the main program's boot state |
| `Lobby_ClearFrameCallbacksF2` | Clears the frame callbacks (clear_frame_callbacks): File 2's Lobby_ClearFrameCallbacks |
| `LobbyPage_RequestReload` | Goes to the screen that reloads the lobby page, at its first step |
| `ImageHeap_Init` | Initializes the image heap |
| `gs_free_texture_handle` | Frees a texture: both its halves when it has two |

### [front_subscreen_f1.c](front_subscreen_f1.c)

**File 1 only.**

### [frontend_text_tables_f1.c](frontend_text_tables_f1.c)

**File 1 only.**

### [frontend_text_tables_f2.c](frontend_text_tables_f2.c)

**File 2 only.**

### [item_label.c](item_label.c)

| Function | What it does |
|---|---|
| `lookup_item_label` | lookup_item_label: finds the name of an item, for the lobby's screens |

### [lobby_caption_tables_f1.c](lobby_caption_tables_f1.c)

**File 1 only.**

### [lobby_caption_tables_f2.c](lobby_caption_tables_f2.c)

**File 2 only.**

### [lobby_const_tables_f1.c](lobby_const_tables_f1.c)

**File 1 only.**

### [lobby_const_tables_f2.c](lobby_const_tables_f2.c)

**File 2 only.**

### [lobby_lights_and_grid_f1.c](lobby_lights_and_grid_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00549C10` | The same code as evaluate_cosine_radial_light_weight, other symbols |
| `LobbyLights_PickTwo` | The two strongest of the lobby's eight lights at p become the renderer's second and third lights (commands 0x5B and 0x5C), each colour scaled to its strength ... |
| `AvatarGrid_SlideStep` | Where an avatar that wants to step from prev to want ends up on the fifty-unit grid g: want itself when the step is clear, else the step is walked cell edge by ... |

### [lobby_music_f2.c](lobby_music_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_PlayMusic` | Lobby_PlayMusic: starts the online lobby's background music (tune 10, on music channel 0) |

### [lobby_param_tables_f1.c](lobby_param_tables_f1.c)

**File 1 only.**

### [lobby_param_tables_f2.c](lobby_param_tables_f2.c)

**File 2 only.**

### [lobby_ptr_tables_f1.c](lobby_ptr_tables_f1.c)

**File 1 only.**

### [lobby_ptr_tables_f2.c](lobby_ptr_tables_f2.c)

**File 2 only.**

### [lobby_table_data_f1.c](lobby_table_data_f1.c)

**File 1 only.**

### [lobby_table_data_f2.c](lobby_table_data_f2.c)

**File 2 only.**

### [menu_cursor_f2.c](menu_cursor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00546CA0` | Widget task: the cursor beside the chosen row; widget 0 scrolls it |
| `Widget_CbRowHighlight` | Widget task: a row's highlight, bright while it is the chosen row |
| `Widget_AlphaFadeOut` | Once the row is left, fades the highlight out over 16 frames |
| `Widget_AlphaFadeIn` | Once the row is chosen, fades the highlight in over 16 frames |
| `Backdrop_Scroll` | Widget task: the backdrop, scrolled up one line every frame |
| `Menu_SetUpBackdropWidgets` | Sets up File 2's two backdrop widgets at D_006357F0 |
| `Widget_ScrollTexture` | Widget task: scrolls its texture by D_0024A630 for its row each frame, back to 0 past 0x200 |

### [menu_input_f2.c](menu_input_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `test_requested_held_menu_input_mask` | test_requested_held_menu_input_mask: says whether a menu button is being held, on the controller or on a USB keyboard |

### [menu_page_lines.c](menu_page_lines.c)

| Function | What it does |
|---|---|
| `draw_menu_page_lines` | draw_menu_page_lines: writes the fixed lines of text on one of the online menu's 13 pages |

### [menu_screens_f2.c](menu_screens_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005AF620` | Builds the menu screen from D_005E8520 with its cursor (rows 0xE or 0xD when unk976) |
| `func_005AF780` | Builds the menu screen from D_005E8610 with its cursor (rows 0x1E or 0x1D when unk976) |
| `func_005B00C0` | Builds the menu screen from D_005E8760, with the cursor at the first row |
| `RoomDetail_DrawText` | The room detail page's text: the page title with the room's number, the heading, the two name lines with the names beside them, the entry line with the ... |
| `FrontMenu_FirstStep` | Starts a list screen: sets its list widget up and makes the widgets of its first list |
| `MenuScreen_Open` | Goes to screen 10, at its first step |

### [menu_sounds.c](menu_sounds.c)

| Function | What it does |
|---|---|
| `request_net_menu_sound_2a` | request_net_menu_sound_2a: plays menu sound 2, the "cursor moved" sound |
| `request_net_menu_sound_2b` | request_net_menu_sound_2b: plays menu sound 2, the "cursor moved" sound (the same as request_net_menu_sound_2a) |
| `request_net_menu_sound_0a` | request_net_menu_sound_0a: plays menu sound 0, the "chosen" sound |
| `request_network_menu_sound_event_three` | request_network_menu_sound_event_three: plays menu sound 3 |
| `request_network_menu_sound_event_one` | request_network_menu_sound_event_one: plays menu sound 1 |
| `eft26_e` | eft26_e: plays menu sound 0, the "chosen" sound (the same as request_net_menu_sound_0a) |
| `skip_net_frontend_audio_init` | skip_net_frontend_audio_init: does nothing |

### [message_boxes.c](message_boxes.c)

| Function | What it does |
|---|---|
| `create_predefined_modal_text_callback` | create_predefined_modal_text_callback: puts up one of the lobby's ready-made message boxes ("Connecting...", "The room is full" and so on) |

### [message_markup.c](message_markup.c)

| Function | What it does |
|---|---|
| `is_kanji_lead` | a lead byte of a two-byte Shift-JIS character |
| `copy_markup_tag` | Copies the text up to the next closing angle bracket into D_0064A9E0 and steps past the bracket; with no bracket within 0x19 bytes or at a two-byte character ... |
| `apply_markup_tag` | Finds which tag the text in D_0064A9E0 is and records it in run: its flag bit and its colour, size or line count |

### [message_tags_f2.c](message_tags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Message_StripTags` | Message_StripTags: copies a lobby message, leaving out the tags that only change how it looks |
| `Message_ReadTag` | Message_ReadTag: copies one tag, from its "&lt;" up to and including its ">", into the tag store (gMessageTag) |

### [netwk_textures_f2.c](netwk_textures_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `NetScreens_LoadTextures` | NetScreens_LoadTextures: loads the pictures the online screens are drawn from |

### [obj_pools.c](obj_pools.c)

| Function | What it does |
|---|---|
| `Lobby_RunTaskFrame` | Lobby_RunTaskFrame: one frame of the online lobby |

### [online_front_end_short.c](online_front_end_short.c)

| Function | What it does |
|---|---|
| `Lobby_LoadFontAndDictionary` | Loads what the lobby needs: the font, its textures and the dictionary for the soft keyboard (File 2 loads an image in place of the font) |
| `FrontEnd_FirstScreen` | The front end's first screen: loads the font, then the dictionary for the soft keyboard, and goes on to screen 1 with its countdown set |
| `Lobby_RunFrame` | The lobby's frame: takes the pad words, then runs the screen gLobbyScreen names (0 to 9) |
| `FrontEnd_LeaveToScreen5` | Releases the scene and the widgets and goes to screen 5 |
| `mark_mode_five_session_notice_state_one` | Sets gNetFrontVars.failState while the front end is in screen 5 of its work |
| `progress_gauge_advance` | Moves the progress bar on by its step, up to 100 |
| `Download_TakeList` | The download list's reply: keeps its rows and the file they describe |

### [online_front_end_small.c](online_front_end_small.c)

| Function | What it does |
|---|---|
| `LobbyRecord_Clear` | Wipes the lobby's small record of the player and sets its counter back to 0 |
| `enter_lobby_screen_mode_4` | Switches the lobby to its screen number 4, starting at that screen's first step |
| `LobbyServer_ConnectStep` | Connects to the lobby server (the computer on the internet that lists the players and rooms), a little each frame |
| `FrontEnd_Reset` | Puts the whole online front end back to its starting state |
| `FrontEnd_RunFrameTask` | Runs the online front end for one frame (it only calls FrontEnd_RunFrame) |
| `FrontEnd_RunFrame` | FrontEnd_RunFrame: one frame of the online front end |
| `reset_screen_object_and_close_keyboard` | Marks a screen's note block as "start again" (first byte 1, its step and sub-step 0) and closes the on-screen keyboard |
| `FrontEnd_RunFirstStepTask` | Runs the front end's first screen for one frame (it only calls FrontEnd_RunFirstStep) |
| `TopMenu_RunStepTask` | Runs the top menu for one frame (it only calls TopMenu_RunStep) |
| `FrontEnd_RunFirstStep` | Runs the front end's first screen for one frame |
| `PlazaList_RunTask` | Fetches the list of plazas (the lobby's meeting places) from the server and walks the player into one |
| `PlazaList_OnAnswer` | The server's answer to "send the list of plazas". The network code calls it when the answer comes |
| `FrontEnd_TakeStartAnswer` | The server's answer to "let me into this plaza". The network code calls it when the answer comes |
| `Screen_ObjInitKind7` | Sets a screen's note block to screen number 7 (the personal data screen) at its first step |
| `return_to_front_end_mode_11` | Sends the front end back to its screen 11 (it only calls reset_to_frontend_mode_11) |
| `PersonalData_Run` | The personal data screen: the player edits their own details on a page shown by the built-in web browser, and the game sends them to the server if they changed |
| `FrontEnd_OnAnswerStep8` | The server's answer to "save my personal data". The network code calls it |
| `LobbyPage_RunBrowserStep` | Runs a web page inside a lobby screen, one frame at a time, by a step number of its own (byte 0x963 of the work in File 1, 0x98B in File 2) |
| `LobbyPage_BrowserBegin` | Step 0 of a lobby web page: moves on to step 1 and sets three notes (the page is not leaving; two flag bytes of the work) |
| `LobbyPage_BrowserPrepare` | Step 1 of a lobby web page: takes the small jobs off the screen, ends the film, stops the music and moves on |
| `start_browser_from_front_end` | Step 2 of a lobby web page: gives the web browser its memory, starts it and fades the picture in |
| `wait_for_fade_then_advance` | Step 3 of a lobby web page: waits until the fade has finished, then moves on |
| `LobbyPage_RunBrowserFrame` | Step 4 of a lobby web page: runs the web browser for one frame |
| `advance_screen_step` | Step 5 of a lobby web page: only moves on to the next step |
| `func_00541210` | Step 6, the last, of a lobby web page: sets the page's step back to 0, flips two flag bytes back, and loads the lobby's dictionary (the word list the chat's ... |
| `TopMenu_RunStep` | Runs the top menu of the online front end for one frame, by its step (byte 0xE of the work) |
| `TopMenu_Begin` | Step 0 of the top menu: goes to step 1 (the menu), or straight to step 7 when byte 0x439 of the work is set, and puts the two sub-steps to 0 |
| `TopMenu_Run` | The top menu of the online front end: four lines to choose from |
| `TopMenu_FadeToCharSelect` | Step 2 of the top menu: fades the picture and music out, waits 0x10 (16) frames, then stops the music and the film, clears the small jobs on screen and goes to ... |
| `CharSelect_RunTask` | Step 3 of the top menu: the player picks a character and a scenario for the game they will set up |
| `CharList_RunTask` | Step 6 of the top menu: the player picks one of up to eight saved entries from a list (the entries resolve_current_selection_entry finds), and the game goes on ... |
| `RoomSettings_AskReturn` | Step 7 of the top menu: asks the player a yes/no question (message -0x61) about going back to the room they had set up |
| `FrontEnd_RunSubMenu` | Runs the top menu's four lines for one frame |
| `Menu_RunFourLines` | A menu of four lines: moves the cursor up and down and takes the line the player confirms |
| `FourLine_BuildWidgets` | Builds the pictures of the four-line menu: for each line a mark and two blinking marks, then the frame around them |
| `TopMenu_DrawEntries` | Draws the words of the top menu's four lines, each centred, with the line under the cursor in the highlight colour (0xF) and the others in the plain colour (0) |
| `BlinkMark_Update` | Runs one of the moving marks beside a menu line, every frame |
| `SubMenu_BuildWidgets` | Builds the pictures of the character list's menu from a table (D_005D60F0), each tied to the menu's notes at 0x8D0 of the work, then a second set of pictures ... |
| `func_00542270` | Draws the text of one saved entry in the character list: its profile's name (or a blank when the entry is empty), a count of at most 99 when it is not 0, and a ... |
| `AdminMessage_Check` | Shows a message from the server's staff ("administrator") when one is waiting, ahead of whatever screen the player is on |
| `OverlayDialog_Countdown` | Stage 0 of the staff message: puts the message box up, waits until it is fully open, then keeps it up for 0x12C (300) frames with the seconds left drawn on ... |
| `AdminMessage_Show` | Stage 1 of the staff message: draws a "press the button" prompt until the player confirms, then closes the box and, 6 frames later, tells the server the ... |
| `LobbyWork_ClearFlags` | Stage 2 of the staff message: clears its five notes in the work, so no message is waiting any more |
| `NetFront_ResetBackground` | Clears the front end's notes of what the server asked for in the background (a game starting, a member notice, being moved out of a plaza, lobby or room) and ... |
| `FrontEnd_HandleRequests` | Acts on something the server asked for in the background while the player was on a screen |
| `FrontEnd_WaitTimers` | Watches the clocks that can end an online session: the server's silence timer, the time limit, a lost connection, and a server order to leave |
| `LobbyTimers_CountDown` | Counts two slow lobby clocks |
| `draw_lobby_text` | Draws a line of lobby text at a place on screen |
| `Lobby_DrawTextAlignedPlain` | Draws a line of lobby text at x, y on one of three layers (align 0 the furthest back, 1, 2 in front) |
| `ui_draw_set_color` | Chooses the colour of the lobby text drawn next |
| `ui_draw_set_size` | Chooses the size of the lobby text drawn next |
| `fade_screen_in` | Starts fading the picture in |
| `fade_screen_out` | Starts fading the picture out |
| `is_fade_idle` | Says whether the fades have finished |
| `FrontEnd_ClearFade` | Clears the fade's notes, so no fade is running or left on screen |
| `copy_temp_friends_to_cnfile` | Copies the spare copy of the friend list (0x960 bytes) into the block that is saved to the memory card |
| `restore_friends_from_temp` | Puts the spare copy of the friend list back as the friend list in use, undoing changes made since the copy |
| `FriendData_CopyToTemp` | Keeps a spare copy of the friend list, so it can be put back later |
| `FriendBuffer_Clear` | Wipes the 0x5A0-byte block the friend screens work in |
| `add_name_to_first_free_slot` | Writes a name into the first empty place of a table of 30 names |
| `TwoStateWidget_PickPicture` | Chooses the picture of the two-way choice on screen 15, every frame: picture 0x1E while the choice's cursor is on the first answer, 0x1F on the second |
| `TwoStateScreen_Run` | Screen 15 of the front end: a page of text with a two-way choice the player must make before going on (which of the two ways into the lobby to use) |
| `SubMenu_RunTwoState` | Runs the two-way choice for one frame: left and right move its cursor between the two answers, confirm takes the answer |
| `SoftkeyTextureSet` | SoftkeyTextureSet: soft key texture set |
| `SetBlendingMode` | SetBlendingMode: set blending mode |
| `Lb_eat_to_eat` | Keeps the lobby's system menu shut for 4 frames, so the button press that closed the keyboard does not open it too (it "eats" the press; Capcom's name, from ... |
| `read_profile_signed_mode_byte` | Returns the mode number kept in the player's saved profile (it only calls read_profile_blob_signed_mode_byte) |
| `cursor_nav_byte` | Moves a menu's cursor one place when the player presses a direction, with the cursor sound |
| `cursor_nav_short` | The same as cursor_nav_byte for a cursor kept in a bigger number (16 bits), for lists longer than 127 lines |
| `Cursor_NavRepeat` | The same as cursor_nav_byte, but a held direction keeps moving the cursor: after a first press it waits 0x14 (20) frames, then steps once every 10 |
| `Cursor_NavRepeatKeyboard` | The same as Cursor_NavRepeat (a cursor that keeps moving while a direction is held), with the Tab key of a USB keyboard added: Tab moves forward and Shift with ... |
| `Menu_MoveListCursor` | Moves the cursor of a long list that scrolls, when the player presses or holds up or down |
| `input_confirm_pressed` | Says whether the player confirmed this frame |
| `input_cancel_pressed` | Says whether the player cancelled this frame |
| `input_pressed` | Says whether one of the asked-for buttons was pressed this frame, on the controller or as its key on a USB keyboard |
| `test_requested_held_menu_input_mask` | Says whether any of the asked-for buttons is held down right now |
| `is_typing_key_pressed` | Says whether the player typed something that should go into a text box: the controller's button 0x200, or a keyboard key that makes a character |
| `clear_lobby_avatar_slots` | Empties the lobby's eight character places (the "avatars": the little figures that stand for players) and numbers each place 0 to 7 |
| `activate_lobby_avatar_slot` | Puts a player's character into the lobby |
| `init_lobby_avatar` | Sets a lobby character's record up from nothing: its place and player number, full size (scale 1), its starting spot on the lobby floor, a fresh position ... |
| `clear_lobby_avatar` | Takes a lobby character (an "avatar": the little figure that stands for a player) off the floor: wipes the record of the avatar whose player number is kind, ... |
| `update_lobby_avatars` | Runs the lobby's characters for one frame: up to eight little figures, one for each player in the lobby, walking about its floor |
| `publish_avatar_scale_and_root` | Gives a lobby character's size and position to its 3D model, so it is drawn at the right place and scale |
| `dispatch_avatar_init_or_action` | Runs one lobby character for a frame by its mode (byte 8): mode 0 sets it up standing still; mode 1 remembers where it was and runs its action (stand, walk, ... |
| `init_avatar_idle` | Sets a lobby character up standing still, over two frames |
| `dispatch_avatar_action` | Runs a lobby character's action for a frame (only one kind exists, kind 0) |
| `dispatch_eight_lobby_avatar_action_modes` | Runs the action a lobby character is doing (byte 0x54F): 0 standing; 1 and 2 walking forward and back; 3 turning; 4 a quick half turn; 5 moving after a turn; 6 ... |
| `run_avatar_idle_action` | A lobby character standing still: the player's buttons can start, in this order, looking at something nearby, a quick half turn, a walk, or a turn |
| `run_avatar_walk_action` | A lobby character walking: looking at something, a half turn or a change of walk come first |
| `run_avatar_turn_action` | A lobby character turning on the spot: looking at something, a half turn or a walk can start; when left and right (mask 0xC) are let go it stands still |
| `run_avatar_half_turn` | A lobby character's quick half turn: when the animation it was playing ends, face the other way (0x8000 is half a circle) and play the turn animation (0x86); ... |
| `run_avatar_direction_action` | A lobby character's action 5: a walk can start from it; when every direction is let go (mask 0xF000F) it stands still; left and right steer |
| `select_avatar_walk_action` | Starts a lobby character walking when forward (bit 1; action 1) or back (bit 2; action 2) is asked for |
| `select_avatar_turn_action` | Starts a lobby character turning on the spot (action 3) when left or right (mask 0xC) is held |
| `select_avatar_half_turn` | Starts a lobby character's quick half turn (action 4) when back (bit 2) is pressed while the run button (bit 0x10) is held |
| `select_avatar_interaction` | Starts a lobby character looking at something (action 6) when the confirm button (bit 0x20) is held and one of the lobby's points of interest is near |
| `find_nearby_interaction_trigger` | Looks for a point of interest in the lobby close to a character: goes down the lobby area's list (it ends at a number below 0) and takes the first whose centre ... |
| `distance_between_points_ignoring_y` | Measures how far apart two points are along the floor, leaving height out |
| `rotate_avatar_heading` | Turns a lobby character a little this frame: right (bit 8) takes 0x222 off its heading and left (bit 4) adds it (0x10000 is a full circle, so about 3 degrees) |
| `change_avatar_anim_default` | Changes a lobby character's animation to mot, eased in over 15 frames, unless it is already playing it |
| `change_avatar_anim` | Changes a lobby character's animation to mot unless it is already playing it |
| `update_avatar_anim_and_motion` | Moves a lobby character's animation on one frame and moves the character with it: plays the footstep sounds due, advances the animation, then shifts the ... |
| `Avatar_RunMotionEvents` | Plays a lobby character's footstep sounds at the right moments of its walking animations |
| `latch_anim_target_frame_cross` | Sets a note in a lobby character (byte 0xB9B) on the frame its animation passes frame a: the animation's key moment has come |
| `apply_root_motion_to_position` | Moves a lobby character by the distance its animation walked this frame |
| `commit_avatar_displacement` | Finishes a lobby character's move for the frame: works out which way it faces (unkA8), adds any pushes it was given (one in its own directions, one in the ... |
| `blend_actor_motion_track` | Eases a character from its old animation into a new one, one frame at a time (a "blend"), on one layer (an animation can run on parts of the body separately; ... |
| `consume_model_root_translation_delta` | Takes the distance the animation moved the body's central point since last frame, keeps it as this frame's travel for the character, and sets the animation's ... |
| `copy_track_node_transforms` | Keeps a copy of the pose of every bone on one layer, so that a blend into a new animation has the old pose to start from |
| `Avatar_StartMotionTrack` | Starts an animation on one layer of a lobby character |
| `advance_anim_track_frame` | Moves one layer's animation on by speed frames and says whether it reached its end |
| `Value` | Returns x unchanged |
| `advance_avatar_anim_track` | Moves one layer of a lobby character's animation on, poses the model, and on layer 0 collects the distance the body travelled, including across the moment a ... |
| `advance_avatar_tracks` | Moves all of a lobby character's animation layers on by speed frames: the extra layers first, the main one (layer 0, which also moves the body) last |
| `set_animation_layer_flags` | Marks every animation layer of a lobby character as "just changed" (two bytes in each layer's 0x20-byte record), so the drawing code poses them afresh |
| `animation_event_crosses_frame` | Says whether an animation passes a given frame during this step, so a sound or event tied to that frame happens exactly once, also across the moment a looping ... |
| `play_random_sound_at_frame` | Plays one of a lobby character's footstep sounds, picked at random, on the frame its walking animation (layer 1) passes frame n |
| `play_actor_sound_unless_dialog` | Plays sound a0 at a lobby character's place, except while the lobby's message window is opening or closing (gLobbyDialogGrow 1 or 3) |
| `func_005469A0` | Works out the direction from point a to point b along the floor, as a heading angle (0x10000 is a full circle) |
| `request_avatar_hold` | Asks the "hold" job (the small job create_avatar_hold_task made) to act, passing it the value a |
| `create_avatar_hold_task` | Makes the small job that runs the lobby characters' "hold" action every frame (Avatar_HoldAction), once: nothing happens when it already exists |
| `run_popup_item_if_chosen` | Runs the item the player chose in the lobby's pop-up menu, once the menu's cursor has noted a choice (byte 0x438 of the work) |
| `run_popup_menu_cursor` | Runs the lobby's pop-up menu (the small menu a button opens over any lobby screen): its cursor and the highlight that follows it |
| `clear_task_busy_flag` | Notes that the pop-up menu and its message boxes are closed (byte 0x42C of the work back to 0) |
| `select_popup_menu_items` | Gives the pop-up menu's list of items for the lobby screen the player is on |
| `MessageBox_Run` | A message box opened from the pop-up menu: shows a message, waits 0x10 (16) frames, then waits for the cancel button or button 0x8000 with a "press the button" ... |
| `msgbox_task_yesno` | A yes/no question opened from the pop-up menu (message 0x21): "leave?". The cursor starts on the second answer, No |
| `clear_overlay_callback_pool` | Takes every small job (overlay callback: a cursor, a window, a picture that runs and draws itself each frame) off the screen at once, and resets the notes that ... |
| `allocate_first_free_overlay_callback` | Finds a free place in the pool of 64 small jobs and marks it used |
| `release_overlay_callback_record` | Ends one small job: wipes its record, so its place in the pool is free again |
| `invoke_overlay_callbacks` | Runs every small job in the pool for this frame: each job in use that has a function gets its function called |
| `draw_overlay_pool_and_avatars` | Draws everything the lobby screens have put up this frame: the small jobs' pictures in layers, the dark layer, and the on-screen keyboard on top |
| `draw_overlay_rectangles` | Draws the entries of an overlay's list as textured sprites or solid rectangles |
| `draw_black_overlay_chain` | Draws the black boxes of the list D_005DA054 |
| `submit_visible_lobby_avatars` | Sets the render state, then draws each of the eight lobby avatars that is active and visible, unless D_0062E67A is set |
| `Lobby_DrawAvatarModel` | Draws a lobby avatar's model with its skin matrices (kept in the lobby work area at +0x12A40): each part that has a packet group and is shown, with its ... |
| `load_lobby_dictionary_into_workspace` | Reads the lobby dictionary's image file into the workspace (File 1: +0x47640, File 2: +0x32100) |
| `select_lobby_song` | Selects lobby song i: keeps its table entry (D_005DB040) in the work at +0x8C8 and loads sound bank i |
| `load_lobby_scene_files` | Loads the lobby room's files: the room texture key, the grid header and bitmap and the lights, each named by the room's number |
| `init_lobby_avatar_workspace` | Sets up the lobby's avatar workspace: the model part arena, packet groups, memory handles, motion stores and the default camera |
| `LobbyAvatars_ReleaseMotions` | Releases the motion records of the 8 lobby avatars and compacts the memory |
| `load_avatar_model_resources` | Sets up the model slot of a lobby character (w[3] the slot, w[0xB98] the kind) and starts loading it |
| `load_mp80_motion_table` | Loads the avatar's motion file for its character and, if that worked, replaces the avatar slot's motion record with it |
| `LobbyCamera_LoadSpot` | Copies the lobby camera spot's position, target and four more camera values into the camera globals |
| `update_camera` | Each frame: with debug display 0x2B on, lets the debug camera move and prints the camera's values on lines 0x30 to 0x33; otherwise sends the camera to the ... |
| `populate_lobby_keyboard_snapshot_adapter` | Reads the current USB keyboard key state into the lobby's keyboard snapshot |
| `start_music_if_idle` | Starts archive member a0 on stream channel 0 when that channel's status is 0 or 5 |
| `stop_music` | Stops stream channel 0 |
| `create_overlay_draw_item_26` | Adds an overlay callback record of kind 38 and switches it on |
| `NodePool_Take` | Takes the first unused of the eight pool nodes, marks it used and returns it; returns null when all eight are in use |
| `NodePool_AddRecord` | Takes a node from the pool and fills it with the 0x34-byte record src and two bytes a and b; returns null when the pool is full |
| `xz_to_grid_coords` | Turns a world position (x and z) into a cell of the 50-unit scene grid g; stores the cell and returns 1 when it lies inside the grid |
| `load_scene_grid_header_and_fixed_bitmap` | Reads the image file `name` into work memory and copies its header and 0x480 bytes of grid data into `dst` |
| `run_startup_step` | Runs the start-up step that byte 0xE of o selects (identity request, notice, configuration choice, timed message, connection mode and the later steps up to 9) |
| `LobbyLogin_RunStep` | The start-up's login step: registers the lobby server's notice handlers and the first data the login sends (the game's version and the network device's state), ... |
| `show_three_line_notice` | Shows a three-line notice until the confirm button is pressed, then hands back to the caller by setting its mode to 2 and restarting |
| `test_notice_priority` | Whether a notice of the given level (0 to 4) may be shown for the account state in gLobbyEntryKind (0 to 3): level 0 always, level 4 for every state, the ... |
| `LoginWarning_RunStep` | The start-up's login warning step: shows the server's warning message when its level calls for it (after the seconds it asks to wait, until the confirm ... |
| `LobbyPatch_RunStep` | The start-up's patch step: reads the patch information, fades out, runs the network screens that apply the patch until they finish (or fail), then reports the ... |
| `AccountChoice_RunStep` | The start-up's account step: reads the accounts the login server returned (ids, handles and mini data) into the configuration list, lets the player choose one ... |
| `show_timed_message` | Shows a tagged text message for up to 300 frames with a fade; the confirm button (once under 240 frames are left) or the timer ends it and the screen fades out |
| `choose_connection_mode` | Leaves the lobby's connect screen: step 1 enters screen mode 0 the first time (unless there is one account only), else sends the widget on to state 6 |
| `TopInfo_StepNotice` | Steps the top information notice: asks the server for it, shows its message when this player's level says so, and waits for the confirm (circle) button |
| `LoginFinish_RunStep` | The start-up's last login step: sends this save's mini data, downloads the file list, asks for the personal records of the profiles that have one, then (for a ... |
| `dispatch_config_selection_modes` | Runs the step of the configuration chooser: 0 sets it up, 1 chooses, 2 confirms a named configuration, 3 a default one; -1 for any other step |
| `init_config_chooser` | Step 0 of the configuration chooser: with step[4] set, or no configuration saved (gLoginUsers), it goes straight on to naming a new one (step 3); otherwise it ... |
| `choose_config_and_route` | Step 1 of the configuration chooser: moves the cursor over the three configurations; on confirm it copies the chosen one's name into D_0062E124 and, two frames ... |
| `show_notice_then_finish` | Shows an error notice for 60 frames, closes the modal with id 0x4C, waits 60 more frames, then returns 1 |
| `run_confirm_choice_box` | A box of count buttons over the front end (cursor unk43C): circle confirms (unk43F), cross by kind: 0 closes the box at once, 1 moves the cursor to the last ... |
| `create_overlay_layout_lists` | Creates the menu widgets of layout id from its two lists (D_005DE3F0 and D_005DE4C0), each placed by its position entry in D_005DE4F0, and clears the dialog's ... |
| `FrontEnd_OnAnswerSubStepOn` | Answer to the lobby request awaited as 0xC (File 1) or 0xD (File 2): when it ends with success or -1, clears it and moves the second step counter on one |
| `ServerMessage_BlockOnScreens` | Raises the server-message block flag (gServerMessageBlocked) on lobby screens 0xB and 0xD, or on screen 4 when byte 3 of the server record is set |
| `flag_server_notice_1` | The answer to a request: sets gServerNoticeFlag to 1 and reads the server's message |
| `Chat_FetchMessage` | Fetches one chat message from the lobby server and adds it to the chat log |
| `capture_session_text_notice` | Clears the notice record, reads the session's received text message into it and marks it set |
| `mark_mode5_notice_state2` | In lobby mode 5, fetches the server's message and sets the notice state to 2 |
| `flag_server_notice_2` | The answer to a request: sets gServerNoticeFlag to 2 and reads the server's message |
| `store_plaza_joined_users` | Stores the joined-users record of the room just received (cnet's last receive number) in the plaza list |
| `store_lobby_joined_users` | Stores the joined-users record of the room just received in the lobby list |
| `store_room_name` | Stores the name of the room just received in its PlazaInfo entry |
| `store_room_joined_users` | Stores the joined users of the room just received in its PlazaInfo entry |
| `store_lobby_status` | Stores the lobby status of the room just received in its PlazaInfo entry |
| `empty_registered_session_callback` | A session callback that does nothing |
| `latch_mode3_event` | In lobby mode 3, the first time only, sets the latch and fetches the server's message |
| `latch_mode_3_4_13_event` | On lobby screens 3, 4 and 13 (14 in File 2), once and while no block flag is set, latches the event and fetches the server message |
| `MatchEntry_ReadJoin` | In lobby mode 4, reads the last received room number and the user who joined the match entry |
| `ChatBinary_OnReceive` | Reads the chat binary: kind 0 stores its value in D_0062EBA9; kind 1 on screen 0xE (0xC in File 2) is passed to Chat_AppendChunk |
| `CallBack_Event_Login` | The lobby server's answers while logging in (res.val -1 for a refusal, res.id which answer) |
| `FrontEnd_OnAnswerSubStepOr7` | Answer to a lobby request: on success moves the second step counter on one; otherwise sets it to 7 |
| `Annex_ReadPlayerCount` | Calls Cnet_GetAnnexPlayerCount with gAnnexPlayerCount |
| `Room_OtherLeftCallback` | A lobby callback: someone else left the room |
| `RoomMembers_TakeJoiner` | Takes a player who joins our room (File 1's Room_TakeJoiner): on screen 5 it only tells the joiner 2 |
| `PersonalRecord_OnAnswer` | On a server answer: with result 0 calls LobbyRecord_CopyPersonal, otherwise fetches the server message; either way it resets step 3 and advances step 2 |
| `FrontEnd_OnAnswerSubStep8` | Answer to a lobby request: on success jumps to step 8 of the second counter; otherwise moves on one step and fetches the server's message |
| `start_request_timeout` | Starts a wait of 0xE10 frames and clears its time-out flag |
| `wait_request_or_leave` | Counts the wait down by one frame; when it runs out sets the flag, enters screen mode 4 and returns 1 |
| `record_battle_result` | Fills in the record of the match just played (BattleResult) and hands it to the lobby client to send; also copies the stage numbers to the screen (w) and sets ... |
| `BattleResult_RecordF2` | File 2's record_battle_result: fills in the record of the match just played and hands it to the lobby client to send |
| `AccountList_GetKinds` | Which kinds the accounts (gAccountList, 0x104 bytes each, gAccountCount of them) have: 1 for state 1 or 3, 2 for state 2 or 3 |
| `Caption_Spawn` | Allocates an overlay callback slot that runs Caption_DrawFromTable to draw a caption from a table, a code and a row pointer |
| `Caption_DrawFromTable` | Draws the caption text for a table, a code and the row's index (0 when there is no row) |
| `draw_caption_text` | Draws caption text number index of table at the place of D_005DE510 (x) and D_005DE514 (y), while D_0062E680 is set |
| `IsSjisLead` | a Shift-JIS lead byte |
| `draw_tagged_text_default_font` | Draws up to 26 pieces of text from (x, y), if it starts with a single-byte character (not a Shift-JIS lead) |
| `draw_tagged_text_sized` | draw_tagged_text_default_font with the glyph size (a) and the line height (b) given |
| `spawn_menu_widgets_from_table` | Opens list page id's widgets from its two tables, each watching obj, until the widget pool runs out |
| `alloc_menu_widget_obj` | Takes a free overlay pool entry and fills it from the widget definition d (kind, update function, channel); NULL when the pool is full |
| `draw_choice_row` | A line of a list page (w->channel the page, w->unk3 the line), lit while the page has chosen it; page 8 only has gLobbyCount lines |
| `draw_scrolled_choice_row` | A line of a list page's text: w[2] the page, w[3] the line; lit (w[1]) while it is the chosen one (D_0062E677) |
| `Widget_CbIconAnim` | The animated icon beside a list page's lines: lit while the page has chosen its line, its frame moving back by unk3A each frame |
| `draw_choice_labels` | A label of a list page (w[2] the page, w[3] the label); labels 2 to 8 are the names of the found players' rows |
| `create_modal_with_choice_cursor` | Opens a modal message with a choice cursor for message a (b goes to the choice callbacks); File 2 picks another choice variant for messages 0x86, 0x88 and 0xAF |
| `create_modal_with_payload` | Opens a two-choice dialog of the given kind: an overlay record that func_005511B0 runs, and its two choice cursors (create_two_modal_choice_cursor_callbacks) |
| `create_two_modal_choice_cursor_callbacks` | Adds the two cursor records (pictures 0x77 and 0x78) of a two-choice dialog of the given kind for its owner; both run update_modal_choice_cursor |
| `create_modal_for_tagged_text` | Allocates an overlay task that draws a tagged-text modal for the given argument, and resets the modal counters |
| `Widget_ChannelMatches` | Tells whether a widget belongs to the active channel: true if its channel equals the active one, or if the active one is 0x4C |
| `draw_tagged_text_modal` | A widget showing the page at w->unk10 (w->channel == 1: with the received handle above it) until the page's channel changes |
| `draw_id_and_handle_windowsF2` | Draws the windows for choosing and confirming the player's ID and handle name (File 1's draw_id_and_handle_windows, with the chosen row at the selection's byte ... |
| `draw_text_items` | Draws the text items starting at e one after another up to the item marked as last |
| `draw_text_item` | Draws the text item e with the string p in place of its own |
| `spawn_room_header_widget` | Adds an overlay entry on channel chan that draws the room header label |
| `draw_header_label` | The room header's label record: takes its picture from D_005DF1B0 by the record's index and frees itself when there is none; a text label (picture bit 0x8000) ... |
| `enable_special_black_overlay_pass` | Turns on the special black overlay pass |
| `create_progress_overlay` | Creates two overlay tasks for the progress bar and sets the bar's start value to 0 and its end to 100 |
| `progress_gauge_dismiss` | Dismisses the progress gauge by setting its value to 255 |
| `ProgressBar_Draw` | The bar and percentage shown while the progress counts up to 200: widget 0 the frame, widget 1 the bar, its width D_00239EB4 per unit, and the number in full ... |
| `resolve_session_profile_blob_workspace` | Returns the work area at gScreenWorkMem[0] + 0x15540, which the functions below read as 0x48-byte records with names and labels |
| `resolve_profile_record_name` | Formats the name and number of profile record i (0 to 0xB) into a text buffer and returns it; returns 0 when i is above 0xB |
| `resolve_profile_record_resource` | Returns the text of profile record i from the session's profile data, or 0 when the record has none |
| `read_profile_record_byte_two_when_valid` | Returns byte 2 of leaderboard entry i when its key is set, otherwise 0 |
| `read_profile_record_byte_one_when_valid` | Returns byte 1 of profile record i when the record is in use, else 0 (File 2 has no such byte and always returns 0) |
| `resolve_profile_label_record` | Returns the address of label record i inside the session profile blob |
| `read_profile_blob_signed_mode_byte` | Returns the profile blob's signed mode byte (File 2 has none and returns 0) |
| `read_session_selection_count` | Returns the count byte of selection entry i in the system save |
| `resolve_current_selection_entry` | The chosen entry of slot i's list; with none chosen, 4 if the list is not empty and -1 if it is |
| `read_first_selection_entry_signed_byte` | Returns a signed byte of selection entry i in the system save |
| `set_lobby_text_colour` | Sets the lobby text colour to kind (the switch passes every kind on unchanged) |
| `set_text_cell_20` | Sets the lobby text size to 20 by 20 |
| `Softkey_free_0` | Does nothing and returns 0 |
| `Softkey_free_1` | Does nothing and returns 0 |
| `Lobby_InitKeyboard` | Remembers the soft keyboard, clears its flag byte and, in File 2, sets the USB keyboard's repeat rate and empties its read buffer |
| `sk_key_repeat` | Key repeat for the on-screen keyboard: the buttons newly pressed (trig), or, after 10 frames and then every 3 (File 2: 2), those of them still held |
| `sk_cmd_input` | Types a key: while the pad has the keyboard (skbActive 1), the on-screen key goes to the symbol list's own input (symbolMode), or to sk_moji_input while ... |
| `sk_reibun_input` | Types the example phrase of the keyboard's phrase palette into the text; File 2 sounds 5 when the phrase is empty |
| `show_unchosen_entry_marker` | A marker beside a list line: set up, then each frame shown (drawn flag 1) while the watched page's chosen line (page[0]) is not this widget's line (w[3]), and ... |
| `ChoiceArrow_Step` | A choice arrow beside a list: set up, then each frame hidden while D_0062E673 is set (and removed), or by kind: hidden when the list's chosen line (page[0]) is ... |
| `open_popup_menu_on_button` | Opens the popup menu when the pad's 0x8000 button is pressed (and none is open, no keyboard, the page has items): allocates its two widgets, which run ... |
| `set_avatar_action` | Sets the avatar's action number to kind and starts that action's motion |
| `run_chosen_popup_item` | Carries out the popup menu's chosen item (byte 0x42D): the member page, user search, mailbox, a message box, a transaction or a screen change; a message box ... |
| `msgbox_task_notice` | A message that waits, takes a button and closes |
| `update_modal_choice_cursor` | A marker beside a list widget: lights up and scrolls its shine until the page closes |
| `classify_member_field` | The fewest of the n players' three flags set against the entry that mode picks, at most 3 |
| `draw_popup_menu_and_help` | Draws the popup menu's list of items, the chosen one highlighted, and item n's two lines of help |
| `split_text_into_segments` | Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free segment |
| `draw_text_segments` | Draws the parsed segments (up to 30): applies each one's layout flags (alignment, size, colour, line breaks), then the text |

### [option_screen_f2.c](option_screen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_area_marker_colour` | Widget task: sets the widget's colour from the table D_005E89A0, by the chosen area (area[7]) |
| `apply_option_flags` | Copies the option screen's choices into the game's options and sends netaq the last two |
| `Lobby_RunScrollBar` | Widget task: a scroll bar, its length the share of the lines shown and its top at the first line |
| `Widget_DrawAreaNumber` | Widget task: prints the area number at the top right |

### [options_f2.c](options_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `cnLBS_Answer_PatchFinish` | Tells the lobby server that an update to the game (a "patch") has finished downloading |
| `tagAct_140` | Handles the closing ">" of an &lt;INPUT ...> tag in a lobby web page: the input box is complete, so it is added to the page's layout |

### [overlay_box_tables_f1.c](overlay_box_tables_f1.c)

**File 1 only.**

### [overlay_box_tables_f2.c](overlay_box_tables_f2.c)

**File 2 only.**

### [overlay_dialogs_f2.c](overlay_dialogs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `NoticeDialog_Run` | Runs the server notice box when one is waiting and the screen allows it |
| `Dialog_ClearSteps` | Closes the notice box: clears its request flag and its steps |
| `DownloadDialog_Run` | Runs the file download box when one is waiting and the screen allows it |
| `Dialog_EndToFrontEnd` | Ends the dialogs over the screen and goes back to the front end's lobby state |
| `tick_minute_flag` | While on, counts 1800 frames (a minute at 30 a second), then raises a flag and starts again |

### [plaza_scene_tables_f1.c](plaza_scene_tables_f1.c)

**File 1 only.**

### [quit_input.c](quit_input.c)

| Function | What it does |
|---|---|
| `QuitMenu_ReadInput` | Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame |

### [ranking_line_f1.c](ranking_line_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Lobby_RunRankingLine` | Widget task: one line of the ranking list, by slot |
| `func_005C04F0` | Widget task: one line of the full ranking list, by slot as Lobby_RunRankingLine |

### [ranking_line_f2.c](ranking_line_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005B8390` | Widget task: one line of the ranking list, by slot |

### [screen_widgets_f2.c](screen_widgets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TextLine_Draw` | Widget callback: the plaza list's title, "AREA select" (Japanese on screen) |
| `ServerMessageBox_Run` | Shows the server's message, or a fixed one when there is none, until a button closes it |
| `PlazaSettings_TakeChanged` | Takes the server's answer: when the plaza settings changed, raises a flag and fetches the server's message |
| `draw_yes_no_cursor` | Widget callback: the cursor of a yes/no box, beside the answer chosen |
| `spawn_clock_widget` | Starts the clock widget |
| `clock_widget_cb` | Draws the time at the bottom of the screen |
| `ListWidget_Setup` | Sets a list widget up for its kind of list: which rows it shows and how far it can scroll |
| `Screen_BuildWidgets` | Makes a screen's widgets from its list, with its heading |
| `Widget_DrawTitle` | Widget callback: the "NO RECORD" line above the widget; the ranking list's line calls it for a row with no record, with the row, its slot and the view, which ... |
| `Widget_SetOffset` | Moves the widget up a little from where it would be drawn |
| `Widget_DrawDisplayList` | Draws the picture of the widget's number |
| `ui_alloc_render_record` | Starts a widget that draws a picture for the target on the given channel |
| `ui_task_anim_reset` | Resets the widget's animation: how fast it moves back, its colour and its visibility |
| `create_two_modal_choice_cursor_callbacks` | Makes the two cursor widgets of a yes/no box; owner 2 uses the other pair of pictures |
| `spawn_message_widget_with_data` | Makes a message box widget with its yes/no cursor; ids 0x86, 0x88 and 0xAF use other pictures or cursors |
| `frames_to_clock_time` | Splits a play time in frames, at 30 a second, into hours (99 at most), minutes and seconds |

### [scroll_bar_f1.c](scroll_bar_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Lobby_RunScrollBar` | Lobby_RunScrollBar: draws the scroll bar at the right edge of the lobby's lists |

### [select_pictures_f1.c](select_pictures_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `NetSelect_DrawPictures` | Draws n of the screen's pictures: blend mode by kind, mirrored (c) or flipped (d) |

### [title_wait_f2.c](title_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_WaitThenStartOnline` | Lobby_WaitThenStartOnline: after a short pause, gets everything ready for going online |

Made by `tools/signs.py`.
