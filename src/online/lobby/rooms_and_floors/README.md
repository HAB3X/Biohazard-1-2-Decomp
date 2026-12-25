# Rooms and floors

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **rooms and floors**

**This folder:** Choosing an area and a room, and waiting in it.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [avatar_scene_f1.c](avatar_scene_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AvatarGrid_CheckPosition` | The cell at pos: 2 outside the grid, 1 blocked, 0 clear; -1 without a cell or position |
| `AvatarScene_LoadFog` | Loads a scene's fog file and applies its first record to the render state |
| `AvatarScene_StepStart` | One step of the avatar scene start-up: audio ramp, short delays, sprites and models; 1 once the last step ran |
| `Avatar_Get` | Returns where a lobby avatar's record is (the eight records are 4,320 bytes each) |
| `AvatarScene_LoadLights` | Loads a scene's light file and adds each of its records to the pool of eight |
| `Sum` | Adds two numbers; Avatar_LoadAll uses it to keep the original's order of address sums |
| `Avatar_LoadAll` | Sets up the lobby's eight avatars once: loads each model and motion table and places them in a row |
| `Avatar_LoadModelFile` | Loads an avatar's model file from the COMMON folder (a player character by character and costume, or an NPC), unpacks its textures and builds its model and ... |
| `AvatarScene_MoveDebugCamera` | A developer camera: with the camera pad's buttons it moves and turns the lobby camera, faster with one button held and slower with another; one button ... |
| `Avatar_SetMotion` | Puts the lobby avatar's five animation layers on a new motion from its own motion rows |
| `Avatar_HoldAction` | Holds an avatar action for at least 30 frames: a new request starts it (play_actor_sound_unless_dialog(target, 0)), the 30-frame timer starts over whenever the ... |
| `Avatar_StickToButtons` | Turns the stick's camera-relative heading into a forward button plus a left or right one in the controls, then refreshes the newly pressed and released masks |
| `Avatar_ShowTextLines` | Plays a lobby avatar's text lines one after another: each is drawn centred near the bottom of the screen until its frame count runs out, or at once when the ... |
| `Avatar_WalkToPlace` | An avatar's entry action |

### [character_choice_f1.c](character_choice_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CharChoice_MoveCursor` | CharChoice_MoveCursor: moves the cursor on the lobby's "choose your character" list, skipping characters another player in the room has already taken |

### [character_choice_f2.c](character_choice_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CharChoice_IsTaken` | 1 when one of the room's four members already plays the character in entry idx: the same kind and number (entry 6 also counts as taken by a member of the other ... |
| `CharChoice_MoveCursorF2` | Moves the character cursor one step (left goes back, any other direction goes on), passing over the characters another member plays: File 2's ... |
| `CharChoice_AllTaken` | 1 when every character of the list is taken by one of the room's four members (CharChoice_IsTaken for each) |
| `CharChoice_Build` | Builds the list of characters the plaza lets a player choose: each main character its mask allows, followed by the versions of it (sub 1 to 4) the save has ... |

### [character_layout_f1.c](character_layout_f1.c)

**File 1 only.**

### [character_portrait_f1.c](character_portrait_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CharSelect_Step` | CharSelect_Step: the "choose your character" screen of the online lobby, one frame at a time |

### [class_question_f2.c](class_question_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FloorEntry_AskQuestion` | Asks the question about the floor's class (kind picks the wording) by pad or keyboard, then runs begin_resource_root_switch and shows its result; returns 1 to ... |

### [connection_lost_steps.c](connection_lost_steps.c)

| Function | What it does |
|---|---|
| `show_connection_ended_message` | Shows the message for why the connection ended: kinds 1, 3, 4 and 6 show their own text, 5 and 7 the server's message, 0 and 2 none |
| `route_connection_ended_steps` | Runs the connection ended steps the front end's fourth step byte names: 0 to 2 ConnEnded_RunSteps, 3 to 7 ConnError_RunSteps |
| `ConnEnded_RunSteps` | The connection ended steps for reasons 0 to 2: fades out, plays the reason's sound, leaves the lobby and closes the socket, then shows the account page ... |
| `ConnError_RunSteps` | The connection error steps for reasons 3 to 7: shows the message, leaves the lobby, closes the socket and waits for the confirm button (reason 7 waits 90 ... |
| `reset_wait_overlay_state` | Restarts the leave steps of ConnectionEnded_RunLeaveSteps |
| `ConnectionEnded_RunLeaveSteps` | Leaves the lobby from the screen's "leave" question (in steps): logs out (kind 0, 2 and 7) or leaves the lobby (1 to 5), waits up to 900 frames, then shows the ... |
| `poll_lobby_network_down` | Returns 1 once the network connection has been taken down (InetDisconnectAll), 0 while it is still closing |
| `close_lobby_socket` | Closes the socket and returns 2 |
| `InetDisconnect_ClearState` | Clears the two values that InetDisconnect_Poll uses |
| `InetDisconnect_Poll` | Returns 1 once the lobby's network connection has been taken down (InetDisconnectAll), 0 while it is still closing |
| `InetDisconnect_Start` | Starts the lobby's disconnect task: clears the front end's steps, sets its screen state to 8 and clears the disconnect values |
| `InetDisconnect_Run` | The lobby's disconnect task (a step of the front end): drops the connection, waits until it is down (InetDisconnect_Poll), shows the message and resets when ... |
| `enter_screen_mode` | Switches the front end to screen 6 with the given mode: clears its steps, the keyboard and the busy flag, then sets up the server id for mode 7 or clears it ... |
| `ConnEnded_DrawCaption` | Draws one of two captions (which one by the flag) beside the buttons of the connection ended screens, lower for kind 5; kinds other than 1, 3 and 5 draw nothing |

### [connection_lost_steps_f1.c](connection_lost_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FrontEnd_SetMode3` | FrontEnd_SetMode3: switches the lobby's screens to their mode 3 and starts it at its first step |
| `MemberRequest_GetResult` | MemberRequest_GetResult: gives the result of the last "who is in this room" request to the server, as the server sent it |

### [enter_levels_steps_f2.c](enter_levels_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_StepEnterLevels` | Lobby_StepEnterLevels: takes the player from the lobby's entrance into its areas |

### [game_start.c](game_start.c)

| Function | What it does |
|---|---|
| `start_game_start_screen` | Opens the screen shown before the game starts: closes the keyboard and any message box, and clears the match information |
| `wait_then_next_phase` | Counts the timer down, then goes on to the next phase with 150 frames (5 seconds) on the timer |
| `run_game_start_screen` | Runs a frame of the game start screen: its current phase (byte 0xE of the work), unless a request to the server is being handled |
| `TakeMatchInfo` | Takes the match information read from the lobby into the screen's room list and moves to the next phase |
| `read_match_info` | Shows a message, reads the match information and takes it |
| `close_intro_message` | Waits a moment, closes the message and waits again before the next phase |
| `take_match_characters` | Lists each match player's character and loads their pictures |
| `leave_lobby_for_game` | Leaves the lobby for the game: fades the sound and screen out, logs out of the lobby server, then takes the room's players and starts the game |
| `reread_match_info` | Reads the match information again and takes it |
| `leave_lobby_after_reread` | Does the same as leave_lobby_for_game after the match information was read again |
| `run_member_notice` | Runs the member notice screen's current step |
| `start_member_notice` | First step of the member notice: moves on a step, stops the music and fades the screen out |
| `open_member_notice_text` | Shows the member notice: the game's own message, or the server's text |
| `wait_member_notice` | Keeps the member notice up for five seconds, or until a button is pressed after about a second |
| `end_member_notice` | Waits a moment, then closes the member notice's windows |
| `leave_member_notice` | Leaves the member notice for the screen that enters the lobby's levels |
| `leave_member_notice_late` | Does the same as leave_member_notice, as the notice's last step |
| `open_member_notice_screen` | Opens the member notice screen; arg chooses between the game's message and the server's text |
| `reset_to_frontend_mode_11` | Closes the keyboard and goes to the screen that enters the lobby's levels |
| `enter_lobby_levels` | Screen 11: asks the server to enter the lobby's levels, then fades out for 16 frames and starts the lobby's music |
| `spawn_screen_widgets` | Creates the screen's widgets from its widget list |
| `draw_big_text` | Draws text s at (x, y), 1.25 times the usual size; when centred is set it moves it left by half its width (width dots a byte) |
| `on_match_info_answer` | The answer to the match information request: goes on when it worked, else reads the server's message |
| `on_logout_answer` | The log-out request's callback: when its answer is still awaited, moves the screen to its next step |
| `on_enter_levels_answer` | The callback of entering the lobby's levels: when its answer is still awaited, goes to step 4 with unk967 set to 1 on success, else 2 |
| `reset_card_screen` | Puts a memory card screen's work back to its first step and prepares the card work for save layout 0 |
| `yn_mc_device_check_all` | Checks the memory card in slot 1, one step a frame: reads it, then watches it |

### [hit_geometry_f1.c](hit_geometry_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `hit_cap_pk` | Sets up dst for the tests from capsule src: its ends and radius, the direction, the middle, and len = half the length plus the radius (the radius of a sphere ... |
| `hit_sphr_sphr` | 1 if spheres (a, ra) and (b, rb) touch |
| `Capsule_TouchSphere` | Sphere (p, r) against capsule cap: 1 and the nearest point of the capsule's surface in out if they touch |
| `Avatar_UpdateHangingBones` | The hanging bones of Cindy's avatar in her first costume (as the game's own copy of this code, Char_UpdateHangingBones): two pairs |

### [joined_room_screens.c](joined_room_screens.c)

| Function | What it does |
|---|---|
| `dispatch_joined_room_modes` | Runs, once a frame, the joined room screen that the front end's byte 1 names: 0 the room's own steps, 1 the member page, 6 and 7 the two room pages, 3 the ... |
| `Lobby_SubstateDispatch` | Runs the joined room's own step (step2, byte 0xF), once a frame: 0 start, 1 fetch the room's details from the server, 2 go on, 3 the "ready" question, 4 ask to ... |
| `JoinedRoom_Begin` | Starts the joined room: clears the cursors and the page's pictures and goes to the next step |
| `refresh_joined_room_directory` | Fetches the room's details from the server, a step a frame (step3): the plaza's room names, who is in each room, how to join, how many players, the time left, ... |
| `Screen_AdvanceStep` | Goes to the next step (step2) and starts it at its first sub-step |
| `service_room_ready_menu` | The room's "ready" question, once a frame |
| `JoinedRoom_AskMatchEntry` | Asks the server to enter the room's match, and goes to the next step, which waits for the answer |
| `JoinedRoom_WaitMatchEntry` | Waits for the server's answer to entering the match; then goes on to the member screen with its cursors cleared |
| `RoomMembers_RunScreen` | The room's member screen, once a frame: the room's summary, or each member's details and play record |
| `RoomListMenu_RunF2` | File 2's room menu (File 1's is RoomListMenu_Run), once a frame: a row of choices, with two more beside the last |
| `func_005B2660` | Cancels the room's match entry: asks the server, waits for the answer, then after 10 frames leaves the room |
| `Room_ShowMessageThenLeave` | Shows the server's message for 76 frames, then asks to leave the room and waits for the answer |
| `enter_room_leave_flow` | Starts leaving the room (step2 8): from its third sub-step (again 0) or from the start (again 1) |
| `init_handoff_frontend_14` | Opens front end screen 14 (12 in File 2) from the start: clears its steps, the member list and the cursors |
| `Room_RequestTiming` | Asks the server for its timing value and clears the four members' records, then waits for the answer |
| `Room_FillOwnRecord` | Finds us among the room's four members and fills our own record with our name and our match data |
| `Room_SendMatchData` | Sends our match data (0x800 bytes) to the other members, 64 bytes at a time, one sub-step a frame (unk12) |
| `func_005B3DB0` | The server's answer about the room's time left: on success it reads the time left for the floor; on failure it sets it to 0 |
| `AnnexCount_OnResult` | The server's answer about how many players are in the annex: on success it keeps the count; on failure it sets it to 0 |
| `complete_handoff_exit` | The server's answer to the awaited request 0x22: opens the plaza list and clears the member list |
| `RoomDetail_Build` | Builds the pictures of the joined room's page: its text, its menu and cursor, its two side panels (a picture and the scroll bar), the room's icon and the chat ... |
| `Widget_PickPicture` | Picks a side panel's picture, from four: lit or dark (whether the chat line has the focus), and which of the two panels it is |
| `pad_name_to_36` | Copies a name into a 36-character line, padded with spaces, so the figures after it line up |
| `PlayRecord_FillPage` | Writes one page of the shown member's play record into the record list, as lines of text; headings are in colour 0x15 |
| `emit_display_list_line` | Adds one line (its colour and text) to the record list, counts it and answers where the next line goes |
| `draw_scrolling_name_list` | Draws up to nine lines of the record list, from the first one shown, each in its colour |
| `set_screen_page_7` | Opens room page 7 (byte 1) from its start |
| `set_screen_page_6` | Opens room page 6 (byte 1) from its start |
| `restore_frontend_after_member_modes` | Goes back from the member screens to where they were opened: on screen 12 to its step 3, with the cursor back on the member; on screen 4 to the room's member ... |
| `Widget_SpawnPicture` | Takes a free picture slot (a widget), shows it with picture id and answers it, or NULL when none is free |
| `JoinedRoom_BuildWidgets` | Builds the pictures of a room page |
| `func_005BB050` | Draws one line of a room page's player list: the player's comment and name, then the scenario they picked and its difficulty (or the character, for a random ... |
| `JoinedRoom_DrawText` | Draws a room page's text: the headings, the plaza's name and rule, each room with its chosen member, and the chosen character's name |
| `func_005BB280` | Shows the picture of the scenario this member picked (the "random" picture for a random pick) at the place's spot, or hides it when the place is empty |
| `ScrollBar_Place` | Sizes and places a list's scroll bar: it gets shorter as the list grows past five entries, and moves down as the list scrolls |
| `Chat_AppendChunk` | Takes a received chunk of another member's match data and adds it to that member's record (found by name) |
| `draw_room_time_or_short_time_warning` | Draws the room's time left (minutes and seconds, up to 99:59) with its label |
| `MemberList_DrawTexts` | Draws the member screen's text, once a frame: the plaza's player count and name (File 1 also how many members are marked), or on screen 14 (File 2: page kind ... |
| `func_005BAF50` | Draws the lines of a tab's caption |
| `RoomPrompt_Run` | Runs one of the two room pages (6 or 7), once a frame |

### [joined_room_screens_f1.c](joined_room_screens_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RoomListMenu_Run` | The joined room's menu |
| `init_joined_room_frontend_plain` | Opens front end screen 4 (the joined room's screen): clears its steps, the member list and the cursors |
| `dispatch_handoff_frontend` | Runs the hand-over screen each frame: the screen the front end's second byte names (0 its phases, 1 the member page, 2 the user search), then sends the match ... |
| `dispatch_handoff_phases` | The screen between the online lobby and the start of a game, one frame at a time |
| `Annex_RequestLists` | Asks the server for the room's member list and player count, waits for both answers and moves the hand-over screen on |
| `MemberView_Step` | Moves the shown member with the page buttons (0x800 to the next listed member, 0x400 to the one before) on the room's pages |
| `build_joined_room_summary` | Builds the joined room's page in its member view: the member list's text, the menu (four entries when the player can join, else three) with its caption, the ... |
| `build_joined_room_detail_panels_and_menu` | Builds the joined room's page in its detail view: as build_joined_room_summary, with the member list's second text (channel 1), the two marks beside the detail ... |
| `MatchDetails_Build` | Builds the match details page of the hand-over screen: the member list's text, the two panels' marks and the three-entry menu |
| `select_preview_icon` | A widget task: shows the picture for the room's entry at the bottom of the room's detail page |
| `reset_frontend_phases_and_set_mode_two` | Switches the front end to its second screen 2 (the user search) and clears its four step bytes |
| `set_screen_page_1` | Switches the front end to its second screen 1 (the member page) and clears its four step bytes |
| `MemberMark_Place` | A widget task: places the mark beside panel w[2] of the room's detail page (D_0023B7E8 gives each place, in pixels) |
| `RoomDetail_DrawText` | A widget task: draws the text of the room's detail page each frame: the title with the room's player count, the heading, the two name lines with the names ... |

### [list_line.c](list_line.c)

| Function | What it does |
|---|---|
| `UserList_DrawLine` | UserList_DrawLine: draws one line of a numbered list of players on a lobby screen |

### [list_scroll_f1.c](list_scroll_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `PagedList_Scroll` | PagedList_Scroll: scrolls a long list on a lobby screen, one frame at a time |

### [lobby_dialogs_f2.c](lobby_dialogs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgDialog_DrawCaptions` | Widget task: draws the two captions under a list while the dialog is of the first two kinds |
| `Mailbox_StepList` | Steps the list of received mails (8), then write mail and user search; OK on a mail opens its menu |
| `Mailbox_StepMessageMenu` | The menu on the mail picked: block the sender, reply (writes a mail to them) or add the sender as a friend; cancel goes back to the list |
| `MsgDialog_TakeResult` | Once the request's result is in, picks the dialog's next step and sound: 1, 2 or another failure |
| `MsgDialog_ShowResult` | The dialog's timed message: waits, shows the message for 136 frames, then leaves; sub 3 shows the result's own text |
| `Lobby_FindBlocker` | What stops the player entering the chosen lobby: 0 nothing, 1 to 4 a reason from its records and the options |
| `MsgDialog_PlaceFrame` | Widget task: places and sizes the frame around the dialog's chosen line; the second widget scrolls it |
| `MsgDialog_DrawButtons` | Widget task: draws the two button captions at the foot of the screen until the screen changes to 4 |
| `FriendList_StepQuestion` | Steps the yes/no question about the friend list (up to 50 entries); returns 1 when it is cancelled |
| `FriendPicker_Step` | Steps the friend picker: moves the cursor, and on confirm copies the friend's id and name into to |
| `Room_StepLeave` | Screen step: asks the server to let the player leave the room, waits for the answer, then starts the next part of the screen with a one-minute countdown |

### [lobby_entry_f2.c](lobby_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_StepEnter` | Screen step: asks the server for the plaza, enters the lobby the floor order names, shows the server's message and waits for the confirm or cancel button |
| `Notice_StepCountdown` | Notice step: shows message 1, then counts down 300 frames (ten seconds) printing the seconds left, then moves on |
| `Notice_StepConfirm` | Notice step: waits for the confirm button, then sends cnLBS_AnswerAdminMessage(1) and moves on |
| `Download_StepFiles` | Download step: asks for the files (Download_KeepFiles unpacks them); goes on when the player may read them |
| `Notice_StepMessage` | Notice_StepMessage: shows a notice from the server and waits for the player to press the confirm button |
| `Download_KeepFiles` | Download_KeepFiles: puts the files the lobby server sent somewhere they will last |

### [lobby_frame_f2.c](lobby_frame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_RunFrame` | Lobby_RunFrame: one frame of the online lobby: reads the controls, then runs whichever lobby screen is up |

### [lobby_reload_f2.c](lobby_reload_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MemberList_ShiftShown` | Shows the next or the previous member with the page-down and page-up buttons; returns 1 when another member is now shown |
| `LobbyPage_Reload` | Loads the lobby's web page (the KDDI CRS top page) again and goes on when it has loaded |

### [member_leave_f1.c](member_leave_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Room_TakeJoiner` | Takes a player who joins our room: when one of the members already plays the same character, tells the joiner 1 (refused); otherwise tells it 0, puts it in the ... |
| `Room_RemoveLeaver` | Takes the member who left off the list, moving the ones below up a place |

### [msg_lines_f2.c](msg_lines_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgText_DrawLine` | MsgText_DrawLine: writes one line of a lobby message at a place on screen |
| `MsgText_DrawCentred` | MsgText_DrawCentred: writes several lines of a lobby message, each centred on the screen, 20 dots apart |

### [player_slot_details.c](player_slot_details.c)

| Function | What it does |
|---|---|
| `PlayerSlot_DrawDetails` | Draws the selected player's name, id, ranks and counts at the slot's positions |

### [plaza_and_lobby_lists_f2.c](plaza_and_lobby_lists_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_Open` | Goes to the plaza list's "enter the chosen plaza" step with plaza cls chosen, and closes the on-screen keyboard |
| `PlazaList_RunStep` | Runs one frame of the plaza list (PlazaList_Step) |
| `PlazaList_Step` | Runs one frame of the plaza list, by its step: 0 ask the server, 1 choose, 2 enter a lobby, 3 enter the chosen plaza |
| `PlazaList_StepRequest` | The plaza list's first step: empties the plaza, lobby and room lists and asks the server for the plazas (up to 15) |
| `PlazaList_TakeAnswer` | Takes the server's answer with the plazas: numbers each plaza from 1 and reads its status, player count, name and explanation into gPlazaInfo, then moves the ... |
| `PlazaList_TakeEntryAnswer` | Takes the server's answer to entering a plaza: goes on to the lobby list (init_dir3_room_frontend), or, when refused, keeps the server's message and goes to ... |
| `LobbyList_TakeAnswerTexts` | Takes the server's answer with the lobbies: numbers each lobby from 1 and reads its status, player count and explanation into gLobbyRecords, then moves the ... |
| `PersonalData_Open` | Goes to the personal data screen (front end screen 7, where you edit your own details), at its first step |
| `PlazaScreen_Open` | Goes back to the plaza screen (front end screen 2) with the cursor on the plaza you were in (D_0062EE36), fading in over 10 frames with lobby music 3 |
| `PlazaExplain_Draw` | Draws the explanation of the plaza the cursor is on, at 40, 350 on the screen (dots); the plaza screen's widget runs it each frame |
| `PlazaList_Restart` | Puts the plaza screen (front end screen 2) back to its first step: resets the background and empties the lobby list and the cursor's choices |
| `LobbyList_TakeAnswer` | Takes the server's answer with the lobbies: numbers each lobby from 1 and reads its status, player count and name into gLobbyRecords, then moves the screen's ... |
| `PlazaMenu_StepChoose` | The plaza menu's cursor, once a frame while the chat line is closed: moves the cursor through the lobby rows (up to six) and the five entries beside them |
| `Lobby_LeaveForChosen` | Counts a short wait down (d->timer, in frames), then leaves for the list the user you are joining needs: the plaza list, or the room list of that user's lobby |
| `Lobby_EnterChosenClass` | Enters the plaza of the user you are joining (and their lobby, when they are in one) by asking the server; with no plaza known it goes back to the front end's ... |
| `Lobby_TakeEnterAnswer` | Takes the server's answer to entering the joined user's plaza and lobby: on success it keeps the three levels entered (D_0062EE34 becomes 2); when refused it ... |
| `LobbyListScreen_Open` | Goes to the lobby list screen (front end screen 0xE) at its first step, resets the background and builds the character choices |
| `Room_StepEnterPickedLobby` | Asks the server to enter the lobby you picked, then waits for the answer (LobbyEnter_TakeAnswerF2) |
| `RoomEntry_Run` | Runs the room screen's step: 0 the room list, 1 quick pick (the game picks a room for you), 2 make a room and enter it, 3 quick pick's own new room, 4 a ... |
| `RoomList_Open` | Asks the server for the lobby's thirty rooms and waits for them (PlazaList_OnResult takes the answer) |

### [plaza_cursor_f2.c](plaza_cursor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_DrawBar` | Widget task: the bar behind the chosen floor row, eased to a new row over 8 frames and pulsing while it stays |
| `PlazaList_DrawCursorLine` | Widget task: one of the two cursor lines (widget 0 follows the row's y, widget 1 its x), eased over 8 frames |

### [plaza_enter_f2.c](plaza_enter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_StepChoose` | Screen step of the floor list: moves the cursor over the ten floors (two columns of five), enters the chosen one (PlazaList_CheckEntry) and waits for the ... |
| `PlazaList_CheckEntry` | Checks whether floor n may be entered: 1 yes (and sets the class), -1 no, 0 while it still asks the player (the class question, the two kind questions, or the ... |

### [plaza_list_f2.c](plaza_list_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_StepEnterChosen` | Screen step: reads the floor list from the server, enters the chosen floor and shows the server's message |
| `PlazaList_Build` | Builds the floor list screen's widgets |
| `PlazaList_DrawRow` | Widget task of one floor row: its name, rank text and how many players are in it (greyed unless open) |

### [plaza_menu_f2.c](plaza_menu_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_TakeChoice` | Takes the menu choice: row 0 asks the server to enter the first lobby; the other lobby rows go to LobbyListScreen_Open; the rows after them open the mailbox, ... |
| `PlazaMenu_Build` | Builds the floor menu's widgets |
| `PlazaMenu_DrawPlayerCounts` | Widget task: the first widget prints the plaza's two player counts, the second is shown on screens 2 and 14 |
| `PlazaMenu_DrawLobbyTab` | Widget task of the menu's tabs |
| `FriendMarks_Update` | Moves the friend marks to their friend's new place in the list and gives new friends a mark |

### [plaza_select_f2.c](plaza_select_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_StepEnter` | PlazaMenu_StepEnter: the step that opens the lobby's list of areas |

### [plaza_table_f2.c](plaza_table_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaTable_Get` | Returns one of the plaza settings tables: 0 is the live one, 2 the saved copy |
| `PlazaTable_GetKind` | Returns plaza i's kind (the entry's first byte) |
| `PlazaTable_GetScenarioMask` | Returns the first word of plaza i's allowed scenarios |
| `PlazaTable_GetScenarioMask2` | Returns the second word of plaza i's allowed scenarios |
| `PlazaTable_GetCharacterMask` | Returns plaza i's allowed characters, a bit mask |
| `PlazaTable_GetNpcMask` | Returns plaza i's allowed NPCs, 16 bytes of bits |
| `PlazaTable_GetEntryBar` | Returns the value that says what bars entry to plaza i |
| `PlazaTable_GetByte2` | Returns the third byte of plaza i's entry; what it sets is not known |
| `PlazaTable_GetName` | Returns plaza i's name |
| `PlazaTable_GetTrailingByte` | Returns the fourth byte after the ten entries; what it sets is not known |
| `PlazaTable_IsChanged` | Returns 1 when the live plaza settings differ from the saved copy |
| `PlazaTable_IsEntryChanged` | Returns 1 when plaza i's live entry differs from the saved one |

### [room_entry_f2.c](room_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UserSearch_Close` | Closes the user search and restarts the page it was opened from: from its first step (how 0) or at its step 6 (how 1) |
| `RoomEntry_Restart` | Goes back into the room screen at its third step, or at its fourth when how is 0 |
| `Room_RunWaiting` | Runs the step of the wait in a room: reading the members, the start choice, going back to the plaza, leaving |
| `func_005D2B80` | Does nothing: an empty function the game keeps |
| `func_005D2B90` | Does nothing: an empty function the game keeps |
| `Room_TakeEnterLevelsAnswer` | Takes the server's answer to a room request: moves on and records whether it worked |
| `Room_UiBuildTasks` | Makes the room screen's widgets for owner: one, then two numbered ones |

### [room_header_f2.c](room_header_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_header_label` | draw_header_label: draws the heading at the top of a lobby screen |

### [room_join_and_create_steps.c](room_join_and_create_steps.c)

| Function | What it does |
|---|---|
| `FrontEnd_ResetToSecondScreen` | Goes to the front end's second screen and clears its steps, the chosen floor and the lobby selection |
| `FrontEnd_GoToScreen2` | Goes to the front end's second screen (File 1 uses another screen when a flag is clear) and clears its steps |
| `PlazaMenu_RunSteps` | The menu inside a plaza: with the chat line open, the cursor picks one of three entries: the lobby list (asks the server for it, then enters the lobby chosen), ... |
| `FrontEnd_RunSecondScreen` | Runs the screen the front end's second byte names: 0 the plaza menu, 1 the member page, 2 the user search and 3 the mailbox; File 2 adds the friend page (9) ... |
| `select_room_status_route` | Lets the player pick a plaza from the list: confirm opens it by its state (state 3 goes to the joining steps, state 1 to the other list, any other shows a ... |
| `RoomEntryScreen_Run` | The room entry screen, used to search for a room or make one: first fills the room name in from the plaza's when none is typed; then moves the cursor over its ... |
| `RoomSearch_EditText` | Opens the soft keyboard on the room name or the password, whichever the cursor is on, runs it and goes back to the search screen when it closes; the search ... |
| `Room_Make` | Makes a room: sends our short record, makes the room from the name, password and choices of the entry screen, sets its attributes (the disc and the mode), ... |
| `RoomSearch_UpdateRanges` | Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the lists it links to |
| `RoomSearch_StepChoice` | Moves the cursor of list n one place left or right, keeping it between its range's ends |
| `dispatch_room_join_frontend_seven_phases` | Runs the joining step the front end's third byte names: 0 the chosen room's page, 1 the scenario list, 2 the next page, 3 entering the room, 4 a message, 5 the ... |
| `ChosenRoom_Open` | The chosen room's page: builds the character choices, keeps the plaza's name and rule, asks the server for the room rules and the rooms found, then for the ... |
| `CharChoice_Run` | The character choice when entering a room: moves the character cursor and the tabs (the shoulder buttons switch the tab, a side button opens the details page); ... |
| `lookup_id_to_byte` | Finds an NPC's id in gNpcIdRecords (the table ends with id 999) and answers its entry's byte (the ids there are kept one less) |
| `wrap_index_mod` | Wraps an index into the object's count: a negative index goes to the last entry |
| `RoomJoin_EnterText` | Joining step 2: when the chosen room's flag byte is set, the player types up to 8 letters on the soft keyboard (into D_005FFF42) and answers a two-choice ... |
| `Room_Enter` | Enters the chosen room: sends our short record, asks to enter and waits up to 1,800 frames for the answer; a refusal asks to leave |
| `check_room_scenario_matches` | File 2's check of the chosen room before it is entered: when the room is no longer open, the leave steps (step2 4); else the next step |
| `check_room_mode_compat` | Checks the chosen room's mode (its attribute flags) against ours: carries on, asks to switch (confirm_resident_mode_switch) or refuses with a message |
| `confirm_resident_mode_switch` | Asks yes or no before entering a room of the other mode, then switches (begin_resource_root_switch) and shows the result; kind picks the messages |
| `guard_selected_room_status` | Returns 1 and closes the dialogs when the chosen room is no longer open (its state is not 3 or 4), else 0 |
| `dispatch_room_leave_modal` | Runs the leave step the front end's third byte names: 0 shows the error and asks to leave, 1 shows a message, 2 asks to leave by another request; File 2 adds a ... |
| `schedule_leave_after_error` | Shows the error message for 46 frames, then asks the server to leave the lobby (cnLBS_LobbyExit) and waits for the answer |
| `acknowledge_room_error` | Shows the error message until the player presses confirm or cancel, then goes back to the screen the chosen entry came from |
| `Room_LeaveAfterError` | Like schedule_leave_after_error, but asks to leave with Room_RequestLeave |

### [room_join_and_create_steps_f1.c](room_join_and_create_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FrontEnd_RestartSecondScreen` | FrontEnd_RestartSecondScreen: sends the player back to the start of the lobby's area and room screens (screen 2 of the lobby), as if just arrived |

### [room_label_tables_f1.c](room_label_tables_f1.c)

**File 1 only.**

### [room_list_and_entry_widgets.c](room_list_and_entry_widgets.c)

| Function | What it does |
|---|---|
| `alloc_room_browser_rows` | Builds the area list's widgets when the list opens: the frame, then for each of the five rows its three pieces (see below), its marker and its scenario ... |
| `RoomList_DrawRow` | Draws one row of the area list (channel 0), or its highlight (channel 1) |
| `update_room_scenario_icon` | The small picture beside an area's name in the list, picked by the area's scenario bits |
| `RoomList_RowMarkerWidgetCb` | Shows a row's marker when that row of the area list has its flag set, at the row's place |
| `consume_room_browse_results` | Takes the server's answer to the area list request (cnLBS_Read_RoomAllocation) |
| `spawn_room_entry_widgets` | Builds the room entry dialog's widgets for one page (kind 0 to 3): the frames and pulsing arrows of its fields, or for kind 3 the three buttons; then the ... |
| `show_widget_and_reset_slide` | Shows the widget and resets its two slide values |
| `place_scenario_icon_in_config` | Places a small picture after the chosen name on the room settings page; hidden when no name is chosen |
| `draw_room_entry_page` | Draws the room entry dialog's page each frame: the room name and password (with blanks while empty), the rule and each choice for the rooms looked for, the ... |
| `place_room_config_field_frames` | The room entry dialog's frames: kind 0 the questions, kind 2 the texts (the lit one's colour pulses); kind 1 the chosen scenario's picture |
| `RoomEntry_PulseArrows` | The two arrows beside the room entry dialog's current line, fading in and out |
| `MemberIcon_Show` | Shows the picture of the character a member picked (a fixed picture for an extra character), or hides it when the slot is empty |
| `RoomSummary_DrawTexts` | Draws the room summary's texts, by the widget's kind |
| `place_scenario_icon_in_summary` | Places a small picture after the chosen name on the room summary page; hidden when no name is chosen |
| `CharChoice_Build` | Lists the characters a player can pick for a room: the eight characters, each followed by its unlocked costumes (up to two), then the unlocked extra characters |
| `lookup_id_to_index` | Finds a character id in the character table (ids are kept plus 1) |

### [room_list_and_entry_widgets_f1.c](room_list_and_entry_widgets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Screen_BuildKindWidgets` | Builds the widgets of a front end screen kind from its table (picture, place, task) and adds the screen's header |
| `func_005AB360` | Starts the blinking arrow widget (BlinkArrow_Run) |
| `BlinkArrow_Run` | The blinking arrow: while the front end's flag is set it flips between two pictures every 12 frames, and plays a sound once when the flag came with a request ... |
| `MemberList_BuildWidgets` | Builds the member list's widgets: its three text widgets, the menu, the blinking arrow, the header and the chat row markers |
| `MemberList_DrawWidgets` | The member list's widgets: with kind 0 the floor's name and how many of its members are marked; with kind 1 the chat window's arrow |

### [room_list_records_f2.c](room_list_records_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_ReadPlayerCounts` | Reads a plaza's two player counts, which the plaza list adds up |
| `RoomScreen_NoteUpdate` | On the room screens, notes that a member joined or room data arrived; while noted, no server message is fetched |
| `PlazaRecord_ReadPlayerCount` | Reads a plaza's player count |
| `LobbyRecord_ReadPlayerCount` | Reads a lobby's player count |
| `RoomRecord_ReadName` | Copies a room's name into its row |
| `RoomRecord_ReadStatus` | Reads a room's status byte |
| `RoomRecord_ReadPlayerCount` | Reads a room's player count |
| `RoomRecord_ReadPasswordInfo` | Reads a room's password information |
| `PlazaScreen_TakeNotice` | Takes the server's answer on the screen inside a plaza: the first time, fetches the server's message |
| `RoomScreen_ReadJoinCount` | On screens 4 and 14, copies the two counts of players entered for the match, held for the room whose number the server sent last, into D_0062E682 and D_0062E684 |
| `Panel_StartRow` | Starts a widget that draws one row of the side panel |
| `RoomScreen_DrawCaption` | Widget callback: the caption line for the chosen row |

### [room_make_and_enter_f2.c](room_make_and_enter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Room_StepMakeAndEnter` | File 2's steps for making and entering a room: sends the room's settings, enters it, waits for the answer, then asks for the match entry and the room's place |

### [room_page_f2.c](room_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_Return` | Goes back to the plaza menu and closes the message box |
| `PlazaMenu_Run` | Runs one frame of the menu inside a plaza (choose a lobby, mail, friends, players, search): the step it is on |
| `unused_screen_check` | Does nothing |
| `Levels_TakeEnterAnswer` | Takes the server's answer to entering the plaza and lobby levels |
| `PlazaMenu_StepEnterFirstLobby` | Menu row 0: asks the server to enter the first lobby and waits |
| `PlazaMenu_TakeLobbyEntryAnswer` | Takes the server's answer to entering a lobby: opens its room list, or stays on the menu |
| `Panel_Setup` | Widget callback: sets up the left or right panel (byte 3) |
| `Match_TakeEntryAnswer` | Takes the server's answer to entering the match: goes on, or shows the failure |
| `RoomScreen_Run` | Runs the room screen, unless FrontEnd_HandleRequests started something: its sub-page, the member page or the user search, then sends the match data when it is ... |
| `Room_SubpageDispatcher` | Runs the part of the room page it is on |
| `RoomPage_StepAskMembers` | The room page's second part: asks for the four slots' players, waits 16 frames and goes on to the next part |
| `RoomSlots_TakePlayers` | Takes the server's list of the four slots' players and fills in their name rows |
| `RoomSlots_DrawMark` | Places the member list's cursor mark and sizes its scroll bar |
| `RoomIcon_SetLabel` | Widget callback: picks the label for the picked room's scenario or rule, and where it goes |
| `MemberPage_Open` | Makes the member page the screen's page |
| `MemberPage_Run` | Runs the member page; when it closes, goes back to the page it was opened from |

### [room_slots_f2.c](room_slots_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomSlots_DrawMember` | Widget task: draws the heading and the chosen member's name (with its title), until the screen closes it |
| `RoomSlots_DrawBlinkMark` | Widget task: a blinking mark whose transparency follows a sine wave, starting over when asked |
| `RoomSlots_Build` | Opens the room screen's three slot widgets and then its two count widgets, once per visit |
| `RoomSlots_DrawSlot` | Widget task of one of the three slots; the third slot blinks and moves to the chosen row |
| `RoomSlots_DrawCount` | Widget task of the slot counts: widget 0 marks the next free place, widget 1 prints the count |
| `RoomSlots_Blink` | Advances the blink: the mark's transparency follows a sine wave, from the top again when asked |

### [room_steps_f1.c](room_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Room_EnterScreen` | Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more lists |
| `Room_RequestLists` | Moves to screen part 2 and asks for the room's lists: members, name and two more |
| `QuickEntry_PickRoom` | Picks the room to enter by itself: a waiting room (state 3) with the chosen scenario's bits whose mark (attribute bit 16 or 17) fits options byte 0x11, and ... |
| `SavedMembers_StepDelete` | The delete question of the friend list: asks, removes the friend, saves, and moves the cursor back |

### [room_steps_f2.c](room_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyList_DrawCursor` | Widget task: the cursor over the area list, hidden unless the first area is chosen |
| `RoomList_Enter` | Enters the room list screen at page n (1 up; 5 and over are the fifth row's later pages) |
| `Room_EnterScreen` | Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more lists |
| `MsgTarget_StepNameEntry` | Handles the answer of the name entry for a message's target: on 1 fills in the name from the friend list and clears the three entries; returns 1 once the entry ... |
| `LobbyList_StepChoose` | Screen step: picks an entry of the area list; the cancel button leaves |
| `QuickEntry_PickRoom` | Picks the room to enter by itself: a waiting room (state 3) the player's kind may join, else an open one (state 1); after a set number of frames without ... |
| `Room_StepReadMembers` | Screen step: reads the chosen room's member list and name, asks the server for one more list, then restarts the countdown for the next part |
| `Room_StepStartChoice` | Screen step: the room's yes/no choice (always yes from four members); yes goes to part 2, and start sends the match start |
| `Room_StepReturnToPlaza` | Screen step: goes back from the room to the chosen plaza and follows the server's answer |
| `Room_RequestLists` | Moves to screen part 3 and asks for the room's lists: members, name and two more |

### [scenario_pick_f2.c](scenario_pick_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ScenarioPick_Fill` | ScenarioPick_Fill: works out which scenarios (levels) the player may choose for an online game, and puts the cursor on the first |

### [search_cursor.c](search_cursor.c)

| Function | What it does |
|---|---|
| `RoomSearch_SettleCursor` | RoomSearch_SettleCursor: on the lobby's "search for a room" screen, moves the cursor past the lines that cannot be chosen |

Made by `tools/signs.py`.
