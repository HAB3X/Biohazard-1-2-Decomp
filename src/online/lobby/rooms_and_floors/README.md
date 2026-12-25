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
| `AvatarScene_LoadFog` | Loads a lobby scene's light file (data/rom/netwk/ followed by the name scene holds; the function's name says fog, but the code sets a light) and sets its first ... |
| `AvatarScene_StepStart` | One step of the avatar scene start-up: audio ramp, short delays, sprites and models; 1 once the last step ran |
| `Avatar_Get` | Returns where a lobby avatar's record is (the eight records are 4,320 bytes each) |
| `AvatarScene_LoadLights` | Loads a scene's light file and adds each of its records to the pool of eight |
| `Sum` | Adds two numbers; Avatar_LoadAll uses it to keep the original's order of address sums |
| `Avatar_LoadAll` | Sets up the lobby's eight avatars once: loads each model and motion table and places them in a row |
| `Avatar_LoadModelFile` | Loads an avatar's model file from the COMMON folder (a player character by character and costume, or an NPC), unpacks its textures and builds its model and ... |
| `AvatarScene_MoveDebugCamera` | A developer camera: with the camera pad's buttons it moves and turns the lobby camera, faster with one button held and slower with another; one button ... |
| `Avatar_SetMotion` | Puts the lobby avatar's five animation layers on a new motion from its own motion rows |
| `Avatar_HoldAction` | Keeps an avatar's action going for at least 30 frames: a new request (unk5) starts it, with sound 0 on its target; the 30-frame timer starts over whenever the ... |
| `Avatar_StickToButtons` | Turns the stick into walking buttons for an avatar in the 3D lobby: the stick's heading, taken from the camera's view, against the avatar's facing picks a ... |
| `Avatar_ShowTextLines` | An avatar's talking action: plays its text lines one after another, each drawn centred near the bottom of the screen (y 350, size 20) until its frame count ... |
| `Avatar_WalkToPlace` | An avatar's entry action in the 3D lobby |

### [character_choice_f1.c](character_choice_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CharChoice_MoveCursor` | CharChoice_MoveCursor: moves the cursor on the lobby's "choose your character" list, skipping characters another player in the room has already taken |

### [character_choice_f2.c](character_choice_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CharChoice_IsTaken` | Answers 1 when one of the room's four members already plays the character in entry idx, else 0 |
| `CharChoice_MoveCursorF2` | Moves the character cursor one place, left going back and right going on, and passes over every character another member already plays |
| `CharChoice_AllTaken` | Answers 1 when every character in the list is already played by one of the room's four members, else 0 |
| `CharChoice_Build` | Fills the room's character list: each main character the plaza (the lobby area) allows, each followed by its versions (1 to 4) the save has unlocked, then each ... |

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
| `FloorEntry_AskQuestion` | Asks the player whether to switch where the game reads its files before entering a floor, then switches |

### [connection_lost_steps.c](connection_lost_steps.c)

| Function | What it does |
|---|---|
| `show_connection_ended_message` | Shows the message for why the connection ended: kinds 1, 3, 4 and 6 show their own text, 5 and 7 the server's message, 0 and 2 none |
| `route_connection_ended_steps` | Runs the connection ended steps the front end's fourth step byte names: 0 to 2 ConnEnded_RunSteps, 3 to 7 ConnError_RunSteps |
| `ConnEnded_RunSteps` | The connection ended steps for reasons 0 to 2: fades out, plays the reason's sound, leaves the lobby and closes the socket, then shows the account page ... |
| `ConnError_RunSteps` | The connection error steps for reasons 3 to 7: shows the message, leaves the lobby, closes the socket and waits for the confirm button (reason 7 waits 90 ... |
| `reset_wait_overlay_state` | Restarts the leave steps of ConnectionEnded_RunLeaveSteps |
| `ConnectionEnded_RunLeaveSteps` | Leaves the lobby from the screen's "leave" question (in steps): logs out (kind 0, 2 and 7) or leaves the lobby (1 to 5), waits up to 900 frames (30 seconds), ... |
| `poll_lobby_network_down` | Returns 1 once the network connection has been taken down (InetDisconnectAll), 0 while it is still closing |
| `close_lobby_socket` | Closes the socket and returns 2 |
| `InetDisconnect_ClearState` | Clears the two values that InetDisconnect_Poll uses |
| `InetDisconnect_Poll` | Returns 1 once the lobby's network connection has been taken down (InetDisconnectAll), 0 while it is still closing |
| `InetDisconnect_Start` | Starts the lobby's disconnect task: clears the front end's steps, sets its screen state to 8 and clears the disconnect values |
| `InetDisconnect_Run` | The lobby's disconnect task (a step of the front end): drops the connection, waits until it is down (InetDisconnect_Poll), shows the message and resets when ... |
| `enter_screen_mode` | Switches the front end to screen 6 with the given mode: clears its steps, the keyboard and the busy flag, then sets up the server id for mode 7 or clears it ... |
| `ConnEnded_DrawCaption` | Draws one of the two captions of the "connection ended" screens beside their buttons: D_005FA1B0 at x 190 when other is 0, else D_005FA1D0 at x 220; at y 283 ... |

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
| `hit_cap_pk` | Makes the working copy dst of capsule src for the touch tests: its two ends and radius, the line from one end to the other (dir), the middle point, and len, ... |
| `hit_sphr_sphr` | Answers 1 when ball (centerA, radiusA) touches ball (centerB, radiusB): when the distance between the centres is no more than the two radii added (compared ... |
| `Capsule_TouchSphere` | Answers 1 when the ball at center with radius sphereRadius touches capsule cap, and puts in out the point on the capsule's surface nearest the ball; 0 when ... |
| `Avatar_UpdateHangingBones` | Moves the four hanging bones of Cindy's avatar when she wears her first costume (other avatars are left alone), in two pairs: each bone hangs from a point on ... |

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
| `MemberMark_Place` | A widget task: places the mark beside panel w[2] of the room's detail page (D_0023B7E8 gives each place, in screen dots) |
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
| `MsgDialog_DrawCaptions` | Widget task: draws the two captions under a list (text D_005DCEC8 and D_005DCECC, size 18) while the dialog's kind is 0 or 1; else it hides them |
| `Mailbox_StepList` | Moves the cursor over the mailbox, a frame at a time: rows 0 to 7 are the received mails, 8 "write mail" and 9 "user search". Confirm on a mail opens its menu ... |
| `Mailbox_StepMessageMenu` | The menu on the mail chosen: 0 blocks the sender (state 7), 1 replies (a new mail to the sender, after 8 frames), 2 adds the sender as a friend (state 8); ... |
| `MsgDialog_TakeResult` | Waits for the server's answer to the dialog's request, then picks the next step and sound: 1 is a failure (step 4, the error sound 5), 2 a success (step 5, ... |
| `MsgDialog_ShowResult` | Shows the dialog's result message: waits the timer out, shows the message for 136 frames, closes it and goes back to the dialog's first state |
| `Lobby_FindBlocker` | Says what stops the player entering the chosen lobby: 0 nothing; 1 no tries left; 2, 3 or 4 a lobby kind the player's option byte (gOptions.unk10[1]) does not ... |
| `MsgDialog_PlaceFrame` | Widget task: places the frame around the dialog's chosen line (x 40, or 256 for line 3; y from D_0024AB10) and picks its picture |
| `MsgDialog_DrawButtons` | Widget task: draws the two button captions at the foot of the screen (y 408, size 18) until the front end's screen becomes 4, when it takes itself off |
| `FriendList_StepQuestion` | The yes/no question about the friend list: step 0 counts the friends (up to 50) and opens the question (text -0x51); step 1 answers it |
| `FriendPicker_Step` | The list of friends to pick from, a frame at a time |
| `Room_StepLeave` | Screen step: asks the server to let the player leave the room (request 0x19), waits for the answer, then goes back to the screen's step 2 with D_0062EBA0 at ... |

### [lobby_entry_f2.c](lobby_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_StepEnter` | The lobby entry screen's step: asks the server for the plaza list, enters the lobby the floor order names, shows the server's message, and after 16 frames ... |
| `Notice_StepCountdown` | Notice step: closes any box and the keyboard, shows notice 1, and once it is up counts down 300 frames, printing the frames left divided by 30 as the seconds ... |
| `Notice_StepConfirm` | Notice step: waits for the confirm button (pad bit 0x20) under a "press the button" line, then after 6 frames answers the server's notice ... |
| `Download_StepFiles` | Download step: asks the server for the files (into the script block, at 0x2100 bytes in), waits for them, keeps them (Download_KeepFiles), then goes on to the ... |
| `Notice_StepMessage` | Shows a notice from the server and waits for the player to press the confirm button |
| `Download_KeepFiles` | Puts the files the lobby server sent somewhere they will last |

### [lobby_frame_f2.c](lobby_frame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_RunFrame` | Lobby_RunFrame: one frame of the online lobby: reads the controls, then runs whichever lobby screen is up |

### [lobby_reload_f2.c](lobby_reload_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MemberList_ShiftShown` | Moves the room's member list to the next or the previous member with the page buttons: 0x800 (CTRL_MENU_PREV_PAGE in the menus) looks one way, 0x400 ... |
| `LobbyPage_Reload` | Loads the lobby's web page (the KDDI CRS top page, D_005FA930) in the web browser again, one step a frame, and starts the front end again once it has loaded |

### [member_leave_f1.c](member_leave_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Room_TakeJoiner` | A player asks to join the room (on front end screen 13, or screen 4 when D_008B90A3 is set): when a member already plays the same character, the room's maker ... |
| `Room_RemoveLeaver` | A player left the room (on front end screen 13, or 4 when D_008B90A3 is set): takes them off the member list, moving the ones below up a place |

### [msg_lines_f2.c](msg_lines_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgText_DrawLine` | MsgText_DrawLine: writes one line of a lobby message at a place on screen |
| `MsgText_DrawCentred` | MsgText_DrawCentred: writes several lines of a lobby message, each centred on the screen, 20 dots apart |

### [player_slot_details.c](player_slot_details.c)

| Function | What it does |
|---|---|
| `PlayerSlot_DrawDetails` | Draws one player's card text on the game start screen, every frame while the screen is up (a widget: a small object the screen runs each frame; w->index is the ... |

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
| `PlazaScreen_Open` | Goes back to the plaza screen (front end screen 2) with the cursor on the plaza you were in (D_0062EE36), fading in over 10 frames (a third of a second) with ... |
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
| `PlazaList_DrawBar` | The bar behind the chosen row of the plaza list |
| `PlazaList_DrawCursorLine` | One of the plaza list's two cursor lines: widget 0 a line across that follows the chosen row's y, widget 1 a line down that follows its x |

### [plaza_enter_f2.c](plaza_enter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_StepChoose` | The plaza list's choosing step, run every frame while the list is up: the player moves the cursor over the ten areas (two columns of five) and picks one; after ... |
| `PlazaList_CheckEntry` | Checks whether area n may be entered, one step a frame |

### [plaza_list_f2.c](plaza_list_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_StepEnterChosen` | The plaza list's entering step, run every frame once the player has picked an area: reads the area list from the server again, checks the player may enter the ... |
| `PlazaList_Build` | Makes the plaza list screen's widgets: the scrolling backdrop, the bar behind the chosen row, the two cursor lines, a highlight and a row for each area, the ... |
| `PlazaList_DrawRow` | Each frame: draws one area's row: its name, its rank text and how many players are in it (at most 9999) |

### [plaza_menu_f2.c](plaza_menu_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_TakeChoice` | Acts on the plaza menu's choice: row 0 asks the server to enter the first lobby (step 4); the other lobby rows open that lobby's list (LobbyListScreen_Open); ... |
| `PlazaMenu_Build` | Makes the plaza menu's widgets: three for the player counts, the menu rows' cursor, two panels, two list cursors, the twelve tabs, the heading (5), the clock ... |
| `PlazaMenu_DrawPlayerCounts` | Widget task: widget 0 draws the plaza's two player counts and the chat rows; widget 1 shows picture 0x37 on screens 2 and 14 while the chat line does not have ... |
| `PlazaMenu_DrawLobbyTab` | Widget task of the menu's twelve tabs |
| `FriendMarks_Update` | Moves the friend marks (50, each with its own frame count) to their friend's new place in the friend list, drops the marks of friends no longer there, and ... |

### [plaza_select_f2.c](plaza_select_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_StepEnter` | PlazaMenu_StepEnter: the step that opens the lobby's list of areas |

### [plaza_table_f2.c](plaza_table_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaTable_Get` | Answers one of the plaza settings tables: 0 the live one, 2 the saved copy (D_0062E6D8) |
| `PlazaTable_GetKind` | Answers plaza i's kind (byte 0): 2 its game files are on the hard disk, 1 on the disc, so entering it may ask to switch (PlazaList_CheckEntry) |
| `PlazaTable_GetScenarioMask` | Answers the first word of plaza i's allowed scenarios, one bit each |
| `PlazaTable_GetScenarioMask2` | Answers the second word of plaza i's allowed scenarios, one bit each |
| `PlazaTable_GetCharacterMask` | Answers plaza i's allowed characters, one bit each |
| `PlazaTable_GetNpcMask` | Answers plaza i's allowed NPCs: 16 bytes, one bit each |
| `PlazaTable_GetEntryBar` | Answers plaza i's entry limit (byte 1; 0 is none) |
| `PlazaTable_GetByte2` | Answers byte 2 of plaza i's entry: the tries its entry limit allows, kept as the tries left when the limit is new to the player (w->unk8E5) |
| `PlazaTable_GetName` | Answers plaza i's name |
| `PlazaTable_GetTrailingByte` | Answers the fourth byte after the ten entries (0x25B) |
| `PlazaTable_IsChanged` | Answers 1 when the live plaza settings differ from the saved copy in any entry or in the first three bytes after the entries, else 0 |
| `PlazaTable_IsEntryChanged` | Answers 1 when plaza i's live entry differs from the saved one in any field, else 0 |

### [room_entry_f2.c](room_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UserSearch_Close` | Closes the user search and goes back to the page it was opened from: from that page's start (how 0) or at its step 6 (how 1) |
| `RoomEntry_Restart` | Takes the player back into the room entry at step 3: part 3 when how is 0, else part 2 with two marks set (unk443, unk4AF) |
| `Room_RunWaiting` | Runs the part of waiting in a room that w->step2 says: 0 read the room's members from the server, 1 the start choice (only when busy is 0), 2 go back to the ... |
| `func_005D2B80` | Does nothing (empty in the original) |
| `func_005D2B90` | Does nothing (empty in the original) |
| `Room_TakeEnterLevelsAnswer` | Takes the server's answer to the request to go back to the plaza (request 0x23, sent by Room_StepReturnToPlaza): the step moves on and unk98F notes 1 when it ... |
| `Room_UiBuildTasks` | Makes the room screen's widgets (small tasks that draw a part of the screen each frame) for owner: the chosen member's heading and name (picture 0x121, ... |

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
| `Screen_BuildKindWidgets` | Builds the widgets of front end screen kind from its table (each row: picture, place, task), then adds the screen's header and turns on the dark backing pass |
| `func_005AB360` | Starts the blinking arrow widget (BlinkArrow_Run) with picture 0x39 |
| `BlinkArrow_Run` | The arrow that tells the player a message is waiting: while the front end's mark (gNetFront byte 0x981) is set it flips between pictures 0x39 and 0x3A every 12 ... |
| `MemberList_BuildWidgets` | Builds the member list screen's widgets: its three text widgets, the menu, a caption, the blinking arrow, the header and the chat row markers |
| `MemberList_DrawWidgets` | The member list's widgets, each frame |

### [room_list_records_f2.c](room_list_records_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_ReadPlayerCounts` | Reads plaza room's two player counts into score[0] and score[1], each capped at 9,999 |
| `RoomScreen_NoteUpdate` | Handles news kind 1 (a member joined, or room data arrived): on a room (screen 4) or the lobby list (screen 14) it blocks the server's message ... |
| `PlazaRecord_ReadPlayerCount` | Handles news kind 0xF: copies the players-in count of the plaza it names into that plaza's row (gPlazaInfo) |
| `LobbyRecord_ReadPlayerCount` | Handles news kinds 0x14 and 0x15: copies the players-in count of the lobby it names into that lobby's row (gLobbyRecords) |
| `RoomRecord_ReadName` | Handles news kind 0x18: copies the name of the room it names into that room's row (PlazaInfo, from byte 0x18) |
| `RoomRecord_ReadStatus` | Handles news kind 0x1A: copies the status byte of the room it names into that room's row, byte 0xE. Name: worked out from what it does |
| `RoomRecord_ReadPlayerCount` | Handles news kind 0x19: copies the players-in count of the room it names into that room's row |
| `RoomRecord_ReadPasswordInfo` | Handles news kind 0x1E: copies the password details of the room it names into that room's row, byte 0xF. Name: worked out from what it does |
| `PlazaScreen_TakeNotice` | Handles news kind 9 on the plaza screen (screen 2): the first time it comes (f2_D_0062E24B still 0), it reads the server's message into gNetFrontServerMessage ... |
| `RoomScreen_ReadJoinCount` | On a room (screen 4) or the lobby list (screen 14), copies the two counts of players entered for the match in the room the server named last into D_0062E682 ... |
| `Panel_StartRow` | Starts a widget (a small task that draws one part of the screen each frame) that draws the caption line, the line of help under a menu, for the row the cursor ... |
| `RoomScreen_DrawCaption` | Runs every frame for the widget Panel_StartRow made: draws the caption line for the row under the cursor (row 0 when there is no cursor) |

### [room_make_and_enter_f2.c](room_make_and_enter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Room_StepMakeAndEnter` | Enters the room the player chose to make, every frame while it runs (step 2 of the room screen, RoomEntry_Run): sends our short record with the room's choice ... |

### [room_page_f2.c](room_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_Return` | Goes back to the plaza menu (screen step 3) and closes modal box 0x4C; how 0 goes back to its sub-step 2, any other how to its start |
| `PlazaMenu_Run` | Runs the menu inside a plaza (choose a lobby, mail, friends, players, search), a frame at a time: 0 enter, 1 choose, 2 act on the choice, 3 the front end's ... |
| `unused_screen_check` | The answer callback of the plaza's request for its players (cnLBS_Read_PlazaJoinUser, plaza_select_f2.c): it does nothing with the answer |
| `Levels_TakeEnterAnswer` | Takes the server's answer to entering the plaza and lobby levels (request 8): goes on to the next sub-step, with unk98F 1 on success, 2 on failure |
| `PlazaMenu_StepEnterFirstLobby` | Menu row 0: asks the server to enter the first lobby of floor 1 (request 5) and waits for the answer |
| `PlazaMenu_TakeLobbyEntryAnswer` | Takes the server's answer to entering a lobby (request 5): success opens its room list; failure goes back to the menu's start and closes modal box 0x4C. Name: ... |
| `Panel_Setup` | Widget task: places the left (index 0) or right panel (pictures 0x10B and 0x10C) at x 24 or 128, y 320; the left one shows only on floor 0 |
| `Match_TakeEntryAnswer` | Takes the server's answer to entering the match (request 0x14): success goes on to the next sub-step; failure shows screen mode 4 |
| `RoomScreen_Run` | Runs the room screen, a frame at a time, unless FrontEnd_HandleRequests started something: its sub-page (0), the member page (1) or the user search (2) |
| `Room_SubpageDispatcher` | Runs the part of the room page it is on: 0 ask for the timing, 1 ask for the members, 2 fill in the player's own record, 3 the member screen, 4 func_005B3B30 |
| `RoomPage_StepAskMembers` | The room page's second part: asks for the four slots' players and the player count, waits 16 frames and goes on to the next part |
| `RoomSlots_TakePlayers` | Takes the server's list of the four slots' players: clears the member list (0xEA0 bytes), then for each slot reads the member and copies their name into the ... |
| `RoomSlots_DrawMark` | Widget task: places the member list's cursor mark (channel 0) or its scroll bar (any other channel), from D_0024AA10 |
| `RoomIcon_SetLabel` | Widget task: picks the label picture for the chosen room's scenario (from f2_D_005E88B0, by scenario and sub) or rule (picture 0xCD), and its place (x 49 to ... |
| `MemberPage_Open` | Makes the member page the screen's page, from its first step |
| `MemberPage_Run` | Runs the member page: step 0 fills the list from the chat's members; step 1 runs it until it closes, then goes back to the page it came from (the room's step 3 ... |
| `use_one_try` | Takes one off the tries left to enter a limited lobby (D_003131A0[1]); when the lobby's limit (D_0062E6D4) has changed, it first takes that lobby's limit and ... |

### [room_slots_f2.c](room_slots_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomSlots_DrawMember` | Widget task: draws the heading and the chosen member's name at (0x11C, 0xC4): for kind 0 the name from get_scenario_name, with a title from D_005DE358 after it ... |
| `RoomSlots_DrawBlinkMark` | Widget task: a mark that blinks, at (0x100, 0xC0) on channel 0 or (0x168, 0xC0) on the other |
| `RoomSlots_Build` | Opens the room screen's three slot widgets (their pictures from f2_D_0024AB18, their places from f2_D_005EBF90) and then its two count widgets, once per visit ... |
| `RoomSlots_DrawSlot` | Widget task of one of the three slots |
| `RoomSlots_DrawCount` | Widget task of the counts: widget 0 is a blinking mark on the next free place (hidden once 4 or more are in the room); widget 1 prints the number of members ... |
| `RoomSlots_Blink` | Moves a widget's blink on one frame: its see-through level follows a sine wave from 0 up to 255 and back in 32 frames; w->unk9 set starts it again at full (a ... |

### [room_steps_f1.c](room_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Room_EnterScreen` | Opens the room screen (screen 4) for the chosen room (gLobbyFloor) and asks the server for five of its lists: the members, the players, the time left, who has ... |
| `Room_RequestLists` | Goes to the room screen's second part (step 2) and asks the server again for four of the room's lists: the members, the players, the time left and who has ... |
| `QuickEntry_PickRoom` | The quick entry's choice of room, made for the player: first a waiting room (state 3) for the chosen scenario (attribute bits 20 to 23 against gOptions.unkB5) ... |
| `SavedMembers_StepDelete` | The friend list's "delete this friend?" question |

### [room_steps_f2.c](room_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyList_DrawCursor` | Widget task: the cursor over the area list, placed on the chosen area (D_005E81A0); a second widget (index not 0) is its glow, fading in a loop of 64 steps |
| `RoomList_Enter` | Opens the room list screen (screen 3) at page n (1 up; 5 and over are the fifth row's later pages), with the keyboard closed and the list cleared |
| `Room_EnterScreen` | Opens the room screen (screen 4) and asks the server for the chosen room's members, its player count, its time left, the match's entries and the room's details |
| `MsgTarget_StepNameEntry` | Runs the on-screen keyboard for a message's "to" name, a frame at a time |
| `LobbyList_StepChoose` | Screen step: moves over the area list; confirm takes the area's id and goes on, cancel goes back to the second screen |
| `QuickEntry_PickRoom` | Picks a room to enter by itself (quick entry): first a waiting room (state 3) that the player's option byte (gOptions.unk10[1]) allows, else an open one (state ... |
| `Room_StepReadMembers` | Screen step: asks the server, one answer at a time, for the chosen room's members and name, its player count and the match's entries, then sets the room's ... |
| `Room_StepStartChoice` | Screen step: the room's yes/no choice; with four members the answer is always yes |
| `Room_StepReturnToPlaza` | Screen step: goes back from the room to the plaza (request 0x23) and follows the server's answer: 1 shows the plaza's screens again, 2 goes back to front-end ... |
| `Room_RequestLists` | Moves to the room screen's step 3 and asks the server again for the room's members, its player count, its time left and the match's entries |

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
