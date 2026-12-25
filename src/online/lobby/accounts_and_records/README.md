# Accounts and records

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **accounts and records**

**This folder:** Accounts, players' records and results.

## How it works

- The player's online accounts and their records.
- The account screens build a list of up to ten accounts to choose from; the chosen one's settings are used to log in.
- Lobby servers that failed are kept in a tried list, so the next try picks another.
- Leaving asks "leave?" with Yes and No (the game's ready-made message 33).

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [account_list_marker_f1.c](account_list_marker_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `switch_account_marker` | switch_account_marker: picks the picture for the marker beside the chosen account in the lobby's account lists |

### [account_page_f2.c](account_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AccountPage_Draw` | AccountPage_Draw: draws the page that shows one of the player's online accounts |

### [account_screens.c](account_screens.c)

| Function | What it does |
|---|---|
| `cnLbc_Init_NgServerId` | Forgets which accounts have been tried already: clears the tried list (gBadLobbyServers: the lobby servers that failed, "Ng" in the name being "no good"), its ... |
| `AccountList_Build` | Builds the list of up to ten accounts (D_008B8FD0) that the account screens choose from, as they open (AccountScreens_FirstState) |
| `AccountList_ChooseCurrent` | Makes the account the list's cursor is on (entry D_008B90A4 of the list) the chosen one, with its settings text (into D_008B90AC), and returns 1 |
| `AccountScreens_Restart` | Starts the account screens again from their first state: clears their state and makes the lobby show them (lobby screen 7, the account screens, ... |
| `arm_screen_state1_mode7` | Starts the account screens again at state 1 (the next account) and makes the lobby show them (lobby screen 7, the account screens; "mode7" in the name) |
| `AccountPage_StartSecondMode` | Starts the account web page in its second mode: the support page (the browser's "keep account" setting, gBrowserKeepAccount, is 2) |
| `set_substate5_with_val` | Sends the account screens to state 5 (leave), with v as the reason: 0 the connection failed, 1 the player did nothing for too long, 2 no account is left |
| `AccountScreens_FirstState` | State 0 of the account screens, as they open |
| `MailScreen_NextAccount` | State 1 of the account screens: moves on to the next account after one failed, by why the screens opened: tries the next account, opens the account menu when ... |
| `AccountScreens_NextAndWait` | State 2 of the account screens: moves to state 3 and starts the count of frames the player may do nothing |
| `AccountScreens_RunMenu` | State 3 of the account screens: runs the account menu |
| `AccountScreens_OpenPage` | State 4 of the account screens: once the fade has ended it stops the film and the music, clears the widgets (the small screen parts) and starts the account web ... |
| `AccountScreens_Leave` | State 5 of the account screens: leaves them |
| `AccountFolder_RunMenu` | The account menu's list: up and down move the cursor through the accounts; confirm (0x20) opens the chosen one when its total is not 0 (else a refusal sound); ... |
| `confirm_leave_account_menu` | The question "leave?" with Yes and No (the game's ready-made message 33, 0x21), before leaving the account menu: Yes leaves (the list then answers -2), No or ... |
| `build_menu_node_list` | Makes the account menu's widgets (the small screen parts that draw and run it) from their table (D_005E9C90, which ends at an id below 0), then the screen ... |
| `register_render_callback` | Makes the widget that draws the account page (AccountPage_Draw): it hands the drawing function to the widget code, which then calls it once a frame ("register ... |
| `AccountPage_Draw` | Draws the page of the account the menu's cursor is on: one of its two texts (the first column's or the second's, by the account's column in the menu: the entry ... |
| `AccountPage_Start` | Starts the account web page: sends the lobby to the page screen (6) and clears the page's steps (D_006A7D50, 12 bytes) |
| `AccountPage_Run` | Runs the account web page each frame: starts the built-in web browser on the sign-in page (mode 1), the support page (mode 2) or the default page, runs it, and ... |
| `run_account_screens_frame` | Runs one frame of the account screens by their state (see the top of the file), then runs the widgets (the small screen parts) |
| `run_account_menu_step` | Runs the account menu's current step: 0 starts it, 1 builds it, 2 the list, 3 the wait for a notice and 4 the leave question |
| `wait_for_account_notice` | Shows a notice (the game's ready-made message number -101, -0x65) for about 10.5 seconds (316 frames at 30 a second); the confirm button closes it once the ... |
| `AccountMenu_BuildStep` | Account menu, step 1: builds the menu's widgets and, after 21 frames (0.7 seconds at 30 a second), moves on to the list (or to the notice when one is asked ... |
| `AccountMenu_Start` | Starts the account menu: makes its widgets and the account page's widget |

### [front_prefs.c](front_prefs.c)

| Function | What it does |
|---|---|
| `save_personal_data_and_load_dictionary` | Runs the personal data step of the lobby's start-up every frame (step 9 of run_startup_step, after login) |

### [lobby_server_connect.c](lobby_server_connect.c)

| Function | What it does |
|---|---|
| `receive_lobby_packet` | Reads one lobby message from sock: the 12 header bytes into hdr, then the body (its length is header bytes 4 and 5, high byte first) into data, part by part ... |
| `LobbyConnect_Reset` | Clears the state of LobbyServer_Connect's steps (8 bytes from D_0023C200: its step, wait and check count), so the next connection starts from its first step |
| `poll_lobby_connect` | Runs one step of the connection to the lobby server, a frame at a time: answers 1 once it is connected, 0 while it is still working and -1 on failure |
| `LobbyServer_Connect` | Connects to the lobby server of the chosen account, one step a frame: reads the account's "host:port" text, looks the host up, opens the connection and checks ... |
| `LobbyConnect_ResetRetries` | Clears the game-server connection's step and retry counters (8 bytes), so the next connection starts from step 0 |
| `LobbyConnect_StepStart` | Connection step 0: counts the attempt (on to step 1), resets the wait (gInetRetry's b) and the tries (its c), and closes any old socket (network connection) |
| `LobbyConnect_StepOpenSocket` | Connection step 1: when its wait runs out, opens a connection to the game server's address and waits up to 300 frames (10 seconds) for it (step 2 watches it); ... |
| `LobbyConnect_StepStartMessages` | Connection step 3: starts the lobby's message exchange on the new socket (LobbyToMcsInit, given the player count, D_0023C0B4 and D_0062E752: two lobby values ... |
| `LobbyConnect_StepAnswerChallenge` | Connection step 4: waits for the server's challenge (message 0x1031: the server checks the game is allowed in by asking it to scramble a secret with a number ... |
| `LobbyConnect_StepAdvance` | Connection step 5: moves on to step 6, so the game starts one frame after the challenge was answered |
| `LobbyConnect_StepStartGame` | Connection step 6: the connection is ready, so it starts the game from the lobby; the match begins |
| `LobbyConnect_StepFailed` | Connection failed (step 99): sets the lobby's avatars (the players' figures), widgets and keyboard up again and sends the account screens back to their first ... |
| `LobbyConnect_RunStep` | Runs the connection step the step counter (gInetRetry.a) names, one a frame while a match starts: 0 start, 1 open, 2 wait for it to open, 3 start the messages, ... |
| `LobbyServer_WaitConnect` | Connection step 2: waits for the connection to open (on to step 3) |

### [lobby_values_for_other_parts.c](lobby_values_for_other_parts.c)

| Function | What it does |
|---|---|
| `Lobby_GetTimeLimit` | Lobby_GetTimeLimit: gives the lobby's idle limit, how long you may sit in the lobby without pressing a button, in frames (30 a second) |
| `Match_TakeRoomMembers` | Match_TakeRoomMembers: hands the list of players in a lobby room over to the game about to start |
| `func_005BE100` | func_005BE100: gives one of two lobby settings, bytes of the lobby's notes: D_0062E6C9 when D_0062E6C8 is set, D_0062E6CA when not |
| `func_005BE130` | func_005BE130: gives the lobby setting D_0062E6CB, the byte after func_005BE100's three |

### [name_entry_f2.c](name_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Mailbox_StepBlockSender` | The mailbox's "refuse mail from this sender?" question |
| `WriteMail_StepConfirmSend` | The write-mail screen's "send this mail?" question (the game's ready-made message -122, -0x7A); on yes it shows "sending" (message 92, 0x5C) and sends the mail ... |
| `send_mail_to_targets` | Sends the written mail to each of the three recipients that has an id, one after another, waiting for the server's answer each time; then shows the result text ... |
| `WriteMail_StepConfirmRemoveRecipient` | The write-mail screen's "remove this recipient?" question (the game's ready-made message -120, -0x78); on yes it empties the chosen recipient |

### [online_results_and_rankings_short.c](online_results_and_rankings_short.c)

| Function | What it does |
|---|---|
| `open_chat_line_on_key` | Opens the chat line when the player starts typing (a key that makes a letter, or the controller's button bit 0x200, both tested by is_typing_key_pressed) |
| `SendChat` | Sends the typed text (D_0062E778) as a chat message to the channel the lobby's byte D_00306645 names, plus one |
| `run_chat_line` | File 1's chat line, run every frame on the lobby's plaza, room and hand-over screens |
| `advance_chat_window_line` | Moves the chat log on to its next line when a new chat message arrives (ChatLog_AddMessage calls it) |
| `List_ReadUpKey` | Reads the chat window's Up key, with key repeat: answers 1 to move the view up one line, 5 to move it up a page, 0 for nothing |
| `handle_logout_answer` | The server's answer to the "leave the lobby" request that ConnectionEnded_RunLeaveSteps sends when the connection is ending (request 0x1F; File 2 0x20) |
| `LobbyList_Show` | Puts up File 1's lobby list: one helper widget (a small object that draws itself every frame) whose task is RoomList_DrawWidgets, the list's row widgets (from ... |
| `RoomList_DrawWidgets` | The task (the code a widget runs every frame) of the lobby list's widgets, while File 1's lobby list is up |
| `handle_lobby_enter_answer` | The server's answer to "enter this lobby" (request 5), sent by File 1's plaza menu (PlazaMenu_RunSteps) and File 2's Lobby_StepEnter when the player picks a ... |
| `init_dir3_room_frontend` | Opens the room list (File 2's screen 2) from its first step: zeroes the step counters, the area, the floor, the lobby records and the selection, and resets the ... |
| `switch_front_subscreen` | Sends the room list to its step 4 (dispatch_room_leave_modal: the message and leaving step) and closes every message box and the keyboard |
| `show_lobby_message` | Shows message box number `message` (kept in gLobbyMessage) through the room list's step 4 (step 4, part 1), from its first frame |
| `run_lobby_subscreen` | One frame of the room list, run every frame by FrontEnd_RunFrame while the player is in a lobby |
| `run_room_list_phase` | Runs the room list's current step (byte 0xE of the lobby's work), every frame: 0 asking the server for the list, 1 the list itself (pick a room), 2 joining the ... |
| `run_room_entry_steps` | Runs the parts of making a new room (the room list's step 3), every frame, by byte 0xF: 0 ask the server to make the room, 1 read the rules and fill the ... |
| `select_room_as_host` | The first part of making a room |
| `RoomEntry_ReadRules` | The second part of making a room, after the server made it |
| `handle_room_create_answer` | The server's answer to "make a room" (select_room_as_host) |
| `func_005AF970` | The server's answer to "read the floor's room rules" (request 0xA; File 2 0xB), sent by RoomEntry_ReadRules while a room is being made |
| `RoomSettings_OnResult` | The server's answer to the new room's settings (request 0xB), sent by Room_Make while a room is being made: goes on to the next part |
| `RoomAttributes_OnResult` | The server's answer to the new room's attributes (its extra settings; request 0xD), sent by Room_Make: goes on to the next part |
| `handle_short_record_send_answer` | The server's answer to sending the player's short record (the brief play record other players see in the room; request 0xC, File 2 0xD), sent by Room_Enter and ... |
| `handle_room_rules_answer` | The server's answer to "send the chosen room's rules" (request 0xE; File 2 0xF), sent by ChosenRoom_Open when the player opens a room: goes on to the next ... |
| `handle_room_members_answer` | The server's answer to "send the chosen room's members" (request 0xF; File 2 0x10), sent by ChosenRoom_Open: goes on to the next part |
| `handle_leave_lobby_answer` | The server's answer to "leave the lobby" (request 0x11; File 2 0x12), sent by schedule_leave_after_error after an error: success goes back to the front end's ... |
| `func_005AFC50` | The server's answer to "leave the room" (request 0x12; File 2 0x13), sent by Room_LeaveAfterError: success opens the room list again; a failure sends the front ... |
| `func_005AFCC0` | The server's answer to "leave the room" (request 0x13), sent by Room_Enter when entering a room fails part way: success puts the room list back to its first ... |
| `handle_room_enter_answer` | The server's answer to "enter this room" (request 0x10; File 2 0x11), sent by Room_Enter when the player joins a room: goes on to the next part, or shows the ... |
| `advance_screen_sub_step` | The server's answer to the match data that Room_SendMatchData sends: moves that screen's sub-step (byte 0x12 of the lobby's work) on one, unless the ... |
| `Handoff_RunMemberScreen` | The hand-over screen's member page (the screen before a match where the room's players are listed), every frame while it is up |
| `RoomSlot_FindNextListed` | Finds the next of the room's four member slots after slot i that holds a player other than the one named in D_00631CF4 (the name that slot is compared with; ... |
| `func_005B3B30` | A hand-over screen step, run every frame by the hand-over screens (dispatch_handoff_phases, File 2's Room_SubpageDispatcher) |
| `handle_room_member_slots_answer` | The server's answer to "send the room's member list", asked when the player enters or refreshes a room (Room_EnterScreen, refresh_joined_room_directory) |
| `handle_room_property_answer` | The server's answer to "send the room's property" (a 4-byte value the server keeps for the room), asked when the room screen refreshes ... |
| `handle_room_user_count_answer` | The server's answer to "how many players are in this room", asked when the player enters or refreshes a room |
| `handle_match_entry_answer` | The server's answer to "who has entered this room's match", asked when the player enters or refreshes a room |
| `handle_room_name_answer` | The server's answer to "send our room's name", asked when the room screen refreshes: keeps the name in the floor's plaza record (PlazaInfo's name; D_00629618 ... |
| `handle_room_join_info_answer` | The server's answer to "send our room's join information", asked when the player enters or refreshes a room: keeps the five numbers the server gives ... |
| `Room_TakeRulesAnswer` | The server's answer to "send our room's rules" (request 0x15; File 2 0x16), asked when the room screen refreshes: goes on to the next part, whether the rules ... |
| `RoomPropertyOn_OnResult` | The server's answer to setting the room's property to 1 (request 0x16; File 2 0x17), sent by JoinedRoom_AskMatchEntry when the host opens the room's match for ... |
| `RoomPropertyOff_OnResult` | The server's answer to setting the room's property back to 0 (request 0x17; File 2 0x18), sent by func_005B2660 when the host closes the match's entry |
| `Room_TakeLeaveAnswer` | The server's answer to "leave the room" (request 0x18; File 2 0x19), sent by Room_ShowMessageThenLeave after a message: success opens the room list again; a ... |
| `handle_timing_value_answer` | The server's answer to Room_RequestTiming (request 0x20; File 2 0x21), the request sent before a match starts to line up the players' start time |
| `go_to_screen_9` | Sends the lobby to its screen 9 (the account page's way out, func_005BC370) from its first step |
| `func_005BC370` | The lobby's screen 9, run every frame by Lobby_RunFrame while it is up: when the player chose to keep the account (gBrowserKeepAccount set) it opens the ... |
| `start_room_list_request` | The room list's step 0, every frame, File 2: part 0 clears the room entry's frame count (byte 0x974), makes the row widgets, shows the waiting message (box ... |
| `handle_plaza_list_answer` | The server's answer to "send the plaza list" (request 3), sent by File 1's plaza menu (PlazaMenu_RunSteps) when it opens |
| `handle_room_member_names_answer` | The server's answer to "send the annex's members" (the side room before a match), asked by Annex_RequestLists |
| `handle_lobby_list_answer` | The server's answer to "send the lobby list" (request 7), sent by File 1's plaza menu when the player picks a plaza |
| `cycle_scenario_choices` | On the room entry screen (RoomEntryScreen_Run, every frame), moves the scenario cursor left or right through the scenarios that can be picked, wrapping round, ... |
| `handle_room_count_answer` | The server's answer to "how much time is left in this room" (Lobby_AskRoomTimeLeft's callback), asked by Room_RequestLists on the room screen: reads the room's ... |

### [online_results_and_rankings_short_f2.c](online_results_and_rankings_short_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `advance_download_sub_step` | advance_download_sub_step: the server has answered a file download request that Download_StepFiles sent while File 2 fetches the lobby's files: moves the ... |
| `RoomMake_OnRoomMadeAnswer` | RoomMake_OnRoomMadeAnswer: the server has answered "make my room" (request 0xC) for the player's new room (Room_Make, room_join_and_create_steps.c) |
| `RoomMake_OnRoomSettingsAnswer` | RoomMake_OnRoomSettingsAnswer: the server has answered "set my room's settings" (request 0xE: the disc and the game mode) for the player's new room (Room_Make) |
| `advance_lobby_sub_step` | advance_lobby_sub_step: the server has answered the match data that Room_SendMatchData sends before a match: moves the lobby screen's smaller step counter on ... |
| `QuickEntry_OnRoomMadeAnswer` | QuickEntry_OnRoomMadeAnswer: RoomMake_OnRoomMadeAnswer's twin (request 0xC, "make my room") for the room that quick entry makes (QuickEntry_MakeRoom, ... |
| `QuickEntry_OnRoomSettingsAnswer` | QuickEntry_OnRoomSettingsAnswer: RoomMake_OnRoomSettingsAnswer's twin (request 0xE, "set my room's settings") for the room that quick entry makes ... |

Made by `tools/signs.py`.
