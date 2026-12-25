# Accounts and records

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **accounts and records**

**This folder:** Accounts, players' records and results.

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
| `cnLbc_Init_NgServerId` | Forgets which accounts have been tried already: clears the tried list and its count |
| `AccountList_Build` | Builds the list of up to ten accounts |
| `AccountList_ChooseCurrent` | Makes the account the list's cursor (D_008B90A4) is on the chosen one, with its settings text, and returns 1 |
| `AccountScreens_Restart` | Starts the account screens again from their first state |
| `arm_screen_state1_mode7` | Starts the account screens again at state 1 (the next account) |
| `AccountPage_StartSecondMode` | Starts the account web page in its second mode (the support page, gBrowserKeepAccount 2) |
| `set_substate5_with_val` | Sends the account screens to state 5 (leave), with v as the reason: 0 the connection failed, 1 the player did nothing for too long, 2 no account is left |
| `AccountScreens_FirstState` | State 0 of the account screens |
| `MailScreen_NextAccount` | State 1 of the account screens: moves on to the next account after one failed, by why the screens opened: tries the next account, opens the account menu when ... |
| `AccountScreens_NextAndWait` | State 2 of the account screens: moves to state 3 and starts the count of frames the player may do nothing |
| `AccountScreens_RunMenu` | State 3 of the account screens: runs the account menu |
| `AccountScreens_OpenPage` | State 4 of the account screens: once the fade has ended it stops the film and the music, clears the widgets (the small screen parts) and starts the account web ... |
| `AccountScreens_Leave` | State 5 of the account screens: leaves them |
| `AccountFolder_RunMenu` | The account menu's list: up and down move the cursor through the accounts; confirm (0x20) opens the chosen one when its total is not 0 (else a refusal sound); ... |
| `confirm_leave_account_menu` | The question "leave?" with Yes and No, before leaving the account menu: Yes leaves (the list then answers -2), No or cancel goes back to the list |
| `build_menu_node_list` | Makes the account menu's widgets (the small screen parts that draw and run it) from their table, then the screen header and the black backdrop |
| `register_render_callback` | Makes the widget that draws the account page (AccountPage_Draw) |
| `AccountPage_Draw` | Draws the page of the account the menu's cursor is on: its text (by the account's column in the menu), its name centred at the top, and its two numbers (used ... |
| `AccountPage_Start` | Starts the account web page: sends the lobby to the page screen (6) and clears the page's steps |
| `AccountPage_Run` | Runs the account web page each frame: starts the built-in web browser on the sign-in page (mode 1), the support page (mode 2) or the default page, runs it, and ... |
| `run_account_screens_frame` | Runs one frame of the account screens by their state (see the top of the file), then runs the widgets |
| `run_account_menu_step` | Runs the account menu's current step: 0 starts it, 1 builds it, 2 the list, 3 the wait for a notice and 4 the leave question |
| `wait_for_account_notice` | Shows a notice (message -0x65) for about five seconds (316 frames); the confirm button closes it after the first half second |
| `AccountMenu_BuildStep` | Account menu, step 1: builds the menu's widgets and, after 21 frames, moves on to the list (or to the notice when one is asked for) |
| `AccountMenu_Start` | Starts the account menu: makes its widgets and the account page's widget |

### [front_prefs.c](front_prefs.c)

| Function | What it does |
|---|---|
| `save_personal_data_and_load_dictionary` | Saves a copy of the personal data, runs its steps (LobbyPage_RunBrowserStep) and, if the data changed, sends it to the server; then shows message 0x14 for up ... |

### [lobby_server_connect.c](lobby_server_connect.c)

| Function | What it does |
|---|---|
| `receive_lobby_packet` | Reads one lobby message from sock: the 12 header bytes into hdr, then the body (its length is header bytes 4 and 5, high byte first) into data, part by part ... |
| `LobbyConnect_Reset` | Clears the state of LobbyServer_Connect's steps (8 bytes), so the next connection starts from its first step |
| `poll_lobby_connect` | Runs one step of the connection to the lobby server, a frame at a time: answers 1 once it is connected, 0 while it is still working and -1 on failure |
| `LobbyServer_Connect` | Connects to the lobby server of the chosen account, one step a frame: reads the account's "host:port" text, looks the host up, opens the connection and waits ... |
| `LobbyConnect_ResetRetries` | Clears the game-server connection's step and retry counters (8 bytes), so the next connection starts from step 0 |
| `LobbyConnect_StepStart` | Connection step 0: counts the attempt (on to step 1), resets the wait counters and closes any old socket |
| `LobbyConnect_StepOpenSocket` | Connection step 1: when its wait runs out, opens a connection to the game server's address and waits 300 frames for it (step 2 watches it); after three tries ... |
| `LobbyConnect_StepStartMessages` | Connection step 3: starts the lobby's message exchange on the new socket (LobbyToMcsInit) and allows 1,800 frames for the server's challenge |
| `LobbyConnect_StepAnswerChallenge` | Connection step 4: waits for the server's challenge (message 0x1031) and answers it with the account's secret text, encoded with the number the server sent ... |
| `LobbyConnect_StepAdvance` | Connection step 5: moves on to step 6 |
| `LobbyConnect_StepStartGame` | Connection step 6: the connection is ready, so it starts the game from the lobby; the match begins |
| `LobbyConnect_StepFailed` | Connection failed (step 99): sets the lobby's avatars (the players' figures), widgets and keyboard up again and sends the account screens back to their first ... |
| `LobbyConnect_RunStep` | Runs the connection step the step counter (gInetRetry.a) names, one a frame while a match starts: 0 start, 1 open, 2 wait for it to open, 3 start the messages, ... |
| `LobbyServer_WaitConnect` | Connection step 2: waits for the connection to open (on to step 3) |

### [lobby_values_for_other_parts.c](lobby_values_for_other_parts.c)

| Function | What it does |
|---|---|
| `Lobby_GetTimeLimit` | Lobby_GetTimeLimit: gives the lobby's idle limit, how long you may sit in the lobby without pressing a button, in frames (30 a second) |
| `Match_TakeRoomMembers` | Match_TakeRoomMembers: hands the list of players in a lobby room over to the game about to start |
| `func_005BE100` | func_005BE100: gives one of two lobby settings: D_0062E6C9 when D_0062E6C8 is set, D_0062E6CA when not |
| `func_005BE130` | func_005BE130: gives the lobby setting D_0062E6CB. What it is is not known, so the function keeps its address name |

### [name_entry_f2.c](name_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Mailbox_StepBlockSender` | The mailbox's "refuse mail from this sender?" question |
| `WriteMail_StepConfirmSend` | The write-mail screen's "send this mail?" question (message -0x7A); on yes it shows "sending" (message 0x5C) and sends the mail (send_mail_to_targets) |
| `send_mail_to_targets` | Sends the written mail to each of the three recipients that has an id, one after another, waiting for the server's answer each time; then shows the result text ... |
| `WriteMail_StepConfirmRemoveRecipient` | The write-mail screen's "remove this recipient?" question (message -0x78); on yes it empties the chosen recipient |

### [online_results_and_rankings_short.c](online_results_and_rankings_short.c)

| Function | What it does |
|---|---|
| `open_chat_line_on_key` | Opens the chat line when a character key or the pad's 0x200 was pressed; returns whether it did |
| `SendChat` | Sends what the keyboard holds as a chat line |
| `run_chat_line` | The chat line: while the keyboard is up, sends the line on OK (Enter also checks it first) and returns 1; else button 0x100 turns the chat window on and off ... |
| `advance_chat_window_line` | Goes on to the next of the chat window's 50 lines, dropping the oldest when they are used up |
| `List_ReadUpKey` | The list's "next" key with key repeat: 1 for a step of one, 5 for a page, 0 for nothing |
| `handle_logout_answer` | The answer to logging out or leaving (ConnectionEnded_RunLeaveSteps): goes on to its caption |
| `LobbyList_Show` | Puts up the lobby list: its widgets, its header and the black background |
| `RoomList_DrawWidgets` | The room list's widgets: the cursor bar and marks (by unk2), and with unk2 0 the selected floor's name and number under their captions |
| `handle_lobby_enter_answer` | The answer to entering a lobby: opens the room list, or goes back to the first step |
| `init_dir3_room_frontend` | Resets the lobby front end for the room list (screen 2 in File 2): zeroes the step counters, the area, the floor, the lobby records and the selection, and ... |
| `switch_front_subscreen` | Goes to step 4 of the room list, at the place how names, and closes every dialog and the keyboard |
| `show_lobby_message` | Shows a dialog (unk15) in step 4 of the room list |
| `run_lobby_subscreen` | A frame of the room list: unless FrontEnd_HandleRequests takes it, runs the screen unk1 names |
| `run_room_list_phase` | Runs the room list's step unkE |
| `run_room_entry_steps` | Runs the step unkF of step 3 of the room list |
| `select_room_as_host` | The first step of making a room: asks the server for the one picked and waits |
| `RoomEntry_ReadRules` | Reads the chosen plaza's room rules from the server, then copies the rooms found into the room list and fills the scenario pick list |
| `handle_room_create_answer` | The answer to making a room: goes on as its host, or shows the server's message |
| `func_005AF970` | The answer to request 0xA of unk42B (File 2: 0xB): goes on to the next step, or shows message 0x48 |
| `RoomSettings_OnResult` | The answer to sending the new room's settings: goes on to the next step |
| `RoomAttributes_OnResult` | The answer to setting the room's attributes: goes on to the next step |
| `handle_short_record_send_answer` | The answer to sending our short record: goes on to the next step, whether it arrived or not |
| `handle_room_rules_answer` | The answer to asking for the room's rules: goes on to the next step, or shows message 0x48 |
| `handle_room_members_answer` | The answer to asking for the room's members: goes on to the next step |
| `handle_leave_lobby_answer` | The answer to leaving the lobby: goes back to the lobby list, or to the first step when it failed |
| `func_005AFC50` | The answer to leaving the room: opens the room list again, or goes to screen mode 4 when it failed |
| `func_005AFCC0` | The answer to leaving the room (request 0x13): goes back to the room list's first step, or to screen mode 4 when it failed |
| `handle_room_enter_answer` | The answer to entering a room: goes on to the next step, or shows the server's message |
| `advance_screen_sub_step` | Goes on to the next sub-step, unk12 |
| `Handoff_RunMemberScreen` | The hand-over screen's member page: builds the room's detail or the match details, shows the picked member's record (copied from the four members' records ... |
| `RoomSlot_FindNextListed` | The next room slot from i that is listed and is not D_00631CF4's, going up when dir is set and down when not; i itself when there is none |
| `func_005B3B30` | Shows message 0x14 for 0x4C frames and then runs reset_screen_object_and_close_keyboard; its third step leaves the annex (request 0x6211) and waits |
| `handle_room_member_slots_answer` | The answer to asking for a room's members: reads the four slots' ids, names and records |
| `handle_room_property_answer` | The answer to asking for the property of the room picked: keeps it, and its first byte in gLobbyDialogGrow; 0 when it failed |
| `handle_room_user_count_answer` | The answer to asking for the number of users in the room picked: keeps it, 0 when it failed |
| `handle_match_entry_answer` | The answer to asking who has entered a room's match: keeps the two counts, 0 when it failed |
| `handle_room_name_answer` | The answer to asking for our room's name: keeps it, empty when it failed |
| `handle_room_join_info_answer` | The answer to asking for our room's join information: keeps its five counts, 0 when it failed |
| `Room_TakeRulesAnswer` | The answer to asking for the room's rules: goes on to the next step, whether it came or not |
| `RoomPropertyOn_OnResult` | The answer to setting the room's property to 1: goes on to the next step, or to step 2 of unkF 7 when it failed |
| `RoomPropertyOff_OnResult` | The answer to setting the room's property to 0: goes on to the next step, or to unkF 6 when it failed |
| `Room_TakeLeaveAnswer` | The answer to leaving the room: opens the room list again, or goes back to the first step when it failed |
| `handle_timing_value_answer` | The answer to asking for the timing value: goes on to the next screen, or shows the server's message |
| `go_to_screen_9` | Goes to screen 9 from its first step |
| `func_005BC370` | Screen 9: goes on to screen 6 when gBrowserKeepAccount is set, else releases the pictures, effects, shells and items |
| `start_room_list_request` | Opens the plaza list: clears the 30 entries, numbers them and asks the server for them (request 9) |
| `handle_plaza_list_answer` | The answer to asking for the plazas: numbers them and takes their status and name, or the server's message |
| `handle_room_member_names_answer` | The reply with the four slots' players: reads them and fills their name rows |
| `handle_lobby_list_answer` | The answer to asking for the lobbies: numbers them and takes their status, name and explanation, or the server's message |
| `cycle_scenario_choices` | Moves the row cursor left and right over the entries that exist, wrapping round |
| `handle_room_count_answer` | A room's number request (Lobby_AskRoomTimeLeft's callback): asks for the count of gLobbyFloor's room into gRoomRestTime, or clears it |

### [online_results_and_rankings_short_f2.c](online_results_and_rankings_short_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `advance_download_sub_step` | advance_download_sub_step: the server has answered a file download request: moves the download on to its next part (gNetDownloadSubStep) |
| `RoomMake_OnRoomMadeAnswer` | RoomMake_OnRoomMadeAnswer: the server has answered "make my room" (request 0xC) for the player's new room (Room_Make, room_join_and_create_steps.c) |
| `RoomMake_OnRoomSettingsAnswer` | RoomMake_OnRoomSettingsAnswer: the server has answered "set my room's settings" (request 0xE: the disc and the game mode) for the player's new room (Room_Make) |
| `advance_lobby_sub_step` | advance_lobby_sub_step: the server has answered: moves the lobby screen's smaller step counter on (gNetFrontSubStep, the step inside the screen's current step) |
| `QuickEntry_OnRoomMadeAnswer` | QuickEntry_OnRoomMadeAnswer: RoomMake_OnRoomMadeAnswer's twin (request 0xC, "make my room") for the room that quick entry makes (QuickEntry_MakeRoom, ... |
| `QuickEntry_OnRoomSettingsAnswer` | QuickEntry_OnRoomSettingsAnswer: RoomMake_OnRoomSettingsAnswer's twin (request 0xE, "set my room's settings") for the room that quick entry makes ... |

Made by `tools/signs.py`.
