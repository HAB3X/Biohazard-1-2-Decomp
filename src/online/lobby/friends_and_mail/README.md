# Friends and mail

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **friends and mail**

**This folder:** Friend lists and messages.

## How it works

- Friend lists, and the messages (mail) players send each other.
- A friend list holds 50 rows; the member page keeps the up to 50 players met, each marked not a friend, marked, or a friend.
- The screens are built from widgets: things drawn on the screen, each running its own small task every frame, such as a row's unread mark or a pulsing cursor.
- What one count kept with each friend counts is not worked out yet.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [add_friend_f2.c](add_friend_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Mailbox_StepAddSenderToFriends` | Adds the sender of the message the player is reading to their friend list, then saves the list to the memory card |

### [friend_list_screens.c](friend_list_screens.c)

| Function | What it does |
|---|---|
| `update_unread_marker` | The task (the code a widget runs every frame) of a mail list row's mark |
| `FriendList_PutName` | Puts a player in a friend list of 50 rows |
| `FriendList_CountName` | Adds one to the count kept with the friend whose ID is name (the row's unk18; what it counts is not yet worked out, and -1 there stops it counting); returns 1 ... |
| `FriendList_IsNewName` | Returns 0 when the player ID name is already on the member page's list (D_006A7330: the up to 50 players who have a line in the chat window) or is the player's ... |
| `count_nonempty_names` | Counts the rows in use from the start of a list; it stops at the first unused row |
| `find_first_name_row` | Returns the first row whose name matches the first 8 characters of the given name, or -1 |
| `find_empty_name_slot` | Returns the first unused row of the list, or -1 when every row is in use |
| `classify_pending_names` | Looks through the member page's list (D_006A7330, 50 rows) at each player's state (unk18: 0 not a friend, 1 marked by the player to add, 2 a friend under the ... |
| `spawn_friend_list_widgets` | Builds the friend list screen's widgets (things drawn on the screen, each with its own small task run every frame): its frame, a row picture and a name line ... |
| `animate_friend_cursor` | Widget task: the member page's pulsing cursor beside the chosen row: hidden when the chosen player is already a friend (state, unk18, over 1), shown otherwise; ... |
| `draw_friend_list_heading` | Widget task: draws the member page's captions (channel 0): the count of players listed (D_0062EB05, byte 0x8D5 of the lobby's work) with the page number when ... |
| `show_friend_row` | The task (the code a widget runs every frame) of a member page row's picture, set when spawn_friend_list_widgets makes the rows |

### [friend_list_screens_f1.c](friend_list_screens_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `alloc_message_browser_text_cb` | Makes the widget that draws the mail screens' texts every frame (MailList_DrawTexts); chan picks which texts (0 the mail list, 1 a mail being read, 2 a mail ... |
| `draw_message_browser_resource` | Draws the mail list's fixed pictures and texts, from the game's list of them (D_005DDD1C: each item's place, size, colour and text) |
| `MailList_DrawTexts` | Widget callback that draws the mail screens' texts, by the widget's kind: 0 the mail list (each mail's sender id and name, the chosen one larger and lit; "no ... |
| `MailView_Draw` | Draws a mail's screen: the sender (in two-byte letters), the subject, then the body in up to four lines of 48 letters, 22 pixels apart |
| `FriendList_DrawSaved` | Draws the friend list's saved friends page: its title with the number of friends (list[5], byte 5 of the lobby's selection), then up to seven rows of number, ... |
| `func_005B9290` | Widget callback that places the friend list's cursor widgets: widget 0 the arrow and widget 1 the shine at the chosen row (the shine fades in a 64-step cycle), ... |
| `FriendWidget_Light` | Widget callback that lights a widget when the lobby's selection matches it: widget 0 when the selection's bytes 0 and 1 hold 3 and 1, widget 2 when bytes 0 to ... |
| `update_friend_selection_frame` | Widget callback that places the cursor frame (picture 0x69) at x 40 beside the chosen row of the mail list (heights from D_005E9760) and, for the second widget ... |

### [friend_picker_f2.c](friend_picker_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FriendPicker_DrawRows` | FriendPicker_DrawRows: draws the lobby's list of friends |

### [friend_timers_f2.c](friend_timers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FriendTimers_Fill` | FriendTimers_Fill: starts the timers that keep the friend list up to date |
| `FriendTimers_Find` | FriendTimers_Find: finds a friend in a list of 50 entries by id |
| `FriendTimers_CountDown` | FriendTimers_CountDown: counts every running friend timer down by one frame (the game runs 30 frames a second) |
| `FriendCheck_SetNext` | FriendCheck_SetNext: notes which friend the server is to be asked about next (gFriendCheckId, gFriendCheckSlot), and raises the mark that a question is waiting ... |
| `FriendCheck_Reset` | FriendCheck_Reset: puts the "ask about a friend" job (FriendCheck_Run, message_dialogs_f2.c) back to its first step, by clearing its 12 bytes of state ... |

### [lb_bz05.c](lb_bz05.c)

| Function | What it does |
|---|---|
| `cpn_GetCNData` | cpn_GetCNData: fetches your friend list when you enter the online lobby |

### [mailbox_f2.c](mailbox_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Mailbox_Open` | Opens the received mail screen (screen 3 of the floor's second screens) at its first step |
| `Mailbox_Run` | Runs one frame of the received mail screen, every frame while it is up (called by the room list, the joined room and the front end's second screen): the step ... |
| `Mailbox_Close` | Closes the received mail screen and goes back to the floor menu at its first step |
| `Mailbox_StepBuildList` | Step 0: builds the mail list (a copy of the friend data, the rows and their widgets) and moves to step 1 |
| `Mailbox_StepBuildMessageMenu` | Step 2, every frame after the player picks a mail: after its wait (d->timer, in frames) runs out, builds the picked mail's menu of three choices and moves to ... |
| `Mailbox_ClampCursor` | Keeps the list's cursor on a real row as it moves from row cur to row idx (rows 0 to 7 are mails, 8 write mail, 9 user search) |
| `Mailbox_StepWriteMail` | Step 4: runs the write mail screen, every frame after the player chooses to write a mail; when it ends, goes back to step 2, the picked mail's menu |
| `Mailbox_StepUserSearch` | Step 5: runs the user search screen, every frame after the player chooses to search for a user from the mail list; when it ends, goes back to step 0, the mail ... |
| `Mailbox_BuildWidgets` | Makes the received mail screen's widgets (the pictures and texts on screen, each with its own small task) from one of its two tables (kind 0 the list, 1 the ... |
| `Mailbox_DrawCursor` | Each frame: draws the cursor beside the chosen row: an arrow on the left of a mail, a wider bar for the write mail and user search rows (8 and 9) |

### [member_list.c](member_list.c)

| Function | What it does |
|---|---|
| `MemberList_FillFromChat` | Fills the member list with everyone who has a line in the chat window (50 lines), once each and leaving the player out, then makes the page's widgets |
| `MemberPage_AddFriends` | The member page's steps: the player marks listed members to add as friends (left and right on a row; a full friend list refuses with sound 5), cancel asks ... |

### [member_lookup_screens_f1.c](member_lookup_screens_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `get_member_lookup_async_result_byte` | Gives the answer to the last member request (search, enter or send): 0 still waiting, 1 failed, 2 done |
| `init_member_lookup_modal` | Opens the user search, the lobby screen for finding another player by their member ID. It clears the last search's answer, copies the saved friend list to a ... |
| `UserSearch_RunMenu` | The user search's menu |
| `dispatch_saved_member_list` | Phase 2 of the user search: the list of saved members (friends) |
| `init_saved_member_list` | Sets up the saved member list: counts the saved names (up to 50), puts the cursor on the first, and builds the list (none when no names are saved) |
| `dispatch_member_id_keyboard` | Phase 3 of the user search: typing a member ID on the on-screen keyboard |
| `init_member_id_keyboard` | Opens the on-screen keyboard for a member ID of exactly 6 characters, typed into w->memberId |
| `MemberId_ReadKeyboard` | Reads the member ID keyboard each frame |
| `MessageEntry_Run` | Phase 4 of the user search: writing a message to the member |
| `MessageEntry_BuildMenu` | Builds the message screen's three-entry menu (send, type the text, back), with the cursor on the middle entry |
| `MessageEntry_AskSend` | Asks "Send this message?" and, on yes, sends it |
| `MemberMenu_Return` | Goes back from the message screen to the user search's menu, with the cursor on its third entry (send a message) |
| `MemberSearch_Run` | Phase 5 of the user search: finding the member on the server |
| `MemberSearch_Start` | Shows "Searching" (message 0x64) for 46 frames (about 1.5 seconds), then asks the server where the member is (UserSearch_RequestMember) |
| `MemberSearch_WaitAnswer` | Waits for the search's answer |
| `MemberSearch_StartJoin` | The member was found: move on to phase 6, the join question, and close the search's parts |
| `MemberSearch_ShowError` | The member was not found: after the wait, shows the server's message for 76 frames (about 2.5 seconds), then goes back to the search menu |
| `MemberJoin_Run` | Phase 6 of the user search: going to the member found |
| `MemberSearch_CanFollow` | Says whether the player can follow the member found: 1 when the member is on the same lobby level as us (ClassInfo_by39, the number chosen at the first lobby ... |
| `MemberSearch_AskJoin` | Starts the join question ("Go to this member?"): two entries, cursor on the first |
| `MemberJoin_MoveCursor` | The join question's two entries: follow the member, or not |
| `show_member_join_progress` | After the wait, shows "Entering" (message 0x34) for 46 frames (about 1.5 seconds) and goes on to the request step |
| `request_found_member_join` | After the wait, asks the server to take us to the member's level, area and floor (UserSearch_RequestEnter), and goes on to the next step |
| `poll_member_room_join_async_result` | Waits for the server's answer to the enter request |
| `validate_found_member_room` | Checks the member's room before the player goes in |
| `RoomDetails_TakeAnswer` | The server's answer to the room details request (8) |
| `MemberEnter_TakeAreaAnswer` | The server's answer to the leave-area request (0x13) after a refusal |
| `UserSearch_IsIdLengthValid` | Says whether the typed member ID is exactly 6 characters long: 1 yes, 0 no |
| `UserSearch_SendMessage` | Sends the typed message to the typed member ID (request 0x1C) |
| `MessageSend_TakeAnswer` | The server's answer to the send message request (0x1C): notes 2 (sent) or 1 (failed, and keeps the server's message) |
| `UserSearch_RequestMember` | Asks the server where the member with the typed ID is (request 0x1D) |
| `MemberSearch_TakeAnswer` | The server's answer to the member search (0x1D) |
| `UserSearch_RequestEnter` | Asks the server to take us to the member's level, area and floor (request 0x1E) |
| `MemberEnter_TakeAnswer` | The server's answer to the enter request (0x1E) |
| `UserSearch_OpenMemberFloor` | We are in: makes the member's level, area and floor ours, then opens the floor list (when the member is on no floor) or the room screen |
| `MatchEntry_Reset` | Clears the match entry request's step and answer, ready for the next one |
| `MatchEntry_Cancel` | Takes the player out of the match they had entered (request 0x17) |
| `MatchEntry_Enter` | Puts the player into the room's match (request 0x16) |
| `MatchEntry_TakeEnterAnswer` | The server's answer to the match entry request (0x16): moves MatchEntry_Enter on with 1 (done) or -1 (failed) |
| `MatchEntry_TakeCancelAnswer` | The server's answer to the match cancel request (0x17): moves MatchEntry_Cancel on with 1 (done) or -1 (failed) |
| `run_member_page` | The member page: adds players from the chat to the friend list |
| `show_join_failure` | Shows why the join failed: after the wait, the server's message for 136 frames (about 4.5 seconds), then back to the search menu with the cursor on its fourth ... |
| `MessageEntry_TypeText` | The message screen's typing step: the on-screen keyboard for the message (up to 96 characters) |
| `RoomHeader_MakeWidgets` | Puts up the user search's header: the parts in list kind (0 the menu, 1 the saved member list), each at its place on screen; the list ends with a negative entry |
| `navigate_saved_members` | The saved member list's step 1: the cursor moves through the rows (7 on screen) and through the row's two-entry menu (choice 0 or 1) |
| `MessageEntry_Choose` | The message screen's three-way choice: send (entry 0), type the text (entry 1), or go back (entry 2) |
| `apply_saved_member_selection` | The saved member list's step 2: after the wait, does what the row's menu chose |
| `service_member_lookup_modal` | Runs the user search each frame while it is open |
| `dispatch_member_lookup_phases` | Runs the user search's current phase (m->screen): 0 set up, 1 the menu, 2 the saved member list, 3 the ID keyboard, 4 the message, 5 the search, 6 the join |

### [message_dialogs_f2.c](message_dialogs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FriendCheck_Run` | Asks the server where a friend is, and marks the friend's row with the answer |
| `FriendPage_Run` | Runs the friends page (front end screen 9), once a frame: its dialog's state picks the part to run: 0 build the rows, 1 the friend picker, 2 the menu, 3 the ... |
| `MsgDialog_StepMenu` | The friends page's menu (for the chosen friend): shows it and moves its cursor over two entries (cursor 0 or 1, the same as the yes/no cursors); confirm ... |
| `FriendPage_StepDelete` | The question "delete this friend?". Yes takes the friend out of the list (the rows after move up), saves the settings file and puts the cursor back on the ... |
| `MsgDialog_DrawList` | Widget task of the friends list, once a frame: widget 0 and 1 mark the chosen row (1 is the glowing mark, in orange, its glow stepping each frame), the others ... |
| `f2_func_005CFBF0` | Starts the user search: clears where the user was found and the kept answers, reloads the friend list copy, builds the screen's widgets and the list's rows ... |
| `UserSearch_StepAsk` | The user search: asks the server which lobby the next of the three ids is in, then marks that row by the answer; with no id left it goes back to the list |
| `UserSearch_StepKeepPlace` | Keeps the place the server found (plaza, lobby, room, kind and name) for the current id, and goes on to the next id |
| `LobbyChoice_TakeEntry` | Takes the row you picked as the place to go (its plaza, lobby, room, kind and name, with the user's id and name), and asks the yes/no question to go there ... |

### [message_lines_f2.c](message_lines_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgPage_DrawShifted` | Draws message page id moved down by dy dots, for the pages that are drawn centred (the same list as func_005511B0's); others draw nothing here |
| `MsgLine_Draw` | Draws a message line at (x, y) dots |
| `MsgPage_DrawCentred` | Draws the lines of a message page, each centred across the 640-pixel screen (10 pixels a byte), at its own height |
| `MsgPage_DrawCentredShifted` | As MsgPage_DrawCentred, moved down by dy dots, with MessageLine_SetDrawOrder's settings |
| `MessageLine_SetDrawOrder` | Sets the depth a message line's text is drawn at (what it shows in front of) by the line's kind: 0 at -0x22, 1 at -0x12, 2 at -2; any other kind passes the ... |
| `func_005511B0` | A widget task: a message box's text |

### [message_targets_f2.c](message_targets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgTarget_StepFriendPicker` | The friend picker, once a frame: while a friend's place is being asked for, it only runs that (FriendCheck_Run); otherwise the first of the seven shown rows ... |
| `MessageTargets_TakeName` | Takes the name entry's answer (Recipient_Pick) for the message screen: rebuilds the list, gives a target with the same id the new name, clears the chosen ... |
| `MsgDialog_DrawLineFrame` | Widget task, once a frame: puts the frame on the chosen row of the dialog, 40 dots from the left (row 4 at 256) |
| `UserSearch_TakeNameIds` | Takes the name entry's answer for the user search's three ids, as MessageTargets_TakeName does for the message screen (it rebuilds the search's rows instead) |
| `name_entry_kbd_menu3` | The question "go to this target's lobby?", once a frame, by pad or USB keyboard |
| `func_005CDE80` | Widget task of the mail screens' texts, once a frame, by the widget's number: 0 the received list (number, the sender's id and name, the unread count and the ... |

### [player_list_f2.c](player_list_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlayerList_Leave` | Closes the player list screen: back to the plaza's first screen, and every flag the player changed goes back into the player list (D_005FE6C0, the up to 100 ... |
| `PlayerList_BuildShown` | Opens the player list screen: makes the shown copy of the list (from D_005FE6C0, the players met), flagged players (those whose chat the player hides) first ... |
| `PlayerList_Step` | The player list screen, each frame (PlayerList_UiDispatch): up and down move the cursor (7 lines shown), left or right flags or unflags the chosen player (a ... |
| `PlayerList_AddShown` | Adds a player to the end of the shown list, then moves it above the player before it when that one was seen later (each entry's key is the frame count when it ... |
| `PlayerList_DrawCaptions` | A widget task of the player list page, used for two widgets at the cursor line's height (shown only when the list has players): channel 0 also draws the page's ... |
| `PlayerList_ShowRowMark` | A widget task of a row on the player list page: shows the row's mark from the first frame on |
| `PlayerList_Build` | Builds the player list page's widgets: its frame and title, a mark and a line for each of up to 7 players, the two widgets at the cursor line's height, the ... |
| `PlayerList_DrawCursorMark` | A widget task: a mark beside the list's chosen line that glows in and out (a sine, 0x400 a frame, wrapped at 0x8000, half of the full turn 0x10000: 32 frames, ... |
| `PlayerList_DrawLine` | A widget task: draws one line of the shown player list: its number, the player's ID, name and the flag's caption (one of the two captions in D_005DC728, by ... |
| `SeenName` | Writes a player's ID (8 letters) and name (16 letters) into a player list entry, clearing it first |
| `PlayerList_MarkSeen` | Records that a player was seen now (D_0062E210, the lobby's frame count, which the list orders by) |
| `PlayerList_Reset` | Opens the player list screen (the plaza's second screen 10) at its first step, with its state cleared (0x18 bytes) |
| `PlayerList_UiDispatch` | Runs one frame of the player list screen: step 0 builds it, step 1 runs it |
| `FriendPage_Open` | Opens the friends page (the plaza's second screen 9) at its first step |
| `FriendPage_BuildRows` | Builds the friend list page: counts the friends saved (of 50), clears the screen's widgets, makes the rows (FriendRows_Build) and the menu with one entry per ... |
| `FriendRows_Build` | Builds the widgets of a friend list or a list of message recipients, under header 0 or 1 (kind) |

### [user_search_f2.c](user_search_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UserSearch_OpenFromMenu` | Opens the user search from the plaza menu: puts it back to its first step and makes it the screen's page (2) |
| `UserSearch_TakeResults` | Takes the server's answer to a search that comes without a message (request 0x24): on success (state 2) it keeps where the user is, else marks a failure (state ... |
| `UserSearch_RunInDialog` | Runs the user search inside the friends page's dialog (FriendPage_Run, part 5, when the player picks "search" for a friend); when the search ends, that dialog ... |
| `UserSearch_TakeAnswer` | Takes the server's answer to a user search (request 0x1E): on success (state 2) where the user is, then it asks for their place message; on a failure (state 1) ... |
| `UserSearch_Open` | Puts the user search back to its first step (clears its 24 bytes of state) |
| `UserSearch_Step` | Runs one frame of the user search, by its state: 0 the opening (f2_func_005CFBF0), 1 the menu, 2 the search, 3 an id's name entry, 4 joining a found user |
| `UserSearch_StepMenu` | The search menu: three ids and "send". Confirm on an id edits it; confirm on "send" starts the search (sound 5 when no id is set); cancel leaves; and on a user ... |
| `UserSearch_IsJoinable` | Answers 1 when the chosen result was found in a plaza (kind 3) other than the one the player is in (another class, area or floor; the class is the lobby ... |
| `UserSearch_RunSearch` | The search: looks for the ids one after another, by the dialog's step: 0 start, 1 ask the server, 2 keep where the user is, 3 keep the failure |
| `UserSearch_StepStartSearch` | Empties the results, shows the "searching" box (message 0x64) and waits 16 frames, then asks the server |
| `UserSearch_StepKeepFailure` | Keeps the server's failure text as the result of the id just searched, then goes on to the next id |
| `List_BuildSearchRows` | Makes the user search list's widgets (its rows) from the screen's table of parts D_0024AB0C (by kind), each at its place, with the list's heading (room header ... |
| `JoinFound_Run` | Goes to a found user, by the dialog's step: 0 put up the "go there?" question (LobbyChoice_TakeEntry), 1 the player answers it (name_entry_kbd_menu3), 2 the ... |
| `JoinFound_StepCheckEntry` | After the wait, checks whether anything bars entry to the found user's plaza (Lobby_FindBlocker); enters it when nothing does, else keeps the reason for the ... |

### [user_search_request.c](user_search_request.c)

| Function | What it does |
|---|---|
| `LobbyReq_SearchUser` | LobbyReq_SearchUser: asks the lobby server where another player is (the server's question number 0x6703), for the "find a user" screen (Req: request) |

### [write_mail_f2.c](write_mail_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `WriteMail_RunInDialog` | Runs write mail inside the mailbox's dialog, a frame at a time; when it ends, the mailbox goes back to its first state |
| `WriteMail_Open` | Puts write mail back to its first step (its 0x18-byte state), so it builds its screen again |
| `WriteMail_Step` | Runs the write mail screen, a frame at a time, by its step: 0 set up, 1 the menu, 2 confirm the send, 3 type the text, 4 a recipient, 5 confirm the removal of ... |
| `WriteMail_StepMenu` | The write mail menu: rows 0 to 2 are the recipients, 3 the text, 4 send (refused with the error sound when there is no recipient); cancel leaves (answer 1) |
| `WriteMail_TypeText` | Types the mail's text on the software keyboard (up to 0x60, 96, letters), placed at x 76, y 280 (screen dots): step 0 opens it, step 1 follows it until the ... |
| `WriteMail_TakeSendAnswer` | Takes the server's answer to sending the mail (request 0x1D) and adds a line to the result message: the recipient's id and name with "sent" on success (result ... |
| `List_BuildOwnedRows` | Builds the write mail screen's widgets from table kind of the screen's table of parts D_0024AB08 (each with its picture, task and place), then the room header ... |
| `Footer_DrawMessages` | Widget task: the two button hints at the bottom of the write mail screen (y 408, size 18) |
| `MsgTarget_AnySet` | Answers 1 when any of the three recipients has an id, else 0 |
| `MsgTarget_Reset` | Puts the choice of a recipient (Recipient_Pick) back to its first part and clears the recipient being chosen |
| `Recipient_Pick` | Fills one recipient, a frame at a time: first the question "from the friend list?", then the friend list or typing the id |
| `Recipient_PickFriend` | Picks the recipient from the friend list: step 0 builds the list, step 1 runs the picker |
| `Recipient_StepOpenFriendList` | Builds the friend list's rows and widgets for picking, with the cursor at the top, and starts the friends' checks |
| `Recipient_TypeId` | Types the recipient's id: step 0 opens the software keyboard, step 1 follows it |
| `MsgTarget_OpenKeyboard` | Opens the software keyboard (at x 76, y 280 in screen dots) on a recipient's id (6 letters) and goes on a step |
| `MsgTarget_TakeFriend` | Takes the friend or mail sender chosen (w->edit) as the first recipient and opens write mail when the friends page's menu cursor (dlg->unkE) is on its first ... |
| `WriteMail_RunThenRestart` | The same as WriteMail_RunInDialog, for the message screens' dialog (message_dialogs_f2.c) |
| `WriteMail_StepSetup` | Write mail's first step: clears the widgets and builds the screen (table 0), then goes on to the menu |

Made by `tools/signs.py`.
