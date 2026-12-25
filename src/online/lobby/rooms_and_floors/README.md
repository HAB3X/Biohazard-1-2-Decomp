# Rooms and floors

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **rooms and floors**

**This folder:** Choosing an area and a room, and waiting in it.

## How it works

- Choosing an area and a room, and waiting in it, in the 3D lobby.
- The lobby shows eight avatars (records of 4,320 bytes each), each with a model, a motion table and lights from the scene's light file.
- An avatar's action lasts at least 30 frames (1 second); a talking action plays its text lines near the bottom of the screen.
- The online "choose your character" screen runs here too, one frame at a time.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [avatar_scene_f1.c](avatar_scene_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AvatarGrid_CheckPosition` | The cell at pos: 2 outside the grid, 1 blocked, 0 clear; -1 without a cell or position |
| `AvatarScene_LoadFog` | Loads a lobby scene's light file (data/rom/netwk/ followed by the name scene holds; the function's name says fog, but the code sets a light) and makes its ... |
| `AvatarScene_StepStart` | One step of the 3D lobby's start-up, once a frame as the login finishes (LoginFinish_RunStep); the player sees the music fade, the screen fade in, a loading ... |
| `Avatar_Get` | Returns where a lobby avatar's record is (the eight records are 4,320 bytes each) |
| `AvatarScene_LoadLights` | Loads a scene's light file and adds each of its records (a light: two colours, a direction and two more numbers) to the pool, which it first clears (448 bytes) |
| `Sum` | Adds two numbers |
| `Avatar_LoadAll` | Sets up the lobby's eight avatars once: loads each model and motion table and places them in a row along the x line, 100 game units apart from -400 |
| `Avatar_LoadModelFile` | Loads an avatar's model file from the COMMON folder (a player character by character and costume, or an NPC), unpacks its textures and builds its model and ... |
| `AvatarScene_MoveDebugCamera` | A developer camera: with the camera pad's buttons it moves and turns the lobby camera |
| `Avatar_SetMotion` | Puts the lobby avatar's five animation layers on a new motion |
| `Avatar_HoldAction` | Keeps an avatar's action going for at least 30 frames (1 second): a new request starts it, with sound 0 on its figure; the 1-second timer starts over whenever ... |
| `Avatar_StickToButtons` | Turns the stick into walking buttons for an avatar in the 3D lobby: the stick's heading, taken from the camera's view, against the avatar's facing picks a ... |
| `Avatar_ShowTextLines` | An avatar's talking action: plays its text lines one after another, each drawn centred near the bottom of the screen (350 down, 20 dots high) until its frame ... |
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
| `CharChoice_Build` | Fills the room's character list: each main character the plaza (the lobby area) allows, each followed by its other versions 1 to 4 that the save has unlocked ... |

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
| `show_connection_ended_message` | Shows the message for why the connection ended |
| `route_connection_ended_steps` | Runs the connection ended steps for the reason the player came to front end screen 6 with (the front end's third step counter): 0 to 2 ConnEnded_RunSteps, 3 to ... |
| `ConnEnded_RunSteps` | The connection ended steps for reasons 0 to 2: fades the music out over 16 frames and the screen out over 10, shows the message for reason 1 only (the player ... |
| `ConnError_RunSteps` | The connection error steps for reasons 3 to 7: shows the message, leaves the lobby, closes the socket and waits for the confirm button (reason 7 waits 90 ... |
| `reset_wait_overlay_state` | Restarts the leave steps of ConnectionEnded_RunLeaveSteps: clears their step counter and their caption mark (two bytes of the front end's work) |
| `ConnectionEnded_RunLeaveSteps` | Leaves the lobby, in steps: logs out (reasons 0, 2 and 7) or asks the server to shut the lobby connection (1 to 5; reason 6 skips the request, the connection ... |
| `poll_lobby_network_down` | Returns 1 once the network connection has been taken down (InetDisconnectAll, with the two values the lobby keeps for it), 0 while it is still closing |
| `close_lobby_socket` | Closes the socket (the game's line to the server) and returns 2, the answer the callers pass on as "closed". Called when a connection attempt starts over ... |
| `InetDisconnect_ClearState` | Clears the two values InetDisconnect_Poll gives the disconnect routine (its step and its count), so a disconnect starts from the beginning |
| `InetDisconnect_Poll` | Returns 1 once the lobby's network connection has been taken down (InetDisconnectAll), 0 while it is still closing |
| `InetDisconnect_Start` | Starts the lobby's disconnect task: clears the front end's steps, puts the lobby on its screen 8 (the disconnect screen, InetDisconnect_Run) and clears the ... |
| `InetDisconnect_Run` | The lobby's disconnect screen (lobby screen 8): drops the connection, waits until it is down (InetDisconnect_Poll), and goes on to the account page's way out ... |
| `enter_screen_mode` | Sends the player to front end screen 6, the "connection ended" screens, with the given reason (mode; the reasons are listed at the top of the file): clears the ... |
| `ConnEnded_DrawCaption` | Draws one of the two captions of the "connection ended" screens: "getting ready to disconnect the line" at x 190 when other is 0, else "disconnecting the line" ... |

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
| `start_game_start_screen` | Opens the game start screen (front end screen 5), shown before an online game starts, at its first phase: 0, read the match information; File 1 with the second ... |
| `wait_then_next_phase` | Phase 3 of the game start screen: counts the front end's countdown down, then goes on to the next phase (its first step) with 150 frames (5 seconds) on the ... |
| `run_game_start_screen` | Runs a frame of the game start screen (front end screen 5): its current phase (the front end's first step counter), unless a request to the server is being ... |
| `TakeMatchInfo` | Takes the match information read from the lobby into the front end's list of the match's players (the ID, handle and character details of each), and moves to ... |
| `read_match_info` | Phase 0 of the game start screen: shows message 98 (the "starting" message; its words are in the game's message table), waits 77 frames (about 2.5 seconds), ... |
| `close_intro_message` | Phase 1 of the game start screen: fades the screen out over 10 frames, waits 11 frames, closes the message boxes and ends the movie, waits 3 frames more, then ... |
| `take_match_characters` | Phase 2 of the game start screen: lists each match player's character (an extra character counts as 8: one past the eight main characters) and loads their ... |
| `leave_lobby_for_game` | Phase 4 of the game start screen: leaves the lobby for the game: fades the sound and screen out (10 frames), logs out of the lobby server, then takes the ... |
| `reread_match_info` | Phase 10 of the game start screen: reads the match information again and takes it |
| `leave_lobby_after_reread` | Phase 11 of the game start screen, after the match information was read again: leaves the lobby for the game as leave_lobby_for_game does, with two ... |
| `run_member_notice` | Runs the member notice screen (front end screen 8) a frame at a time: its current step (the front end's first step counter) picks start, show, wait, end, or ... |
| `start_member_notice` | Step 0 of the member notice: moves on a step, stops the music and fades the screen out (in 1 frame) |
| `open_member_notice_text` | Step 1 of the member notice: shows the game's own message 74, or the server's text when the screen was opened with it, and fades in over 10 frames |
| `wait_member_notice` | Step 2 of the member notice: keeps the notice up for 300 frames (10 seconds), or until confirm or cancel is pressed once 76 frames (about 2.5 seconds) have ... |
| `end_member_notice` | Step 3 of the member notice: waits out the 10 frames set before (a third of a second), then closes the notice's windows |
| `leave_member_notice` | Step 4 of the member notice: leaves it for the screen that enters the lobby's levels (front end screen 11) |
| `leave_member_notice_late` | Step 5 of the member notice: does the same as leave_member_notice |
| `open_member_notice_screen` | Opens the member notice screen (front end screen 8) at its first step |
| `reset_to_frontend_mode_11` | Closes the keyboard and goes to the screen that enters the lobby's levels (front end screen 11) |
| `enter_lobby_levels` | Screen 11: asks the server to enter the lobby's levels and acts on the answer: back to the front end's first screen (answer 1), or to the "connection ended" ... |
| `spawn_screen_widgets` | Creates the game start screen's widgets from its widget list |
| `draw_big_text` | Draws text s with its place, x and y, multiplied by 1.25 (the letters' size is not changed); when centred is set it moves it left by half its width (width dots ... |
| `on_match_info_answer` | The answer to the match information request: goes on when it worked; else it marks that the screen failed and reads the server's message |
| `on_logout_answer` | The log-out request's handler (it runs when the server answers): when its answer is still awaited and the player is not on the "connection ended" screen (front ... |
| `on_enter_levels_answer` | The handler of entering the lobby's levels (it runs when the server answers): when its answer is still awaited and the player is not on the "connection ended" ... |
| `reset_card_screen` | Puts a memory card check back to its first step and gets the card jobs ready for the first of the save layouts (the card jobs know several kinds of save file; ... |
| `yn_mc_device_check_all` | Checks the memory card in slot 1, one step a frame: reads it, then watches it |

### [hit_geometry_f1.c](hit_geometry_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `hit_cap_pk` | Makes the working copy dst of capsule src for the touch tests: its two ends and radius, the line from one end to the other (dir), the middle point, and len, ... |
| `hit_sphr_sphr` | Answers 1 when ball (centerA, radiusA) touches ball (centerB, radiusB): when the distance between the centres is no more than the two radii added (compared ... |
| `Capsule_TouchSphere` | Answers 1 when the ball at center with radius sphereRadius touches capsule cap, and puts in out the point on the capsule's surface nearest the ball; 0 when ... |
| `Avatar_UpdateHangingBones` | Moves the four hanging bones of Cindy's avatar when she wears her first costume (other avatars are left alone) |

### [joined_room_screens.c](joined_room_screens.c)

| Function | What it does |
|---|---|
| `dispatch_joined_room_modes` | Runs, once a frame, the joined room's sub-screen (the front end's second number, unk1): 0 the room's own steps, 1 the member page, 6 and 7 the two room pages, ... |
| `Lobby_SubstateDispatch` | Runs the joined room's own step (the front end's second step counter, step2), once a frame: 0 start, 1 fetch the room's details from the server, 2 go on, 3 the ... |
| `JoinedRoom_Begin` | Starts the joined room: clears the cursors and the page's pictures and goes to the next step |
| `refresh_joined_room_directory` | Fetches the room's details from the server, a step a frame (step3): the plaza's room names, who is in each room, how to join, how many players, the time left, ... |
| `Screen_AdvanceStep` | Goes to the next step (step2) and starts it at its first sub-step |
| `service_room_ready_menu` | The room's "ready" question, once a frame (Lobby_SubstateDispatch's step 3) |
| `JoinedRoom_AskMatchEntry` | Asks the server to enter the room's match, and goes to the next step, which waits for the answer |
| `JoinedRoom_WaitMatchEntry` | Waits for the server's answer to entering the match; then goes on to the member screen with its four cursors cleared (the record page, the shown line and two ... |
| `RoomMembers_RunScreen` | The room's member screen, once a frame: the room's summary, or each member's details and play record |
| `RoomListMenu_RunF2` | File 2's room menu (File 1's is RoomListMenu_Run), once a frame: a row of choices, with two more beside the last |
| `func_005B2660` | Cancels the room's match entry: asks the server, waits for the answer, then after 11 frames (10 down to below 0, about a third of a second) leaves the room |
| `Room_ShowMessageThenLeave` | Shows the server's message for 77 frames (about 2.5 seconds; the count runs from 76 to below 0), then asks to leave the room and waits for the answer |
| `enter_room_leave_flow` | Starts leaving the room (step2 8): with again 0 at its sub-step 2, with again 1 from the start (and the work's request mark set to 1) |
| `init_handoff_frontend_14` | Opens front end screen 14 (12 in File 2), the hand-over screen before a match, from the start: clears its steps and the member list, resets the background, and ... |
| `Room_RequestTiming` | Asks the server to enter the annex (Annex_RequestEntry; the server's area for a match about to start) and takes the timing value its answer brings; clears the ... |
| `Room_FillOwnRecord` | Finds us among the room's four members and fills our own record with our name and our match data (the 2,048 bytes of the player's own game record that ... |
| `Room_SendMatchData` | Sends our match data (2,048 bytes: the player's own game record) to the other members, 64 bytes at a time (each piece a "chunk"), one sub-step a frame (unk12) |
| `func_005B3DB0` | The server's answer about the room's time left: on success it reads the time left for the floor; on failure it sets it to 0 |
| `AnnexCount_OnResult` | The server's answer about how many players are in the annex (the server's area for a match about to start): on success it keeps the count; on failure it sets ... |
| `complete_handoff_exit` | The server's answer to leaving the hand-over screen (request 34): opens the plaza list (on the floor kept at the match's end) and clears the member list |
| `RoomDetail_Build` | Builds the pictures of the joined room's page (the room's detail page after choosing a room): its text, its menu and cursor, its two side panels (a picture and ... |
| `Widget_PickPicture` | Picks a side panel's picture, from four: lit or dark (whether the chat line has the focus), and which of the two panels it is (the widget's number, 0 or 1): ... |
| `pad_name_to_36` | Copies a name into a 36-character line, padded with spaces, so the figures after it line up |
| `PlayRecord_FillPage` | Writes one page of the shown member's play record into the record list (the lines draw_scrolling_name_list shows), as lines of text; each section has a heading ... |
| `emit_display_list_line` | Adds one line (its colour and text) to the record list, counts it and answers where the next line goes (each line takes 128 bytes) |
| `draw_scrolling_name_list` | Draws up to nine lines of the record list, from the first one shown (the list's scroll place), each in its colour, 18 dots high, 20 dots apart from 146 down |
| `set_screen_page_7` | Opens room page 7 (the joined room's sub-screen 7) from its start |
| `set_screen_page_6` | Opens room page 6 (the joined room's sub-screen 6) from its start |
| `restore_frontend_after_member_modes` | Goes back from the room pages to where they were opened: on front end screen 12 (File 2's room screen) to its step 3, with the cursor back on the member; on ... |
| `Widget_SpawnPicture` | Takes a free picture slot (a widget), shows it with picture id and answers it, or nothing (0) when none is free |
| `JoinedRoom_BuildWidgets` | Builds the pictures of a room page |
| `func_005BB050` | Draws one line of a room page's player list: the player's handle (the name they chose) and ID, then the scenario they picked and its difficulty (or the ... |
| `JoinedRoom_DrawText` | Draws a room page's text: the headings, the plaza's name and rule, each room with its chosen member, and the chosen character's name |
| `func_005BB280` | Shows the picture of the scenario this member picked (the "random" picture for a random pick) at the place's spot, or hides it when the place is empty |
| `ScrollBar_Place` | Sizes and places a list's scroll bar at 576 across and 238 down, 16 dots wide (picture 102 in File 1, 106 in File 2, drawn at its own size, mark 0x200): it ... |
| `Chat_AppendChunk` | Takes a received piece ("chunk") of another member's match data and adds it to that member's record (found by name) |
| `draw_room_time_or_short_time_warning` | Draws the room's time left (minutes and seconds, up to 99:59) with its label |
| `MemberList_DrawTexts` | Draws the member screen's text, once a frame: the plaza's player count and name (File 1 also how many members are marked: each member's record, 157 bytes apart ... |
| `func_005BAF50` | Draws the lines of a tab's caption (from the pages' text tables, one list per tab) |
| `RoomPrompt_Run` | Runs one of the two room pages (6 or 7), once a frame |

### [joined_room_screens_f1.c](joined_room_screens_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RoomListMenu_Run` | The joined room's menu |
| `init_joined_room_frontend_plain` | Opens front end screen 4 (the joined room's screen): clears its sub-screen and steps and the member list, resets the background, and sets five values of the ... |
| `dispatch_handoff_frontend` | Runs the hand-over screen each frame: the sub-screen the front end is on (0 its phases, 1 the member page, 2 the user search), then sends the match data while ... |
| `dispatch_handoff_phases` | The screen between the online lobby and the start of a game, one frame at a time |
| `Annex_RequestLists` | Asks the server for the room's member list and player count, waits for both answers and moves the hand-over screen on |
| `MemberView_Step` | Moves the shown member with the page buttons on the room's pages: the previous-page button (0x800) to the member before, the next-page button (0x400) to the ... |
| `build_joined_room_summary` | Builds the joined room's page in its member view: the member list's text (on picture 51, the list's frame), the menu (four entries when the player can join, ... |
| `build_joined_room_detail_panels_and_menu` | Builds the joined room's page in its detail view: like build_joined_room_summary, with the member list's second text (channel 1), the two marks beside the ... |
| `MatchDetails_Build` | Builds the match details page of the hand-over screen: the member list's text, the two panels' marks and the three-entry menu |
| `select_preview_icon` | A widget task: shows the picture for the room's entry at the bottom of the room's detail page |
| `reset_frontend_phases_and_set_mode_two` | Switches the front end to its sub-screen 2 (the user search) and clears its four step counters |
| `set_screen_page_1` | Switches the front end to its sub-screen 1 (the member page) and clears its four step counters |
| `MemberMark_Place` | A widget task: places the mark beside panel w[2] of the room's detail page (a table gives each place, in screen dots) |
| `RoomDetail_DrawText` | A widget task: draws the text of the room's detail page each frame: the title with the room's player count, the heading, the two name lines with the names ... |

### [list_line.c](list_line.c)

| Function | What it does |
|---|---|
| `UserList_DrawLine` | UserList_DrawLine: draws one line of the friend list on a lobby screen |

### [list_scroll_f1.c](list_scroll_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `PagedList_Scroll` | PagedList_Scroll: scrolls a long list on a lobby screen, one frame at a time |

### [lobby_dialogs_f2.c](lobby_dialogs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgDialog_DrawCaptions` | Widget task: draws the two captions under a list (two fixed texts of the lobby's text table, 18 dots high, at 44 and 230 across) while the dialog's page is 0 ... |
| `Mailbox_StepList` | Moves the cursor over the mailbox, a frame at a time: rows 0 to 7 are the received mails, 8 "write mail" and 9 "user search". Confirm on a mail opens its menu ... |
| `Mailbox_StepMessageMenu` | The menu on the mail chosen: 0 blocks the sender (state 7), 1 replies (a new mail to the sender, after 8 frames, about a quarter of a second), 2 adds the ... |
| `MsgDialog_TakeResult` | Waits for the server's answer to the dialog's request (kept in w->unk1044, 0 until it comes), then picks the next step and sound: 1 is a failure (step 4, with ... |
| `MsgDialog_ShowResult` | Shows the dialog's result message: waits the timer out, shows the message for 136 frames (about 4.5 seconds), closes it and goes back to the dialog's state 1 |
| `Lobby_FindBlocker` | Says what stops the player entering the chosen lobby: 0 nothing; 1 no tries left; 2, 3 or 4 a lobby kind that one of the player's options (an option value 0, 1 ... |
| `MsgDialog_PlaceFrame` | Widget task: places the frame around the dialog's chosen line (x 40, or 256 for line 3; the height from a table of the lines' rows) and picks its picture (257, ... |
| `MsgDialog_DrawButtons` | Widget task: draws the two button captions at the foot of the screen (two fixed texts of the lobby's text table, 408 down, 18 dots high) until the front end ... |
| `FriendList_StepQuestion` | The yes/no question when the player picks who a mail goes to: "choose from the friend list?" by what the answers do (message -81; its words are in the game's ... |
| `FriendPicker_Step` | The list of friends to pick from, a frame at a time |
| `Room_StepLeave` | Screen step: asks the server to let the player leave the room (request 25, which wait_request_or_leave waits for), waits for the answer, then goes back to the ... |

### [lobby_entry_f2.c](lobby_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_StepEnter` | The lobby entry screen's step: asks the server for the plaza list, enters the lobby (the first floor the server's floor order gives), shows the server's ... |
| `Notice_StepCountdown` | Notice step 0, the server's notice with a countdown: closes any box and the on-screen keyboard, shows the notice's text in box layout 1, and once it is up ... |
| `Notice_StepConfirm` | Notice step 1: waits for the confirm button under a "press the button" line, then after 7 frames (the count runs from 6 to below 0, about a quarter of a ... |
| `Download_StepFiles` | Download step 0: asks the server for the files (they land in the level-script memory, 8,448 bytes in), waits for them, keeps them (Download_KeepFiles), then, ... |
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
| `MemberList_ShiftShown` | Moves the room's member details to the next or the previous member with the page buttons: the previous-page button goes back to the member before, the ... |
| `LobbyPage_Reload` | Loads the lobby's web page again in the built-in web browser, one step a frame, and starts the front end again once it has loaded |

### [member_leave_f1.c](member_leave_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Room_TakeJoiner` | A player asks to join the room the player is in: when a member already plays the same character, the room's maker tells the joiner 1 (refused); otherwise it ... |
| `Room_RemoveLeaver` | A player left the room the player is in: takes them off the member list, moving the ones below up a place |

### [msg_lines_f2.c](msg_lines_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgText_DrawLine` | MsgText_DrawLine: writes one line of a message at a place on screen |
| `MsgText_DrawCentred` | MsgText_DrawCentred: writes several lines of a message, each centred on the screen, 20 dots apart |

### [player_slot_details.c](player_slot_details.c)

| Function | What it does |
|---|---|
| `PlayerSlot_DrawDetails` | Draws one player's card text on the game start screen, every frame while the screen is up (a widget: a small object the screen runs each frame; w->index is the ... |

### [plaza_and_lobby_lists_f2.c](plaza_and_lobby_lists_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_Open` | Opens the plaza list (screen 1) at its "enter the chosen plaza" step, with cls (the plaza the player came back to, counted from 1) as the chosen plaza, and ... |
| `PlazaList_RunStep` | Runs one frame of the plaza list by passing it to PlazaList_Step |
| `PlazaList_Step` | Runs one frame of the plaza list, by its step: 0 ask the server for the plazas, 1 the player chooses one, 2 enter a lobby, 3 enter the plaza already chosen |
| `PlazaList_StepRequest` | The plaza list's first step: empties the plaza and lobby records and the chosen plaza, lobby and room, then asks the server for four things about every plaza: ... |
| `PlazaList_TakeAnswer` | Takes the server's answer with the plazas: numbers each plaza from 1 and copies its status, player count, name and explanation into the game's plaza records, ... |
| `PlazaList_TakeEntryAnswer` | Takes the server's answer to entering a plaza: when it worked, opens the plaza menu, the screen with that plaza's lobbies (init_dir3_room_frontend); when ... |
| `LobbyList_TakeAnswerTexts` | Takes the server's answer with the lobbies: numbers each lobby from 1 and copies its status, player count and explanation into the game's lobby records, then ... |
| `PersonalData_Open` | Goes to the personal data screen (front end screen 7, where you edit your own details), at its first step |
| `PlazaScreen_Open` | Goes back to the plaza menu (front end screen 2) with the cursor on a saved row (a byte next to the user search's results; what writes it is not found yet), ... |
| `PlazaExplain_Draw` | Draws the explanation of the plaza the cursor is on, at 40, 350 on the screen (in dots from the top left), and sets the widget's picture to number 310 (0x136) ... |
| `PlazaList_Restart` | Puts the plaza menu (front end screen 2) back to its first step: restarts the background exchange with the server and empties the chosen lobby and room, the ... |
| `LobbyList_TakeAnswer` | Takes the server's answer with the lobbies: numbers each lobby from 1 and copies its status, player count and name into the game's lobby records, then moves ... |
| `PlazaMenu_StepChoose` | The plaza menu's cursor |
| `Lobby_LeaveForChosen` | Counts the dialog's timer down one frame (it counts frames, 30 a second), and when it runs out closes the chat window and leaves for where the user you are ... |
| `Lobby_EnterChosenClass` | Asks the server to enter the plaza of the user you are joining, and their lobby when it is lobby 1 (for a lobby above 1 it asks for the plaza alone, as ... |
| `Lobby_TakeEnterAnswer` | Takes the server's answer to entering the joined user's plaza and lobby |
| `LobbyListScreen_Open` | Opens the automatic room choice (front end screen 14), where the game finds a room for the player: restarts the background exchange with the server, empties ... |
| `Room_StepEnterPickedLobby` | Asks the server to enter the lobby the automatic room choice picked (awaited request 5), then waits for the answer (LobbyEnter_TakeAnswerF2) |
| `RoomEntry_Run` | Runs the automatic room choice's room stage, by its step: 0 fetch the room list, 1 pick a room for the player, 2 make a room and enter it, 3 make the automatic ... |
| `RoomList_Open` | Asks the server about the lobby's rooms (up to thirty) and waits for the answer (PlazaList_OnResult takes it) |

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
| `PlazaList_StepChoose` | The plaza list's choosing step, run every frame while the list is up: the player moves the cursor over the ten plazas (two columns of five) and picks one; ... |
| `PlazaList_CheckEntry` | Checks whether plaza n (counted from 0) may be entered, one step a frame |

### [plaza_list_f2.c](plaza_list_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_StepEnterChosen` | The plaza list's entering step, run every frame once a plaza is chosen (PlazaList_Open sets this step when the player comes back from a game): reads the plaza ... |
| `PlazaList_Build` | Makes the plaza list screen's widgets: the scrolling backdrop, the bar behind the chosen row, the two cursor lines, a highlight and a row for each plaza, the ... |
| `PlazaList_DrawRow` | Each frame: draws one plaza's row: its name, its rank text and how many players are in it (at most 9999) |

### [plaza_menu_f2.c](plaza_menu_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_TakeChoice` | Acts on the plaza menu's choice: row 0 asks the server to enter the first lobby (step 4); the other lobby rows open the automatic room choice ... |
| `PlazaMenu_Build` | Makes the plaza menu's widgets: three that share PlazaMenu_DrawPlayerCounts (number 0 draws the player counts and the chat rows, number 1 a picture, number 2 ... |
| `PlazaMenu_DrawPlayerCounts` | Widget task: widget 0 draws the plaza's two player counts (the two the server keeps for the plaza; what each counts is not known yet) and the chat rows; widget ... |
| `PlazaMenu_DrawLobbyTab` | Widget task of the menu's twelve tabs |
| `FriendMarks_Update` | Moves the friend marks (50, each with its own frame count) to their friend's new place in the friend list, drops the marks of friends no longer there, and ... |

### [plaza_select_f2.c](plaza_select_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_StepEnter` | PlazaMenu_StepEnter: the step that opens the plaza menu, the screen inside a plaza that lists its lobbies |

### [plaza_table_f2.c](plaza_table_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaTable_Get` | Answers where one of the plaza settings tables is: 0 the live one, 2 the saved copy (the game keeps both in a small list) |
| `PlazaTable_GetKind` | Answers plaza i's kind (byte 0): 2 its game files are on the hard disk, 1 on the disc, so entering it may ask to switch (PlazaList_CheckEntry) |
| `PlazaTable_GetScenarioMask` | Answers the first mask of plaza i's allowed scenarios (a 4-byte number, one switch per scenario) |
| `PlazaTable_GetScenarioMask2` | Answers the second mask of plaza i's allowed scenarios (a second 4-byte number, one switch per scenario) |
| `PlazaTable_GetCharacterMask` | Answers plaza i's allowed characters as a mask (one byte: eight switches, one per character) |
| `PlazaTable_GetNpcMask` | Answers where plaza i's allowed NPCs (characters the game plays) are: a mask of 16 bytes, room for 128 switches, one per NPC. Runs when the character choice is ... |
| `PlazaTable_GetEntryBar` | Answers plaza i's play limit (byte 1; 0 is none): a number naming a limit on how many games a player may start there |
| `PlazaTable_GetByte2` | Answers byte 2 of plaza i's entry: the tries its play limit allows, which become the player's tries left when the limit is new to the player |
| `PlazaTable_GetName` | Answers plaza i's name |
| `PlazaTable_GetTrailingByte` | Answers the fourth byte after the ten entries (603 bytes into the table) |
| `PlazaTable_IsChanged` | Answers 1 when the live plaza settings differ from the saved copy in any entry or in the first three bytes after the entries, else 0 |
| `PlazaTable_IsEntryChanged` | Answers 1 when plaza i's live entry differs from the saved one in any field, else 0 |

### [room_entry_f2.c](room_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UserSearch_Close` | Closes the user search and goes back to the page it was opened from: to that page's start (how 0), or to its step 0, part 6 (how 1; the room page, ... |
| `RoomEntry_Restart` | Takes the player back into the automatic room choice's room stage (step 3): when how is 0, at part 3 (Room_StepLeave, leaving the room); else at part 2 (going ... |
| `Room_RunWaiting` | Runs the part of waiting in a room that w->step2 says: 0 read the room's members from the server, 1 the start choice (only while the chat line is not in use: ... |
| `func_005D2B80` | Does nothing (empty in the original) |
| `func_005D2B90` | Does nothing (empty in the original) |
| `Room_TakeEnterLevelsAnswer` | Takes the server's answer to going back to the plaza (awaited request 0x23, sent by Room_StepReturnToPlaza, which asks to enter only the plaza level; hence the ... |
| `Room_UiBuildTasks` | Makes the automatic room choice's widgets (small tasks that draw a part of the screen each frame): the heading and the name of the player's pick (picture ... |

### [room_header_f2.c](room_header_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_header_label` | draw_header_label: draws the heading at the top of a lobby screen |

### [room_join_and_create_steps.c](room_join_and_create_steps.c)

| Function | What it does |
|---|---|
| `FrontEnd_ResetToSecondScreen` | Goes back to the plaza menu (front end screen 2, the screen with the plaza's lobbies) at its first step: restarts the background exchange with the server and ... |
| `FrontEnd_GoToScreen2` | Goes to the plaza menu (front end screen 2) at its first step, and copies a saved row (a byte next to the user search's results) into another work byte for the ... |
| `PlazaMenu_RunSteps` | The menu inside a plaza, run every frame while it is up (FrontEnd_RunSecondScreen) |
| `FrontEnd_RunSecondScreen` | Runs the plaza menu screen (front end screen 2) for one frame, unless a request from the server needs the screen first (FrontEnd_HandleRequests): the page the ... |
| `select_room_status_route` | The room list's choosing step: the player moves the cursor over the lobby's rooms (five rows shown) and confirm picks one, noting it as the chosen room |
| `RoomEntryScreen_Run` | The room making screen: the player sets the new room's name, password and rules before making it |
| `RoomSearch_EditText` | Opens the on-screen keyboard on the room name (up to 20 letters) or the password (up to 8), whichever the cursor is on, runs it and goes back to the room ... |
| `Room_Make` | Makes a room: sends our short record, sets the room's settings (where the game files are played from and the scenario, plus, in the lowest byte, a number kept ... |
| `RoomSearch_UpdateRanges` | Sets which choices each of the room's rule rows (on the room making screen) may take: first every choice of the row, then the choice picked in one row may ... |
| `RoomSearch_StepChoice` | Moves the choice of rule row n one place left or right, with the move sound; past either end of the row's allowed choices it wraps round to the other end |
| `dispatch_room_join_frontend_seven_phases` | Runs the joining steps for the room the player picked, by step2 (byte 0xF of the work): 0 the chosen room's page, 1 the character choice, 2 the password entry, ... |
| `ChosenRoom_Open` | The chosen room's page: builds the character choices, keeps the chosen room's name, its password mark and its record number (the lowest byte of its settings) ... |
| `CharChoice_Run` | The character choice when entering a room |
| `lookup_id_to_byte` | Finds a character's id in the game's table of character ids (the table ends with id 999; its ids are kept one less) and answers the number stored beside it, ... |
| `wrap_index_mod` | Keeps a list position inside a list: o is the list (its length is at byte 0xA), i a position |
| `RoomJoin_EnterText` | Joining step 2, the password: when the chosen room needs a password (its password mark), the player types it, up to 8 letters, on the on-screen keyboard (into ... |
| `Room_Enter` | Enters the chosen room: sends our short record, asks to enter and waits up to 1,800 frames (1 minute) for the answer; a refusal asks to leave the room, then ... |
| `check_room_scenario_matches` | File 2's check of the chosen room before it is entered: when the room is no longer open, the leave steps (step2 4); else the next step |
| `check_room_mode_compat` | Checks where the chosen room's players play the game files from (its settings: 0x10000 the disc, 0x20000 the hard disk) against this console (2: from the hard ... |
| `confirm_resident_mode_switch` | Asks yes or no before entering a room whose players play from the other place (disc or hard disk), then switches where this console reads the game files from ... |
| `guard_selected_room_status` | Checks the chosen room is still open (its status is 3 or 4) |
| `dispatch_room_leave_modal` | Runs the room list's leave steps, by step2 (byte 0xF of the work): 0 shows the server's message and asks to leave the lobby; 1 shows a message and goes back; 2 ... |
| `schedule_leave_after_error` | Shows the server's message in a message box for 47 frames (about a second and a half), then asks the server to leave the lobby and waits for the answer |
| `acknowledge_room_error` | Shows a message until the player presses confirm or cancel: the server's own message when the message number is 0x14, else that ready-made message |
| `Room_LeaveAfterError` | Shows the server's message for 47 frames (about a second and a half), then asks the server to leave the room (not the lobby, as schedule_leave_after_error ... |

### [room_join_and_create_steps_f1.c](room_join_and_create_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FrontEnd_RestartSecondScreen` | FrontEnd_RestartSecondScreen: sends the player back to the start of the plaza menu (front end screen 2, the screen inside a plaza), as if just arrived |

### [room_label_tables_f1.c](room_label_tables_f1.c)

**File 1 only.**

### [room_list_and_entry_widgets.c](room_list_and_entry_widgets.c)

| Function | What it does |
|---|---|
| `alloc_room_browser_rows` | Builds the room list's widgets: the frame, then for each of the five rows its three pieces (see below), its password marker and its scenario picture; the ... |
| `RoomList_DrawRow` | Draws one row of the room list (channel 0), or its highlight (channel 1) |
| `update_room_scenario_icon` | The scenario picture beside a room's record name in the list, picked by the room's scenario (bits 20 to 23 of its settings) |
| `RoomList_RowMarkerWidgetCb` | RoomList_RowMarkerWidgetCb ("Cb", callback: a function the screen runs for this widget every frame) |
| `consume_room_browse_results` | Takes the server's answer to the room list request (cnLBS_Read_RoomAllocation) |
| `spawn_room_entry_widgets` | Builds the room entry dialog's widgets for one page (kind 0 to 3): the frames and pulsing arrows of its fields, or for kind 3 the three buttons (the third ... |
| `show_widget_and_reset_slide` | Shows the widget, clears one widget word (unk30) and sets another (unk34) to -26; what the two do is not known yet |
| `place_scenario_icon_in_config` | Places the scenario picture of the chosen record after its name on the room settings page; hidden when no record is chosen, or while the mode number in the ... |
| `draw_room_entry_page` | Draws the room entry dialog's page each frame: the room name and password (with blanks while empty), each rule and its choice, the chosen record, the chosen ... |
| `place_room_config_field_frames` | The room entry dialog's frames, by the widget's channel: 0 the frame on the room making screen's cursor line (its lit copy pulses); 1 the chosen character's ... |
| `RoomEntry_PulseArrows` | The two arrows beside the room entry dialog's current line, fading in and out: their see-through level follows a sine wave, up and back in 32 frames (about a ... |
| `MemberIcon_Show` | Shows the picture of the character a member picked (a fixed picture for an extra character), or hides it when the slot is empty |
| `RoomSummary_DrawTexts` | Draws the room summary's texts, by the widget's kind |
| `place_scenario_icon_in_summary` | Places the scenario picture of the chosen record after its name on the room summary page; hidden when no record is chosen, or while the mode number in the ... |
| `CharChoice_Build` | Lists the characters a player can pick for a room: the eight characters, each followed by its unlocked costumes (up to two), then the unlocked extra characters ... |
| `lookup_id_to_index` | Finds a character id in the character table (ids are kept plus 1) |

### [room_list_and_entry_widgets_f1.c](room_list_and_entry_widgets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Screen_BuildKindWidgets` | Builds the widgets of front end screen kind from its table (each row: picture, place, task), then adds the screen's heading (heading kind 0xD) and turns on the ... |
| `func_005AB360` | Starts the blinking arrow widget (BlinkArrow_Run) with picture 0x39 |
| `BlinkArrow_Run` | The arrow that tells the player a message is waiting: while the front end's "message waiting" mark is set it flips between pictures 0x39 and 0x3A every 13 ... |
| `MemberList_BuildWidgets` | Builds the member list screen's widgets: its three text widgets, the menu, a caption, the blinking arrow, the header and the chat row markers |
| `MemberList_DrawWidgets` | The member list's widgets, each frame |

### [room_list_records_f2.c](room_list_records_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_ReadPlayerCounts` | Reads the two player counts the server keeps for plaza number room (counted from 1; what each count is is not known yet) into score[0] and score[1], each ... |
| `RoomScreen_NoteUpdate` | Handles news kind 1 (a member joined, or room data arrived): in a room (screen 4) or the automatic room choice (screen 14) it sets the "hold the server's ... |
| `PlazaRecord_ReadPlayerCount` | Handles news kind 0xF: copies the players-in count of the plaza it names into that plaza's record |
| `LobbyRecord_ReadPlayerCount` | Handles news kinds 0x14 and 0x15: copies the players-in count of the lobby it names into that lobby's record |
| `RoomRecord_ReadName` | Handles news kind 0x18: copies the name of the room it names into that room's record (its name starts 24 bytes in) |
| `RoomRecord_ReadStatus` | Handles news kind 0x1A: copies the status of the room it names (a number for waiting, playing and so on) into that room's record |
| `RoomRecord_ReadPlayerCount` | Handles news kind 0x19: copies the players-in count of the room it names into that room's record |
| `RoomRecord_ReadPasswordInfo` | Handles news kind 0x1E: copies the password mark of the room it names (whether the room needs a password) into that room's record |
| `PlazaScreen_TakeNotice` | Handles news kind 9 on the plaza menu (screen 2): the first time it comes (a "notice taken" mark in the front end's work is still 0; this sets it), it copies ... |
| `RoomScreen_ReadJoinCount` | In a room (screen 4) or the automatic room choice (screen 14), copies the two counts of players entered for the match in the room the server named last into ... |
| `Panel_StartRow` | Starts a widget (a small task that draws one part of the screen each frame) that draws the caption line, the line of help under a menu, for the row the cursor ... |
| `RoomScreen_DrawCaption` | Runs every frame for the widget Panel_StartRow made: draws the caption line for the row under the cursor (row 0 when there is no cursor), at caption place 5 |

### [room_make_and_enter_f2.c](room_make_and_enter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Room_StepMakeAndEnter` | Enters the waiting room the automatic room choice picked (QuickEntry_PickRoom chose it and noted it as the chosen room), every frame while it runs (step 2 of ... |

### [room_page_f2.c](room_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_Return` | Goes back to the plaza menu at its step 3 (re-entering the lobby's levels, FrontEnd_RunFirstStep) and closes every message box; how 0 starts that step at its ... |
| `PlazaMenu_Run` | Runs the menu inside a plaza (choose a lobby, mail, friends, players, search), a frame at a time: 0 enter, 1 choose, 2 act on the choice, 3 enter the lobby's ... |
| `unused_screen_check` | The answer callback of the plaza's request for its players (cnLBS_Read_PlazaJoinUser, plaza_select_f2.c): it does nothing with the answer |
| `Levels_TakeEnterAnswer` | Takes the server's answer to entering the plaza and lobby levels (awaited request 8): goes on to the next part of the step and notes the result for it (1 it ... |
| `PlazaMenu_StepEnterFirstLobby` | Menu row 0: asks the server to enter lobby 1, the plaza's first lobby (awaited request 5) |
| `PlazaMenu_TakeLobbyEntryAnswer` | Takes the server's answer to entering a lobby (awaited request 5): when it worked, opens its room list; when not, goes back to the plaza menu's start and ... |
| `Panel_Setup` | Widget task: places the left (index 0) or right panel (pictures 0x10B and 0x10C) at x 24 or 128, y 320 (dots); the left one shows only while no room is chosen |
| `Match_TakeEntryAnswer` | Takes the server's answer to leaving the room (awaited request 0x14, sent with Room_RequestLeave by Room_Enter and Room_StepMakeAndEnter): when it worked, goes ... |
| `RoomScreen_Run` | Runs the room page (screen 12), a frame at a time, unless a request from the server or another player needs the screen first (FrontEnd_HandleRequests): its own ... |
| `Room_SubpageDispatcher` | Runs the part of the room page it is on: 0 ask the server for its timing value and clear the four members' records, 1 ask for the members, 2 fill in the ... |
| `RoomPage_StepAskMembers` | The room page's second part: asks for the four slots' players and the player count, waits 16 frames (about half a second) and goes on to the next part |
| `RoomSlots_TakePlayers` | Takes the server's list of the four slots' players: clears the room's member list, then for each slot reads the member into the front end's work and copies ... |
| `RoomSlots_DrawMark` | Widget task: places the member list's cursor mark (channel 0) or its scroll bar (any other channel), at places from a small table of the main program |
| `RoomIcon_SetLabel` | Widget task: picks the label picture of the chosen room's entry: for a scenario entry (kind 0), the picture from a table of label pictures, by the entry's id ... |
| `MemberPage_Open` | Makes the member page the screen's page, from its first step |
| `MemberPage_Run` | Runs the member page: step 0 fills the list from the chat's members; step 1 runs it until the player closes it (MemberPage_AddFriends answers 0), then goes ... |
| `use_one_try` | Takes one off the player's tries left for a plaza's play limit (some plazas limit how many games a player may start there) |

### [room_slots_f2.c](room_slots_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomSlots_DrawMember` | Widget task: draws a heading at (160, 176) and, at (284, 196), the name of the entry the player picked from the pick list (CharChoice_Build's list of ... |
| `RoomSlots_DrawBlinkMark` | Widget task: a mark that blinks, at (256, 192) on channel 0 or (360, 192) on the other |
| `RoomSlots_Build` | Makes the room screen's three slot widgets (their pictures and places from two small tables) and then its two count widgets, once per visit (a "room slots ... |
| `RoomSlots_DrawSlot` | Widget task of one of the three slots |
| `RoomSlots_DrawCount` | Widget task of the counts: widget 0 is a blinking mark on the next free place, 70 dots apart (hidden once 4 or more players have entered for the match; its ... |
| `RoomSlots_Blink` | Moves a widget's blink on one frame: its see-through level follows a sine wave from 0 up to 255 and back in 32 frames (about a second); setting the widget's ... |

### [room_steps_f1.c](room_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Room_EnterScreen` | Opens the room screen (screen 4) for the chosen room (gLobbyFloor) and asks the server for five of its lists: the members, the players, the time left, who has ... |
| `Room_RequestLists` | Goes to the room screen's second part (step 2) and asks the server again for four of the room's lists: the members, the players, the time left and who has ... |
| `QuickEntry_PickRoom` | The quick entry's choice of room, made for the player |
| `SavedMembers_StepDelete` | The friend list's "delete this friend?" question |

### [room_steps_f2.c](room_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyList_DrawCursor` | Widget task: the cursor over the plaza menu's rows, placed on the chosen row (at places from a table, one per row); a second widget (index not 0) is its glow, ... |
| `RoomList_Enter` | Opens the room list screen (screen 3) with the cursor on room n (counted from 1; 0 or less is room 1), with the keyboard closed and the list cleared |
| `Room_EnterScreen` | Opens the room screen (screen 4) and asks the server for the chosen room's members, its player count, its time left, the match's entries and the room's join ... |
| `MsgTarget_StepNameEntry` | Runs the on-screen keyboard for a message's "to" id, a frame at a time, while the player writes a mail and types who it goes to (Recipient_TypeId) |
| `LobbyList_StepChoose` | The automatic room choice's first stage: the player picks a character from the character list (CharChoice_Build filled it when the screen opened, ... |
| `QuickEntry_PickRoom` | Picks a room for the player by itself (quick entry): first a waiting room (status 3) not tried yet that fits where the game's files are played from (the ... |
| `Room_StepReadMembers` | Screen step: asks the server, one answer at a time, for the chosen room's members and name, its player count and the match's entries, then sets the room's ... |
| `Room_StepStartChoice` | Screen step: a two-way choice in the room, with the room's slots drawn (RoomSlots_Build) |
| `Room_StepReturnToPlaza` | Screen step: goes back from the room to the plaza: asks the server to enter only the plaza level (awaited request 0x23) and follows its answer: when it worked, ... |
| `Room_RequestLists` | Moves to the room screen's step 3 and asks the server again for the room's members, its player count, its time left and the match's entries |

### [scenario_pick_f2.c](scenario_pick_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ScenarioPick_Fill` | ScenarioPick_Fill: works out which scenarios (levels) the player may choose for an online game, and puts the cursor on the first |

### [search_cursor.c](search_cursor.c)

| Function | What it does |
|---|---|
| `RoomSearch_SettleCursor` | RoomSearch_SettleCursor: on the room making screen, moves the cursor past the lines that cannot be chosen |

Made by `tools/signs.py`.
