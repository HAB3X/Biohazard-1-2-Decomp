# Menus

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **menus**

**This folder:** The lobby's menus and options.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [afs_files.c](afs_files.c)

| Function | What it does |
|---|---|
| `Lobby_ClearFrameCallbacks` | Lobby_ClearFrameCallbacks: stops everything the lobby asked to be run every frame |
| `load_single_resource` | load_single_resource: loads the on-screen keyboard's picture for the lobby (data\rom\netwk\softkey.tm2, kSoftKeyboardPictureFile): the board of letters the ... |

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
| `init_sprite_layout` | Sets up picture n of the character screen when it opens: the eight marks (0 to 7) hidden at one place, the eight character pictures (9 to 16) shown at their ... |
| `CharSelect_SetPortraits` | Gives the eight character pictures their faces: each takes its texture place (u, v) from the characters in turn, starting two before the chosen one, up to the ... |
| `init_char_carousel` | Starts the carousel turning one place, left or right |
| `advance_char_carousel` | Moves the carousel's eight pictures one frame along their turn |
| `restore_char_carousel` | Puts the carousel back as the player last left it: the saved choice (D_002F88B8) in front, the others in order after it, each at its slot's place |
| `TitlePictures_Glow` | Makes the two arrows (pictures 0x17 and 0x18) glow: they brighten along a sine to full, stay 16 frames, fade to nothing and start again |
| `CharSelect_HideGlow` | Stops the glow of the two arrows and the eight marks and hides them, when the carousel turns or a choice is made |
| `CharSelect_RunChoice` | The choosing on the online lobby's character screen: left and right turn the carousel of eight characters, up and down pick a costume, cancel backs out and ... |
| `CharSelect_Draw` | Draws the character screen each frame: the character pictures (the chosen one lit, the others grey), the chosen character's five lines of text with a shadow, ... |

### [cng01.c](cng01.c)

| Function | What it does |
|---|---|
| `request_modal_close_by_id_or_all_marker` | request_modal_close_by_id_or_all_marker: asks for a message box to be closed |

### [config_name_entry.c](config_name_entry.c)

| Function | What it does |
|---|---|
| `ConfigName_RunEditor` | Runs the name editor for one configuration, a frame at a time: builds its page (layout page), shows the keyboard at x 76, y 280 for up to 16 letters, and keeps ... |
| `ConfigName_ConfirmOrRename` | The question on a configuration the player chose: use it (yes) or rename it, or cancel back to the list |
| `ConfigName_NameNew` | Names a new configuration from scratch: the player types its name, then chooses to keep it or type it again; leaving it empty asks what to do with the ones ... |

### [connection_text_f1.c](connection_text_f1.c)

**File 1 only.**

### [connection_text_f2.c](connection_text_f2.c)

**File 2 only.**

### [countdown_and_sprites.c](countdown_and_sprites.c)

| Function | What it does |
|---|---|
| `Net_DrawCountdown` | Counts the network countdown down by one frame and draws the seconds left (one or two large digits, 30 frames a second) centred near the bottom of the screen |
| `SaveNetFile_ForLobby` | Saves the network settings (CNFile, the file of connection settings and friend lists) to the memory card from the lobby, one step a frame, with the lobby's own ... |
| `SaveNetFileBr` | Saves the network settings (CNFile) to the memory card from the lobby's web browser, one step a frame, with the browser's message box |
| `emit_scaled_sprite` | Draws one picture as a flat rectangle on the browser's screen: s gives its place, size and the part of the texture (u0, v0 to u1, v1), at depth z (0 is the far ... |
| `emit_scaled_sprite_with_depth` | Draws a browser picture at depth z with the browser's own picture packet (gSpritePacket) |
| `Browser_EmitSolidRect` | Draws a rectangle in one colour on the browser's screen, from (x0, y0) to (x1, y1) at depth z (0 is the far plane, negative wraps to the near end); boxes and ... |
| `Prim_Tri` | Draws a triangle in one colour on the browser's screen at the far plane (zMax), x scaled to the screen's width |
| `Sprite_DrawScaledAlt` | Draws a browser picture at depth z with the second picture packet (gSpritePacketAlt); only File 1 has this copy |

### [end_of_netwk_short.c](end_of_netwk_short.c)

| Function | What it does |
|---|---|
| `QuickEntry_Enter` | Step 2 of the quick entry (screen 13): sends our short record, enters the chosen room (up to 0x708 frames for the answer in unk979), asks for ... |
| `QuickEntry_MakeRoom` | The quick entry's own room, File 2's order (the attributes go before the room is made, and the short record names the picked entry): makes a room on the floor, ... |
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
| `StartFadeOut` | Moves to the next step, restarts the frame count, loops the chosen scenario's movie and starts the area fade (the screen work at D_003065FC, as func_005D4A70 ... |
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
| `init_auto_frontend_mode12` | init_auto_frontend_mode12: sends the lobby to its top menu (front end screen 12 in File 1, run by TopMenu_RunStepTask), starting from its first step, with the ... |
| `do_nothing_b` | do_nothing_b: does nothing |
| `dispatch_contact_reconcile` | dispatch_contact_reconcile: brings the friend list up to date after an online game, one step at a time: 0 clear the screen, 1 look through the players of the ... |
| `presence_list_reset` | presence_list_reset: the first step of bringing the friend list (the list of players a player knows, with whether they are online) up to date: removes the old ... |
| `leave_joined_room_after_fade` | leave_joined_room_after_fade: takes the player out of a lobby room |

### [error_html_tables_f1.c](error_html_tables_f1.c)

**File 1 only.**

### [error_html_tables_f2.c](error_html_tables_f2.c)

**File 2 only.**

### [front_end_menu_widgets_f1.c](front_end_menu_widgets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FrontMenu_NextState` | FrontMenu_NextState: moves the lobby's main menu (front end screen 10) on to its next step and builds the on-screen pieces of the page that comes next (kind ... |
| `func_005C0490` | func_005C0490: writes "NO RECORD" (D_005FAB20) in 24-dot letters just above an on-screen piece, for an empty row of a ranking |
| `func_005C0E70` | func_005C0E70: writes "NO RECORD" (D_005FAB20) above a piece of the full ranking list, for a row with no record |
| `func_005C1060` | func_005C1060: hides an on-screen piece and writes the two headings "SCENARIO MODE" (D_005FAB50) and "FREE MODE" (D_005FAB60) at set places on the screen |
| `FrontEnd_GoToScreen10` | FrontEnd_GoToScreen10: sends the lobby to its main menu (front end screen 10, run by FrontMenu_Run), starting from its first step |
| `Screen_MakeKindWidgets` | Screen_MakeKindWidgets: builds the on-screen pieces of one kind of lobby screen |

### [front_end_setup_f2.c](front_end_setup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Screen_GfxReset` | Closes the lobby's web page view and turns the lobby's font back on (the eighth font, loaded into its own memory) |
| `Menu_State3Step` | The "connecting" screen, one step a frame: step 0 starts the connection to the lobby server, step 1 waits for it |
| `FrontEnd_ClearFlags` | Sets gLobbyScreen and gLobbyScreenStep to 0, so the lobby starts from its first screen |
| `FrontEnd_Setup` | Sets the online front end up from scratch when you go online: clears its work (0x79F4 bytes), fades the screen to black, loads the backdrop, the font and ... |
| `FrontEnd_Restart` | Sets the online front end up again when the lobby page is reloaded (LobbyPage_Reload): the same as FrontEnd_Setup, but first it clears the lobby's records ... |
| `FrontEnd_LoadAssets` | Loads the front end's font and Japanese typing dictionary, one step a frame, with the loading picture drawn each frame |
| `Lobby_RunFrontEnd` | Runs one frame of the lobby's screens (FrontEnd_RunFrame) |
| `FrontEnd_OpenGameStart` | Leaves the lobby for the game start screen (lobby screen 5, at its first step): frees the lobby's web pictures, models and the boxes drawn over the screen, and ... |
| `read_boot_state_byte` | Answers the low byte of the main program's start-up state (get_boot_state) |
| `SoftkeyTextureSet` | Makes the on-screen keyboard's picture (resource 0x4100) the texture to draw with, when it is loaded |
| `SetBlendingMode` | Does nothing in Outbreak; the keyboard's drawing (DispSoftkeyboard) still calls it, as Monster Hunter's does |
| `draw_two_overlay_chains` | Moves the pictures of the lobby's two overlay chains (D_006357F0 and D_00635844: lists of boxes drawn over the screen) and draws them |
| `get_boot_state` | Answers the main program's start-up state (func_1BBD90) |
| `Lobby_ClearFrameCallbacksF2` | Clears the list of functions the game runs every frame (clear_frame_callbacks): File 2's Lobby_ClearFrameCallbacks |
| `LobbyPage_RequestReload` | Goes to lobby screen 10, which reloads the lobby page, at its first step (the screen's 12 bytes of state at D_00696DD0 cleared) |
| `ImageHeap_Init` | Sets up the image heap (Img_InitHeap), the memory the lobby's web pictures load into |
| `gs_free_texture_handle` | Frees a texture in the graphics chip's memory: the low half of handle is the picture, the high half its palette (the colour table, 0 when it has none) |

### [front_subscreen_f1.c](front_subscreen_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_005A9930` | The mailbox, as one screen of the File 1 lobby: the list of messages other players sent you, and what you can do with one |
| `func_005A9A20` | The mailbox's steps, one each frame |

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
| `func_00549C10` | Answers how strongly light l shines at point p: 0 past its range (l[12], in game units), else a cosine fall-off with the distance (D_00239CDC times the share ... |
| `LobbyLights_PickTwo` | Lights an avatar standing at p: the two strongest of the lobby's eight lights there become the renderer's second and third lights, each colour scaled to its ... |
| `AvatarGrid_SlideStep` | Where an avatar that wants to step from prev to want ends up on the lobby's grid g (cells 50 units square): want itself when the step is clear, else the step ... |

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
| `func_00546CA0` | Each frame: the cursor over the area row the player has chosen (gLobbySelection) |
| `Widget_CbRowHighlight` | Each frame: one area row's highlight in the plaza list, bright on the chosen row |
| `Widget_AlphaFadeOut` | Once the cursor leaves the highlight's row, fades it out over 16 frames (half a second), from fully seen to clear; then it waits to fade in again |
| `Widget_AlphaFadeIn` | Once the cursor comes to the highlight's row, fades it in over 16 frames (half a second), from clear to fully seen; then it waits to fade out again |
| `Backdrop_Scroll` | Each frame: the plaza list's backdrop picture (512 by 352 dots, a little see-through), which scrolls up one line a frame and starts again after 512 lines ... |
| `Menu_SetUpBackdropWidgets` | Clears File 2's two backdrop widgets of the online screens (D_006357F0) and gives them their numbers (0 and 1), full colour and drawing depth |
| `Widget_ScrollTexture` | Each frame: scrolls one backdrop widget's picture by its own speed (D_0024A630, by its number), starting again after 512 steps |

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
| `func_005AF620` | Builds a lobby menu screen from the table D_005E8520 (10 widgets), with its caption and its menu cursor: with unk976 set, picture 0x55, caption 9 and menu ... |
| `func_005AF780` | Builds a lobby menu screen from the table D_005E8610 (12 widgets, each with its channel), with its caption and menu cursor: with unk976 set, picture 0x55, ... |
| `func_005AF8F0` | Widget task for a menu entry: greys its picture when the screen is busy (gNetFrontStep4) or the widget is on another channel, and otherwise greys every entry ... |
| `func_005B00C0` | Builds a lobby menu screen from the table D_005E8760 (12 widgets; picture 0x67 gets index 1), with caption 13 and menu table 0x1C, the cursor on the first row |
| `RoomDetail_DrawText` | Widget task that draws the room detail page's text: the page title with the number of players, the heading, the two name lines with the names beside them, the ... |
| `FrontMenu_FirstStep` | Starts a list screen: sets its list widget up and makes the widgets of its first list |
| `MenuScreen_Open` | Goes to screen 10, at its first step |

### [menu_sounds.c](menu_sounds.c)

| Function | What it does |
|---|---|
| `request_net_menu_sound_2a` | request_net_menu_sound_2a: plays menu sound 2, the "cursor moved" sound |
| `request_net_menu_sound_2b` | request_net_menu_sound_2b: plays menu sound 2, the "cursor moved" sound (the same as request_net_menu_sound_2a: the lobby's code has two copies under two ... |
| `request_net_menu_sound_0a` | request_net_menu_sound_0a: plays menu sound 0, the "chosen" sound |
| `request_network_menu_sound_event_three` | request_network_menu_sound_event_three: plays menu sound 3, the "not allowed" sound (the item menu plays it when the player picks something they cannot do) |
| `request_network_menu_sound_event_one` | request_network_menu_sound_event_one: plays menu sound 1, the "back" sound (a menu closes or a step is undone) |
| `eft26_e` | eft26_e: plays menu sound 0, the "chosen" sound (the same as request_net_menu_sound_0a) |
| `skip_net_frontend_audio_init` | skip_net_frontend_audio_init: does nothing |

### [message_boxes.c](message_boxes.c)

| Function | What it does |
|---|---|
| `create_predefined_modal_text_callback` | create_predefined_modal_text_callback: puts up one of the lobby's ready-made message boxes ("Connecting...", "The room is full" and so on) |

### [message_markup.c](message_markup.c)

| Function | What it does |
|---|---|
| `is_kanji_lead` | Answers 1 when c is the first byte of a two-byte Japanese (Shift JIS) character (0x80 to 0x9F, 0xE0 to 0xFF), else 0 |
| `read_markup_tags` | Reads the tags that follow one another at the text cursor (D_0064AF7C) and notes what each asks for in run, stopping after a tag that ends a line (BR, LF) or ... |
| `copy_markup_tag` | Copies the tag's text up to its closing bracket (>) into D_0064A9E0 and moves the text cursor past the bracket |
| `apply_markup_tag` | Works out which tag the text in D_0064A9E0 is (the first name of the list at the top of this file found in it) and notes it in run: its bit in run->flags and ... |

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
| `Lobby_LoadFontAndDictionary` | Loads what the lobby needs: the font, the lobby's pictures and the dictionary the on-screen keyboard uses to turn kana into kanji (none when it cannot be ... |
| `FrontEnd_FirstScreen` | File 1's first front end screen, over two frames: a black background and font file 7, then the keyboard's dictionary |
| `Lobby_RunFrame` | File 1's lobby, one frame: reads the controller (and the keyboard) for the online screens, then runs the screen gLobbyScreen names (the list is at the top of ... |
| `FrontEnd_LeaveToScreen5` | Frees the 3D models, the overlay jobs and the per-frame jobs, resets the connection's tries and goes to screen 5 (the lobby connection) from its first step |
| `mark_mode_five_session_notice_state_one` | Marks that a request failed (gNetFrontVars.failState 1) while the front end is on its screen 5; on screen 6 (the lost-connection screen) it does nothing |
| `progress_gauge_advance` | Moves the progress bar on by its step (100 split over the number of steps), stopping at 100 percent |
| `Download_TakeList` | Takes the server's answer to the download list: keeps each row (what can be downloaded), then copies the first file's data (up to 0x2100 bytes) into the screen ... |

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
| `TopMenu_FadeToCharSelect` | Step 2 of the top menu: fades the picture and music out, waits 0x10 (16) frames (about half a second at 30 a second), then stops the music and the film, clears ... |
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
| `OverlayDialog_Countdown` | Stage 0 of the staff message: puts the message box up, waits until it is fully open, then keeps it up for 0x12C (300) frames (10 seconds at 30 a second) with ... |
| `AdminMessage_Show` | Stage 1 of the staff message: draws a "press the button" prompt until the player confirms, then closes the box and, 6 frames (a fifth of a second) later, tells ... |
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
| `add_name_to_first_free_slot` | Writes a name into the first empty place of a table of 30 names (0x30 bytes each) |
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
| `change_avatar_anim_default` | Changes a lobby character's animation to mot, eased in over 15 frames (half a second), unless it is already playing it |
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
| `MessageBox_Run` | A message box opened from the pop-up menu: shows a message, waits 0x10 (16) frames (about half a second), then waits for the cancel button or button 0x8000 ... |
| `msgbox_task_yesno` | A yes/no question opened from the pop-up menu (message 0x21): "leave?". The cursor starts on the second answer, No |
| `clear_overlay_callback_pool` | Takes every small job (overlay callback: a cursor, a window, a picture that runs and draws itself each frame) off the screen at once, and resets the notes that ... |
| `allocate_first_free_overlay_callback` | Finds a free place in the pool of 64 small jobs and marks it used |
| `release_overlay_callback_record` | Ends one small job: wipes its record, so its place in the pool is free again |
| `invoke_overlay_callbacks` | Runs every small job in the pool for this frame: each job in use that has a function gets its function called |
| `draw_overlay_pool_and_avatars` | Draws everything the lobby screens have put up this frame: the small jobs' pictures in layers, the dark layer, and the on-screen keyboard on top |
| `draw_overlay_rectangles` | Draws one small job's picture (an overlay task): the frames, panels and buttons that make up a lobby window |
| `draw_black_overlay_chain` | Draws the black boxes listed in D_005DA054, the lobby's black masks, every frame they are up |
| `submit_visible_lobby_avatars` | Draws the little 3D characters walking around File 1's lobby: each of the eight that is in use and shown, lit by the two lobby lights nearest to it |
| `Lobby_DrawAvatarModel` | Draws one lobby character's 3D model |
| `load_lobby_dictionary_into_workspace` | Loads data/rom/netwk/biodic.dic from the disc into the screens' work memory (File 1 at +0x47640, File 2 at +0x32100) |
| `select_lobby_song` | Picks lobby song i: notes its entry from the song table D_005DB040 in the work at +0x8C8 and loads that song's sound bank |
| `load_lobby_scene_files` | Loads the files of File 1's 3D lobby room, each named by the room's number: its textures, then its .grd (the floor grid the characters walk on), .lig (the ... |
| `init_lobby_avatar_workspace` | Clears everything the lobby's 3D characters use before they are loaded: the memory for model parts, shapes, motions (animations) and materials, and puts the ... |
| `LobbyAvatars_ReleaseMotions` | Frees the motions (animations) of File 1's eight lobby characters and packs the freed memory together |
| `load_avatar_model_resources` | Starts loading one lobby character's 3D model: its texture list, then the model file into the character's model slot, with the drawing set up for lobby models ... |
| `load_mp80_motion_table` | Loads the motion table (the list of animations) for a lobby character, data\rom\motion\player\mp80N_tbl.bin with N the character, and, when the file was read, ... |
| `LobbyCamera_LoadSpot` | Moves File 1's lobby camera to the room's camera spot: its position, the point it looks at, its three turn angles and its distance |
| `update_camera` | Each frame, sends the lobby camera to the drawing code |
| `populate_lobby_keyboard_snapshot_adapter` | Reads which keys of a USB keyboard are down into the lobby's copy (D_0062DCE8), once a frame |
| `start_music_if_idle` | Starts a piece of music (a0, its number in the sound archive) on music channel 0, but only when that channel is free (stopped or finished, status 0 or 5), so a ... |
| `stop_music` | Stops the music on channel 0 |
| `create_overlay_draw_item_26` | Puts up small job 0x26 (an overlay callback: something drawn each frame until it ends) and switches it on |
| `NodePool_Take` | Takes the first free place of an eight-place pool of lobby lights and marks it used |
| `NodePool_AddRecord` | Adds a lobby light: takes a free place in the pool and copies in the light's 0x34-byte description and its two settings bytes a and b |
| `xz_to_grid_coords` | Finds which square of the lobby's floor grid a point is in |
| `load_scene_grid_header_and_fixed_bitmap` | Reads a lobby floor grid file (data/rom/netwk/name) and copies out its corner position, its width and height in squares, and its 0x480 bytes of square data ... |
| `run_startup_step` | Runs one frame of the screen the online start-up is on (byte 0xE of the work): 0 log in to the lobby server, 1 a three-line notice, 2 the login warning, 3 ... |
| `LobbyLogin_RunStep` | Logs in to the lobby server (start-up screen 0) |
| `show_three_line_notice` | Start-up screen 1: shows three lines of text until the player presses confirm, then goes to screen 2 (the login warning) |
| `test_notice_priority` | Says whether a server notice of the given level (0 to 4) is shown on this visit to the lobby |
| `LoginWarning_RunStep` | Start-up screen 2: the login warning the server sends (for example, maintenance coming) |
| `LobbyPatch_RunStep` | Start-up screen 8: downloads and applies a patch (an update the server sends) |
| `AccountChoice_RunStep` | Start-up screen 3: choosing an account |
| `show_timed_message` | Start-up screen 4: shows a message (the text the server sent) for up to 300 frames, about 10 seconds |
| `choose_connection_mode` | Start-up screen 5: notes how this visit to the lobby began |
| `TopInfo_StepNotice` | Start-up screen 6: the top information, the news the server shows at login |
| `LoginFinish_RunStep` | Start-up screen 7, the last of the login |
| `dispatch_config_selection_modes` | Runs one frame of the user name chooser on the account screen (start-up screen 3) |
| `init_config_chooser` | Step 0 of the user name chooser |
| `choose_config_and_route` | Step 1 of the user name chooser: up and down move the cursor over the three names; confirm picks one, with the confirm sound, and notes its name in D_0062E124 |
| `show_notice_then_finish` | Shows an error notice: puts up layout 6 with its heading, waits 60 frames (2 seconds), closes the box (id 0x4C), waits 60 more |
| `run_confirm_choice_box` | Runs a box of count answers (for example Yes and No) the player picks from |
| `create_overlay_layout_lists` | Puts up the windows and pictures of one screen layout (id): every part in its two lists (D_005DE3F0 and D_005DE4C0), each at its place from D_005DE4F0 |
| `FrontEnd_OnAnswerSubStepOn` | The server's answer to the play details sent at login (request 0xC in File 1, 0xD in File 2) |
| `ServerMessage_BlockOnScreens` | Handles server message 1 in File 1: marks server messages as held back (gServerMessageBlocked) while the player is on a screen where one would get in the way ... |
| `flag_server_notice_1` | Handles server message 2: notes a notice of kind 1 (gServerNoticeFlag) and reads its text, for the front end to show |
| `Chat_FetchMessage` | Handles server message 5 in File 1: a chat line arrived |
| `capture_session_text_notice` | Handles server message 4: a private message from another player |
| `mark_mode5_notice_state2` | Handles server message 7: when the player is on the game start screen (screen 5), it reads the server's message and marks the start failed (failState 2) |
| `flag_server_notice_2` | Handles server message 8: notes a notice of kind 2 (gServerNoticeFlag) and reads its text |
| `store_plaza_joined_users` | Handles server message 0xF in File 1: a plaza's player count changed |
| `store_lobby_joined_users` | Handles server messages 0x14 and 0x15 in File 1: a lobby's player count changed |
| `store_room_name` | Handles server message 0x18 in File 1: a room was renamed |
| `store_room_joined_users` | Handles server message 0x19 in File 1: a room's player count changed |
| `store_lobby_status` | Handles server message 0x1E in File 1: a room's password setting changed |
| `empty_registered_session_callback` | Handles server message 9 in File 1 by doing nothing (File 2 handles it with PlazaScreen_TakeNotice) |
| `latch_mode3_event` | Handles server message 0xA: on the lobby screen (screen 3), the first time only (D_0062E688), it reads the server's message |
| `latch_mode_3_4_13_event` | Handles server message 0xB: on screens 3, 4 and 0xD (0xE in File 2), the first time only (D_0062E689) and when messages are not held back, it reads the ... |
| `MatchEntry_ReadJoin` | Handles server message 0x21 in File 1: in a room (screen 4), reads who joined the room's game entry (D_0062E682, D_0062E684) |
| `ChatBinary_OnReceive` | Handles server message 0xC: data sent through the chat |
| `CallBack_Event_Login` | The lobby server's answers while the player logs in |
| `FrontEnd_OnAnswerSubStepOr7` | The server's answer to the top information request (TopInfo_StepNotice): on success the screen goes to its next step (show it); on failure to step 7 (skip it) |
| `Annex_ReadPlayerCount` | Handles server message 0x23 in File 1: reads the annex's player count into gAnnexPlayerCount |
| `Annex_AddArrivingMember` | Handles server message 0x24, a player arriving in the annex (_sub_InOutRoomMember in cnlbs.c reports arrivals there as 0x24): on the room screen (File 1 screen ... |
| `RoomMembers_TakeJoiner` | Handles server message 0x1F in File 2: another player asks to join our room |
| `PersonalRecord_OnAnswer` | The server's answer to the personal records request (LoginFinish_RunStep): on success the records are copied into the lobby's record ... |
| `FrontEnd_OnAnswerSubStep8` | The server's answer to a request whose success jumps to step 8 of the screen; on failure the screen goes on one step and reads the server's message |
| `start_request_timeout` | Starts the wait for a server answer: 0xE10 frames (2 minutes at 30 frames a second), with the time-out note (D_0062EB74) cleared |
| `wait_request_or_leave` | Waits one more frame for a server answer |
| `record_battle_result` | Fills in the report of the last online game and hands it to the lobby server code, which sends it at login |
| `BattleResult_RecordF2` | File 2's report of the last online game; see record_battle_result |
| `AccountList_GetKinds` | Says which kinds of account the player has (gAccountList, gAccountCount of them, 0x104 bytes each, the state at +0x100) |
| `Caption_Spawn` | Puts up a caption (a line of help text) as a small job that draws it each frame |
| `Caption_DrawFromTable` | Each frame, draws a caption put up by Caption_Spawn: the line of its table that the cursor's row picks |
| `draw_caption_text` | Draws caption line index of table at place (positions D_005DE510 and D_005DE514), at size 22 |
| `IsSjisLead` | Says whether byte c starts a two-byte Japanese character in Shift-JIS (the text code the game uses): 0x80 to 0x9F or 0xE0 to 0xFF. Out: 1 if it does |
| `draw_tagged_text_default_font` | Draws a text that may carry tags (codes inside the text that change colour or size) at x, y in the default size |
| `draw_tagged_text_sized` | The same as draw_tagged_text_default_font, with the letter size (a) and line height (b) given |
| `spawn_menu_widgets_from_table` | Puts up the parts of one list page (id): the rows, cursors and labels in its two tables (D_005DE9C0 and D_005DF000), each at its place from D_005DF090 |
| `alloc_menu_widget_obj` | Takes a free place for a small job and fills it in from a part's description d: its kind, the function that runs it each frame, and its page |
| `draw_choice_row` | One row of a list page, as a small job run each frame: its text from the page's line table (D_005DDBD0), drawn highlighted (colour 0xF) while the page's cursor ... |
| `draw_scrolled_choice_row` | One row of a list that scrolls (the lobby list): like draw_choice_row, but the highlighted row is D_0062E677 and only rows up to the number of lobbies are drawn |
| `Widget_CbIconAnim` | The moving picture beside a list page's rows (an orange marker): shown only beside the row the cursor is on, its picture stepping back one frame each frame (by ... |
| `draw_choice_labels` | A label of a list page (w[3] picks which) |
| `create_modal_with_choice_cursor` | Puts up a message box with its two answer cursors, for message a (b goes to the cursors) |
| `create_modal_with_payload` | Puts up a box of the given kind with two answers: the box, drawn by func_005511B0 (for obj), and its two answer cursors |
| `create_two_modal_choice_cursor_callbacks` | Puts up the two answer cursors of a box (pictures 0x77 and 0x78, the second marked as answer 1) |
| `create_modal_for_tagged_text` | Puts up a box that shows a text with tags (codes in the text for colour and size), for example the server's news or a warning |
| `Widget_ChannelMatches` | Says whether a box should close: when the close request (gModalCloseId) names this box's kind, or is 0x4C (close every box) |
| `draw_tagged_text_modal` | Each frame, draws the text of a box put up by create_modal_for_tagged_text, until it is asked to close |
| `draw_id_and_handle_windowsF2` | File 2's text inside the windows where the player picks and confirms a user name (File 1's draw_id_and_handle_windows does the same) |
| `draw_text_items` | Draws a list of texts, each with its own colour, size and place, up to the one marked last |
| `draw_text_item` | Draws one text of a list at its colour, size and place, but with the words p in place of its own |
| `spawn_room_header_widget` | Puts up a window's heading (draw_header_label) as a small job for page chan |
| `draw_header_label` | Each frame, draws a window's heading: the heading picture for the page (from D_005DF1B0), or for the pages marked as text (bit 0x8000), the words D_008B90AC in ... |
| `enable_special_black_overlay_pass` | Turns on the dark layer behind the lobby's windows (gNetBlackOverlay), drawn by draw_overlay_pool_and_avatars |
| `create_progress_overlay` | Puts up the progress bar shown while files download: two small jobs, the frame (0) and the bar (1) |
| `progress_gauge_dismiss` | Takes the progress bar away: a value of 255 (over 200) makes both of its jobs end themselves |
| `ProgressBar_Draw` | Each frame, draws one half of the progress bar: the frame (job 0), or the bar (job 1) as wide as the progress and the percentage under it in wide digits ("NN%") |
| `resolve_session_profile_blob_workspace` | Out: the place in File 1's work memory (gScreenWorkMem + 0x15540) where the lobby keeps a downloaded list of 0x48-byte records with names, used by the ... |
| `resolve_profile_record_name` | Out: the name of record i, or 0 when there is none |
| `resolve_profile_record_resource` | Out: the text of record i (the record holds where it starts, after 0xE08 bytes of records), or 0 when it has none |
| `read_profile_record_byte_two_when_valid` | Out: byte 2 of record i when the record is in use, else 0 |
| `read_profile_record_byte_one_when_valid` | Out: byte 1 of record i when the record is in use, else 0 |
| `resolve_profile_label_record` | Out: label i (32 bytes each, from 0xDA8) of the downloaded records |
| `read_profile_blob_signed_mode_byte` | Out: the downloaded records' setting byte at 0xD83 (a signed value) |
| `read_session_selection_count` | Out: the first byte of slot list i (12 bytes each, in the save at 0x4154): how many entries it has, as the name says |
| `resolve_current_selection_entry` | Out: the entry chosen in slot list i |
| `read_first_selection_entry_signed_byte` | Out: the first entry of slot list i (byte 3 of its 12), as a signed value |
| `set_lobby_text_colour` | Sets the colour of the lobby's next texts to colour number kind |
| `set_text_cell_20` | Sets the lobby's letter size to 20 by 20 dots |
| `Softkey_free_0` | Does nothing and answers 0: an empty hook of the on-screen keyboard |
| `Softkey_free_1` | Does nothing and answers 0: an empty hook of the on-screen keyboard |
| `Lobby_InitKeyboard` | Gets the on-screen keyboard ready: points lpSKey at it and clears its byte 0x3B. Runs when the online screens start |
| `sk_key_repeat` | Key repeat for the on-screen keyboard: a held direction or button acts again and again |
| `sk_cmd_input` | Types one key of the on-screen keyboard into the text |
| `sk_reibun_input` | Types the phrase chosen in the keyboard's list of ready-made phrases into the text, at the cursor, and moves the cursor after it, with the confirm sound |
| `show_unchosen_entry_marker` | A mark beside a list row, as a small job: shown beside every row except the one the cursor is on |
| `ChoiceArrow_Step` | The arrows above and below a list that say more rows can be seen (unk3 0 the up arrow, else the down arrow) |
| `open_popup_menu_on_button` | Opens the pop-up menu when the player presses the menu button (0x8000) |
| `set_avatar_action` | Starts an action of the player's lobby character (File 1's 3D lobby): kind 0 stand, 1 and 3 motion 0x65 (3 with a speed for each character from D_005D61A0, and ... |
| `run_chosen_popup_item` | Carries out the pop-up menu item the player chose (byte 0x42D) and closes the menu: 1 the top menu (screen 11)  2 member page  3 user search  4 mailbox  5, 10 ... |
| `msgbox_task_notice` | A notice opened from the pop-up menu: message 0x1F (item 5) or message 0x8A (item 10) |
| `update_modal_choice_cursor` | One of a box's two answer cursors, as a small job (made by create_two_modal_choice_cursor_callbacks) |
| `classify_member_field` | Out: the lowest level, from 0 to 3, that the n members reach: each member's value picked by mode is held against three limits (in limits at 0xD80, File 2 at ... |
| `draw_popup_menu_and_help` | Draws the pop-up menu: its items, the one under the cursor (D_0062E65F) highlighted, and two lines of help for item n at the bottom |
| `split_text_into_segments` | Cuts the next part of a tagged text into pieces (segments) for draw_text_segments, at most 30 |
| `draw_text_segments` | Draws the pieces split_text_into_segments made, each after its tags: line breaks, line feeds, size, colour, and the line's alignment (5 centred, 6 left, 7 ... |

### [option_screen_f2.c](option_screen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_area_marker_colour` | Widget task: colours its widget by the chosen area (gLobbySelection.b[7]), from the colour table D_005E89A0 |
| `apply_option_flags` | Copies the option screen's choices into the game's start settings (gBootInfo): three on/off bits of its flags (2, 8 and 1) and five bytes, then hands the last ... |
| `Lobby_RunScrollBar` | Widget task: a scroll bar at x 599 on a 304-pixel track from y 72 |
| `Widget_DrawAreaNumber` | Widget task: writes the area's number (gLobbySelection.b[4] + 1) at the top right (x 530, y 24), in one of two forms chosen by the plaza table's trailing byte ... |

### [options_f2.c](options_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `cnLBS_Answer_PatchFinish` | cnLBS_Answer_PatchFinish: tells the lobby server that an update to the game (a "patch") has finished downloading (cnLBS: lobby server request) |
| `tagAct_140` | tagAct_140: handles the closing ">" of an &lt;INPUT ...> tag in a lobby web page: the input box is complete, so it is added to the page's layout (tagAct: web ... |

### [overlay_box_tables_f1.c](overlay_box_tables_f1.c)

**File 1 only.**

### [overlay_box_tables_f2.c](overlay_box_tables_f2.c)

**File 2 only.**

### [overlay_dialogs_f2.c](overlay_dialogs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `NoticeDialog_Run` | Shows the server's notice box when one is waiting (w->unk76BC), no download box is up and the screen allows it (see the top of the file): it closes any small ... |
| `Dialog_ClearSteps` | Ends the server's notice: clears its request (w->unk76BC) and its step counters |
| `DownloadDialog_Run` | Shows the file download box when one is waiting (w->unk76B0) and the screen allows it (see the top of the file; not on screen 0xC either): it closes any small ... |
| `Dialog_EndToFrontEnd` | Ends the download box (and a notice still waiting), then sends the front end back to its lobby state (reset_to_frontend_mode_11) |
| `tick_minute_flag` | While the room's timer is on (w->unk13F7, set when the player enters a room), counts down 1,800 frames (a minute at 30 a second), then sets w->unk13F6 and ... |

### [plaza_scene_tables_f1.c](plaza_scene_tables_f1.c)

**File 1 only.**

### [quit_input.c](quit_input.c)

| Function | What it does |
|---|---|
| `QuitMenu_ReadInput` | Reads the player's input on the quit menu, every frame while it is open (the dialog mode table gDialogModeSteps runs it) |

### [ranking_line_f1.c](ranking_line_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Lobby_RunRankingLine` | Widget task: one line of the online ranking list, by slot |
| `func_005C04F0` | Widget task: one line of the full ranking list, by slot as Lobby_RunRankingLine |

### [ranking_line_f2.c](ranking_line_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005B8390` | Each frame the ranking list is open: draws one line of it (a widget's task, by its slot) |

### [screen_widgets_f2.c](screen_widgets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TextLine_Draw` | Widget callback that draws the plaza list's title, "AREA select" (in Japanese), at size 28 near the top left of the screen |
| `ServerMessageBox_Run` | Shows the server's message in a box until the player closes it |
| `PlazaSettings_TakeChanged` | Takes the server's answer to the plaza settings request: when the plaza table changed, it raises the first of three flags (f2_D_006354A0) and asks the server ... |
| `draw_yes_no_cursor` | Widget callback for one of the two cursor pictures of a yes/no box: it sits beside the answer chosen (page[0] picks the place from two tables, by box kind) |
| `spawn_clock_widget` | Starts the clock widget (clock_widget_cb) in a free widget record |
| `clock_widget_cb` | Widget callback that draws the clock at the bottom left of the screen as hours:minutes:seconds ("%02d:%02d:%02d"), from the frame count D_0062E210 |
| `ListWidget_Setup` | Sets a list widget up for its kind of list (w->page): how many rows it has and how many show at once, from two tables, with the view at the top and rows 6 ... |
| `Screen_BuildWidgets` | Makes a screen's widgets from its list in D_005E8B98 (by screen kind), then its heading (kind + 0x16) and the dark backing |
| `Widget_DrawTitle` | Widget callback that draws the "NO RECORD" line 24 units above the widget, at size 24 |
| `Widget_SetOffset` | Moves the widget's drawing 26 units up from its place |
| `Widget_DrawDisplayList` | Widget callback that draws the picture list for the widget's number (D_005DC3AC) |
| `ui_alloc_render_record` | Starts a widget that draws a picture for target on the given channel (func_005CDE80 does the drawing) |
| `ui_task_anim_reset` | Resets a widget's look: no fade, full colour (all bits set), shown |
| `create_two_modal_choice_cursor_callbacks` | Makes the two cursor widgets of a yes/no box (draw_yes_no_cursor): the plain picture and the blinking one, both 26 units up from their place |
| `spawn_message_widget_with_data` | Makes a message box widget (func_005511B0 draws it) with its yes/no cursor |
| `frames_to_clock_time` | Splits a time in frames, at 30 a second, into hours (99 at most), minutes and seconds: 108,000 frames an hour, 1,800 a minute |

### [scroll_bar_f1.c](scroll_bar_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Lobby_RunScrollBar` | Lobby_RunScrollBar: draws the scroll bar at the right edge of the lobby's lists |

### [select_pictures_f1.c](select_pictures_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `NetSelect_DrawPictures` | Draws n of the online character select screen's pictures (e, one after another): each shown one with its kind's blending (how it mixes with what is behind), ... |

### [title_wait_f2.c](title_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_WaitThenStartOnline` | Lobby_WaitThenStartOnline: after a short pause, gets everything ready for going online |

Made by `tools/signs.py`.
