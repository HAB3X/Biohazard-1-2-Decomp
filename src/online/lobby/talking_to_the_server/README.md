# Talking to the server

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **talking to the server**

**This folder:** The messages to and from the lobby server.

## How it works

- The messages to and from the lobby server, and the screens that wait on them: the first notice, the room search, the connection error.
- Each step runs once a frame. The first notice fades in over 10 frames (a third of a second); a connection error waits 20 frames, then shows its message box.
- File 1 can search for a room and join it on its own (the automatic room choice).
- The commands are listed in docs/NETWORK.md.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [automatic_room_choice.c](automatic_room_choice.c)

| Function | What it does |
|---|---|
| `service_auto_room_flow` | Runs the automatic room choice for one frame, when no request from the server needs the screen first (FrontEnd_HandleRequests answers 0) |
| `dispatch_auto_room_flow` | File 2: runs the stage of the automatic room choice the work notes: 0 choose a character from the pick list (LobbyList_StepChoose), 1 enter the lobby, 2 find ... |
| `dispatch_auto_room_search` | File 1's room search, one step a frame, with the loading picture shown: 0 ask for the list of rooms (PlazaList_Request, an older name: it fetches the lobby's ... |
| `AutoRoom_RunFrame` | File 1, after a room was joined: runs its step: 0 bring the room up (MatchStart_Run: fade, ask the server, play the room's music and bring the players' figures ... |
| `AutoRoom_StartMatch` | File 1: starts the game from the joined room |

### [cnf_work_f1.c](cnf_work_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TitleNotice_Run` | The first notice when you choose Network Play, over the title picture: it fades in over 10 frames (a third of a second), waits 10 more and puts up the save ... |
| `NetFile_RunScreen` | The network settings file screen of File 1's network start, one step a frame (the front end's mode 2) |
| `ConnError_Show` | The connection error message, one frame at a time: after 20 frames it puts up the dialogue box and shows the message for the network library's error code (-2, ... |

### [cnf_work_f2.c](cnf_work_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CnfWork_Start` | Runs File 2's network front end |
| `CnfWork_SetMode` | Switches the front end to a new mode (screen), at its step 0 |
| `CnfWork_DrawBackground` | Draws the front end's background: two layers of one picture, each scrolling sideways at its own speed and starting over after 512 dots |
| `CnfWork_Draw` | The front end's drawing each frame: the scrolling background (while scrollBgOn is set) and the menu text, unless the front end has turned the menu's drawing ... |
| `NetFront_RunModes` | Runs the front end's current mode, one a frame, and picks the next mode from its answer |
| `NetFront_ModeStart` | Mode 0, the start: waits for the network screens to be ready, clears the front end's notes of the last run (its answers and states), puts in the default name ... |
| `CnfWork_AskFirstPage` | Mode 1: fades in, shows the first question (ready-made message 0x37, the question before network play starts) and waits |
| `CnfWork_ReadCard` | Mode 2: after a wait counted down in the front end's sub step (in frames), reads and checks the network settings file on the memory card (CnfWork_SetupCardJob, ... |
| `func_005CA3D0` | Mode 6, after the player chose to join: runs the network settings screens (run_settings_screens), passing them the yes/no font choice kept in the front end's ... |
| `CnfWork_Connect` | Mode 7: connects to the network (the same steps as File 1's connect_to_network), with the connecting picture and progress bar |
| `func_005CA660` | Mode 0x1A: reads one of the sixteen choice bytes of the network settings file (byte 0xC81, which check_option_flags checks; what it chooses is not known) and ... |
| `CnfWork_OpenStartPage` | Mode 0x23: opens KDDI's start page (CRS-top.jsp) in the web browser and waits for the browser to finish |
| `CnfWork_RunLobby` | Mode 0x25: after a wait counted down in the front end's sub step (in frames; the mode before sets it), clears the settings work, sets up the lobby and runs it |
| `NetFront_ModeLeave` | Modes 0x28, 0x2A and 0x2B: leaves the front end |
| `CnfWork_ShowConnectError` | The connection error page: after 20 frames (two thirds of a second), shows the error box with the message for the network library's error code (one message per ... |
| `CnfWork_SetupCardJob` | Sets the front end up for a memory card job: clears the card job's state (its steps and answers), keeps the job's kind (only kind 0 is run by ... |
| `CnfWork_RunCardJob` | Runs one frame of the memory card job: for kind 0, loads the card icon first, then runs the card steps and the memory card code's own frame (McActMain) |
| `CnfWork_RunCardSteps` | The memory card steps of the front end's card job, one step a frame (cardStep) |
| `CnfWork_CopyOutSettings` | Copies the network settings file into the place set aside for the file to write and sets its checksum (a number worked out from the file's bytes, so a damaged ... |
| `CnfWork_TakeReadSettings` | Takes the network settings file just read from the memory card, when its sixteen choice bytes are valid (check_option_flags) |

### [cnlbs.c](cnlbs.c)

| Function | What it does |
|---|---|
| `cnetGet_Login_UserID` | Copies a login user's id |
| `cnetGet_Login_UserHandle` | Copies a login user's handle name |
| `cnetGet_Login_UserMiniData` | Copies a login user's mini data |
| `cnetGet_Login_DecideUserMiniData` | Copies out the details of the player chosen to log in with (the chosen user's entry of the login users) |
| `cnLBS_RecvData` | Runs one frame of the lobby connection: takes up to four packets that have arrived from the server and handles each, then runs a little of any burst job |
| `cnLBS_Get_ServerMessage` | Copies the server's last message |
| `cnLBS_RequestPersonalDataChange` | Asks the server to change the player's personal data; cb gets the answer |
| `_cnet_CallBack_Result_PersonalDataChange` | Burst job 9's callback: the answer to changing or registering the personal data moves the job on |
| `__cnet_bgProg_RegistPersonalData` | Burst job 9, a little each frame: registers the player's personal details with the server (the form filled in when signing up) |
| `Lbs_StartPlazaBurst` | Starts burst job 2, which reads what was asked for (val's bits) about every plaza; cb hears each step |
| `_cnet_RecvFromLbs_AnswerPlazaNumOfPlaza` | The server answers with the number of plazas |
| `Lobby_ReadPlazaJoinedUsers` | Copies out the number of players in a plaza |
| `_cnet_RecvFromLbs_BothPlazaJoinUser` | The server tells how many users a plaza has |
| `Lbs_RefreshLobbyList` | Refreshes the lobby list: starts burst job 3 for the items the bit mask asks for; the callback gets the result |
| `_cnet_RecvFromLbs_AnswerLobbyNumOfLobby` | The server answers with the number of lobbies |
| `Lobby_ReadLobbyJoinedUsers` | Joined users of a lobby from its table entry (n - 1) |
| `_cnet_RecvFromLbs_BothLobbyJoinUser` | The server tells how many users a lobby has |
| `Cnet_GetLobbyStatusAt` | A lobby's status from its table entry (n - 1) |
| `Lobby_CopyExplanation` | Copies out a lobby's explanation text |
| `_cnet_RecvFromLbs_AnswerRoomNumOfRoom` | The server answers with the number of rooms |
| `Lobby_ReadRoomJoinedUsers` | Joined users of a room from its table entry (n - 1) |
| `_cnet_RecvFromLbs_BothRoomJoinUser` | The server tells how many users a room has |
| `cnLBS_Get_RoomStatus` | Copies out the status of room n (counted from 1) |
| `Lobby_ReadRoomName` | Copies a room's name from its table entry (n - 1) |
| `cnLBS_Read_RoomJoinInfo` | Asks the server how full a room is (its five counts); the callback gets the answer |
| `cnLBS_Set_RoomProperty` | Asks the server to set the property of the room the player made; the callback gets the answer |
| `cnLBS_Read_RoomRuleCount` | Asks the server how many rules a room has; the callback gets the answer |
| `cnLBS_Read_RoomNamePermission` | Asks the server whether a room's name may be changed; the callback gets the answer |
| `cnLBS_Get_RoomPasswordInfo` | Copies out whether a room has a password (its password information, from its table entry, n - 1) |
| `_cnet_RecvFromLbs_BothRoomPasswordInfo` | A room's password information from the lobby server: kept in the room's entry (marked received with flag 0x10) and as the last item received |
| `cnLBS_Get_RoomMemberList` | Copies member idx of the room's list: id, handle name and mini data |
| `_cnet_RecvFromLbs_AnswerRoomMember` | The server's answer with a room's members: reads them and reports to the request's callback |
| `RoomRule_RequestCaption` | Asks the server for the caption of one of a room's rules; the callback gets the answer |
| `RoomRule_RequestChoiceCount` | Asks the server how many choices one of a room's rules has; the callback gets the answer |
| `RoomRule_RequestChoice` | Asks the server which choice one of a room's rules has now; the callback gets the answer |
| `_cnet_RecvFromLbs_AnswerRoomNumOfRule` | The answer with the number of rules in the room: keeps it and reports to the request's callback |
| `_cnet_RecvFromLbs_AnswerRuleListHeadWord` | The server's answer with a rule's caption: keeps it in the rule table and reports to the request's callback |
| `_cnet_RecvFromLbs_AnswerRoomSetFinish` | The server's answer to finishing a new room's settings: gives the result to the request's callback |
| `Lobby_AskRoomTimeLeft` | Asks the server how much time a room has left; the callback gets the answer |
| `__cnet_SendReq_RoomRestTime` | Asks how much time the room has left (message number 0x6409); returns the packet's sequence number (the number that matches the answer to this question) |
| `__cnet_CallBack_Result_Plaza_NumOfPlaza` | Burst job 2's callback for the plaza count: moves the job on |
| `Cnet_GetAnnexMember` | Copies member idx of the annex's list: id, handle name and mini data |
| `__cnet_Recv_AnnexMember` | Receives the annex's member list |
| `__cnet_Recv_LobbyMember` | Receives the lobby's member list |
| `__cnet_Recv_MemberSub` | Reads a member list: up to 4 members, each a 272-byte record (0x110: id, handle name and 240-byte short record), skipping any parts the server sends after the ... |
| `_cnet_RecvFromLbs_NoticeMailMessage` | Mail has come for the player: reads it and raises event 3, on which the front end keeps the mail, marks it new and plays the arrival sound (File 2's handler, ... |
| `cnLBS_Read_PlazaJoinUser` | Asks the server how many users a plaza has; the callback gets the answer |
| `cnLBS_Read_PlazaStatus` | Asks the server for a plaza's status; the callback gets the answer |
| `cnLBS_Get_PlazaStatus` | Copies out the status the server last gave for a plaza |
| `cnLBS_Read_PlazaExplain` | Asks the server for a plaza's explanation; the callback gets the answer |
| `cnLBS_Read_LobbyJoinUser` | Asks the server how many users a lobby has; the callback gets the answer |
| `cnLBS_Read_LobbyStatus` | Asks the server for a lobby's status; the callback gets the answer |
| `_cnet_RecvFromLbs_AnswerLobbyExit` | The server's answer to leaving a lobby: forgets the lobby the player was in when it went well, and reports to the request's callback |
| `cnLBS_Read_RoomAllocation` | Starts burst job 4, which reads what was asked for (val's bits) about every room; cb hears each step |
| `cnLBS_Read_RoomName` | Asks the server for a room's name; the callback gets the answer |
| `cnLBS_Read_RoomExplain` | Asks the server for a room's explanation; the callback gets the answer |
| `_cnet_RecvFromLbs_BothRoomExit` | The server's answer to leaving a room: forgets the room the player was in when it went well, and reports to the request's callback |
| `Mail_RequestSend` | Sends a mail message to another player; the request's answer function (cb) gets the server's answer |
| `__cnet_SendReq_MatchEntry` | Sends the request to enter the room's match (enter 1) or take the entry back (enter 0); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerSetRoomProperty` | The server's answer to setting a room's property: reports it to the request's callback |
| `_cnet_RecvFromLbs_NoticeRoomCommer` | Someone came into the player's room: reads who it was |
| `_cnet_RecvFromLbs_NoticeRoomLeaver` | Someone left the player's room: reads who it was |
| `cnLBS_Read_RoomRuleAllocation` | Starts burst job 5, which reads all of the given room's rules; cb hears each step |
| `__cnet_SendReq_RoomMember` | Sends the request for a room's member list; returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerSearchUser` | The server's answer to a player search: reads where the player is and reports to the request's callback |
| `_cnet_RecvFromLbs_AnswerTopPageJump` | The server's answer to jumping back to the top page: forgets the plaza, lobby and room the player was in, and reports to the request's callback |
| `_cnet_RecvFromLbs_BothGameJoin` | The server's notice or answer about joining a game: reports it with event 13 (neither game's front end registers a handler for event 13, so nothing more ... |
| `_cnet_RecvFromLbs_NoticePlazaRemove` | The server took a plaza away (closed it with the player in it): keeps its message and raises event 9; on File 2's plaza menu the front end copies the message ... |
| `_cnet_RecvFromLbs_NoticeLobbyRemove` | The server took a lobby away: keeps its message and raises event 10 |
| `_cnet_RecvFromLbs_NoticeRoomRemove` | The server took a room away: keeps its message and raises event 11 |
| `_cnet_CallBack_Result_Plaza_PlazaStatus` | The answer to one of burst job 2's plaza requests: tells the job's callback and marks the step done (1) or failed (2) |
| `_cnet_CallBack_Result_LobbyCount` | The answer to burst job 3's lobby count request: marks the step done (1) or failed (2) |
| `_cnet_CallBack_Result_LobbyAllocation` | The answer to one of burst job 3's lobby requests: tells the job's callback and marks the step done (1) or failed (2) |
| `_cnet_CallBack_Result_Room_NumOfRoom` | The answer to burst job 4's room count request: marks the step done (1) or failed (2) |
| `_cnet_CallBack_Result_RoomJoinJoinUser` | The answer to one of burst job 4's room requests: tells the job's callback and marks the step done (1) or failed (2) |
| `_cnet_RecvFromLbs_MatchEntry` | The server's answer to entering a match: gives the result to the request's callback |
| `Lobby_PlayCancelSound` | Plays the cancel sound (sound 2 of bank 12) |
| `_cnet_RecvFromLbs_AnswerRuleControl` | The server's answer with which choices of a rule go with which: keeps them in the rule table and reports to the request's callback |
| `_cnet_RecvFromLbs_MatchOpponentInfo` | The answer with one player of the match: keeps their id, handle and details, then asks for the next player; after the last one it asks for the players' status |
| `_cnet_RecvFromLbs_MatchOpponentStatus` | The answer with one player's status in the match: keeps it and asks for the next player's; after the last one it asks for the battle code (a code the server ... |
| `U8Val` | Out: v as a whole number |
| `__cnet_bgProg_ReadRoomAllocation` | Burst job 4, a little each frame: fills in the room list the player sees |
| `__cnet_bgProg_ReadPlazaAllocation` | Burst job 2, a little each frame: fills in the plaza list, as __cnet_bgProg_ReadRoomAllocation does for rooms |
| `__cnet_bgProg_ReadLobbyAllocation` | Burst job 3, a little each frame: fills in the lobby list, as __cnet_bgProg_ReadRoomAllocation does for rooms, asking about a few lobbies at a time |
| `_cnet_RecvFromLbs_AnswerAnnexExit` | The server's answer to leaving the annex: gives the result to the request's callback |
| `Annex_RequestPlayerCount` | Asks how many players are in the annex; the callback gets the answer |
| `__cnet_SendReq_MatchBattleCode` | Asks for the game session (0x6915 GAMESESSION) |
| `__cnet_SendReq_AnnexExit` | Sends the request to leave the annex (0x6211); returns the packet's sequence number |
| `__cnet_SendReq_RoomProperty` | Asks for a room's property; returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerPersonalDataRegisted` | The answer to the registration of the personal data: reports the result to the request's callback |
| `cnLBS_Read_RoomStatus` | Asks for a room's status; cb is the callback |
| `Room_RequestLeave` | Sends request 0x6501 (the message number of "leave the room"), which leaves the room; cb is the callback |
| `cnLBS_Read_RoomProperty` | Asks for a room's property; cb is the callback |
| `cnLBS_Read_RoomPasswordInfo` | Asks for a room's password information; cb is the callback |
| `_cnet_RecvFromLbs_AnswerRuleListName` | The name of one choice of a room's rule: stores it in the rule table and marks it received |
| `Room_GetRestTime` | Gives the time the room has left, as the server last sent it (its unit is not shown in the code); a is not used |
| `__cnet_SendReq_SendMail` | Sends a mail to the user with the 6-byte id user_id (request 0x6704); returns the packet's sequence number |
| `__cnet_SendReq_SearchUser` | Searches for the user with the 6-byte id user_id (request 0x6703); returns the packet's sequence number |
| `__cnet_SendSet_PersonalDataName` | Sends the name of the personal data (0x6182) |
| `__cnet_SendSet_PersonalDataZip` | Sends the postcode of the personal data (message number 0x6183) |
| `__cnet_SendSet_PersonalDataAddress` | Sends the address of the personal data (0x6184) |
| `__cnet_SendSet_PersonalDataTelephone` | Sends the telephone number of the personal data (0x6185) |
| `__cnet_SendSet_PersonalDataAge` | Sends the age of the personal data (0x6186) |
| `__cnet_SendSet_PersonalDataMailAddress` | Sends the mail address of the personal data (0x6187) |
| `__cnet_SendReq_PersonalDataRegisted` | Ends the registration of the personal data (request 0x6188); returns the packet's sequence number |
| `__cnet_ClearEntryFloorInfo` | Forgets the plaza (kind 0), lobby (1) or room (2) the player is in |
| `__cnet_SetEntryFloorInfo` | The plaza (kind 0), lobby (1) or room (2) the player asked to enter is now the one the player is in |
| `_cnet_RecvFromLbs_AnswerPlazaName` | A plaza's name: stores it in the plaza table and as the last received item |
| `_cnet_RecvFromLbs_BothPlazaStatus` | A plaza's status: stores it in the plaza table and as the last received item |
| `_cnet_RecvFromLbs_BothPlazaExplain` | A plaza's explanation: stores it in the plaza table |
| `_cnet_RecvFromLbs_AnswerLobbyName` | A lobby's name: stores it in the lobby table and as the last received item |
| `_cnet_RecvFromLbs_BothLobbyStatus` | A lobby's status: stores it in the lobby table and as the last received item |
| `cnLBS_Read_LobbyExplain` | Asks for a lobby's explanation; cb is the callback |
| `_cnet_RecvFromLbs_AnswerLobbyExplain` | A lobby's explanation: stores it in the lobby table |
| `_cnet_RecvFromLbs_BothRoomStatus` | A room's status: stores it in the room table and as the last received item |
| `_cnet_RecvFromLbs_BothRoomName` | A room's name: stores it in the room table and as the last received item |
| `_cnet_RecvFromLbs_BothRoomExplain` | A room's explanation: stores it in the room table |
| `cnLBS_Get_RoomProperty` | Gives a room's property |
| `_cnet_RecvFromLbs_BothRoomProperty` | A room's property: stores it in the room table |
| `cnLBS_Get_RoomLeaveUser` | Copies out the record of the user who left the room |
| `__cnet_SendReq_RoomPasswordPermission` | Asks whether the room's password may be set (0x6602); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerAppointJump` | The answer to an "appoint jump", a jump straight to a chosen place (as when following another player): the player is now in its plaza, lobby and room, and the ... |
| `cnLBS_Send_ChatBinaryTU` | Sends a binary message (data for the game, not text for the player to read, such as the match data) to one user (to is the user's 6-byte id); cb is the callback |
| `_cnet_RecvFromLbs_AnswerRuleListPermission` | The permission of a room's rule (whether the room's maker may change it): stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRuleListNow` | The current choice of a room's rule: stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRuleListNumOf` | The number of choices of a room's rule: stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRoomRestTime` | The time a room has left: stores it (the answer's first number is read and thrown away; the unit of the time is not shown in the code) |
| `__cnet_SendSet_ChatBinaryTU` | Sends a binary message to the user with the 6-byte id to (request 0x670D); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerChatBinaryTU` | The answer to a binary message to one user: reports the result to the request's callback |
| `_cnet_RecvFromLbs_NoticeChatBinaryTU` | A binary message from one user: keeps the sender and the data and raises event 0xC. Runs when that message from the server arrives (the connection code finds ... |
| `__cnet_SendReq_MatchMcsIpAddr` | Asks for the match's game server address (message 0x6916, which the server's own list calls GSINFO; the name says MCS IP address, a network address) |
| `__cnet_SendReq_AnnexJoinUser` | Asks for the number of players in the annex (message 0x6212, which the server's own list calls AGLPLAYERCNT); returns the request's sequence number (the number ... |
| `__cnet_SendReq_SetRoomProperty` | Sets the room's property; returns the packet's sequence number |
| `_cnet_RecvFromLbs_BothRoomJoinInfo` | A room's join information: stores its five halfwords in the room table |
| `_cnet_RecvFromLbs_AnswerLobbyMatchEntry` | The server's answer to signing up for a match in the lobby (the lobby's match entry, the list of players waiting to start): gives the result to the request's ... |
| `__cnet_SendReq_MatchGameRule` | Asks for the match's game rule (request 0x6914; the src line's GAMEDIFF suggests the rule is the difficulty, which the code here does not show) |
| `__cnet_SendReq_RoomSetFinish` | Ends the settings of a new room (request 0x660C); returns the packet's sequence number |
| `__cnet_SendReq_RoomJoinInfo` | Asks for a room's join information (request 0x640B); returns the packet's sequence number |
| `__cnet_Recv_RoomMember` | Clears the room's member list and reads it from the received packet |
| `__cnet_SendReq_AnnexMember` | Asks for the members of the annex (request 0x6213); returns the packet's sequence number |
| `__cnet_SendReq_RoomNamePermission` | Asks whether the room's name may be changed (0x6601); returns the packet's sequence number |
| `__cnet_Send_PatchFinish` | Answers the server's message 0x6125, the end of a patch (a download of updated game files from the server); returns the packet's sequence number |
| `__cnet_SendReq_RoomPasswordInfo` | Asks for a room's password information (request 0x6405); returns the packet's sequence number |
| `__cnet_SendReq_RuleListHeadWord` | Asks for the caption of a room's rule (request 0x6604); returns the packet's sequence number |
| `__cnet_SendReq_RuleNumOfChoice` | Asks how many choices a room's rule has (request 0x6607); returns the packet's sequence number |
| `__cnet_SendReq_RuleListNow` | Asks for the current choice of a room's rule (request 0x6606); returns the packet's sequence number |
| `RoomRule_AskEditable` | Asks whether one of a room's rules may be changed (0x6605); returns the packet's sequence number |
| `Lbs_RequestFileList` | Asks the server for the list of files to download (0x6881); returns the packet's sequence number |
| `__cnet_SendReq_NumOfRule` | Asks how many rules a room has (request 0x6603); returns the packet's sequence number |
| `cnLBS_Get_RecvMessage` | Copies out the received mail: a the sender's id (8 letters), b the sender's name (20), c the text; each may be 0 when not wanted |
| `_cnet_RecvFromLbs_AnswerSendMail` | The answer to a sent mail: reports the result to the request's callback |
| `__cnet_Recv_MailMessage` | Reads a mail's three texts (the sender's id, the sender's name and the body) from the message that came |
| `cnLBS_Get_SerchUserPlace` | Gives the place of the user a search found: the numbers of their plaza, lobby and room, and a byte for the kind of place |
| `cnLBS_Get_SerchUserPlaceMessage` | Copies out the text that came with the user a search found |
| `__cnet_Recv_SearchUser` | Reads a user search's answer: the place of the user and a text; the leading string is dropped, and one byte (just before the kind of place) is read but given ... |
| `_cnet_RecvFromLbs_RequestAdminMessage` | A message from the server's administrator: keeps its two texts (the sender's name and the body) and raises event 4, on which the front end keeps it as a ... |

### [cnlbs_f2.c](cnlbs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UserSearch_TakeAnswerF2` | Takes the lobby server's answer to "where is this player?". If the search worked, it reads where the player is (which plaza, lobby and room, and what kind of ... |
| `UserSearch_RequestByIdF2` | Asks the lobby server to find a player by their id (server request 0x6707) |
| `Cnet_SendAfterEchoTest` | Sends lobby server message 0x61A1, which carries nothing but its number |
| `Cnet_GetPlazaCountF2` | Gives the number of plazas (the lobby server's top level) the server reported |

### [cnlbsd.c](cnlbsd.c)

| Function | What it does |
|---|---|
| `_cnet_CallBack_Result_Rule_NumOfRule` | The server's answer to one of burst job 5's single requests (the rule count, the name and password permissions): marks the job's answer 1 when it worked ... |
| `_cnet_CallBack_Result_RoomRuleCaption` | The server's answer to one of burst job 5's rule requests: tells the job's caller (its callback) that one more answer came (val 2, id 0xB), so the room screen ... |
| `__cnet_bgProg_ReadRoomRule` | Burst job 5, one step each frame: reads all of one room's rules (the job keeps which room) into the client's rule table, then tells the caller's answer ... |

### [cnlbse.c](cnlbse.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_AnswerMiniDataRegist` | The server's answer to saving the player's short profile (the details other players see): passes the result back to the code that asked |
| `_cnet_CallBack_Result_RoomSetFinish` | Hears the server's answer to "the new room's settings are all sent" and leaves the result for the room setup job (burst job 6): 1 when it went through, 2 when ... |
| `__cnet_Recv_GameJoin` | Reads the answer about the game being joined; the answer holds nothing to read, so this does nothing |
| `__cnet_Recv_NumOfPiece` | Reads a count of plazas, lobbies or rooms (a 2-byte number) from the answer into d |
| `_cnet_RecvFromLbs_AnswerAnnexEntry` | The server's answer to going into the annex: passes the result back to the code that asked |
| `_cnet_RecvFromLbs_AnswerAnnexMember` | The server's answer with the list of players in the annex: reads the list when the answer is good, then passes the result back to the code that asked |
| `_cnet_RecvFromLbs_NoticeAnnexCommer` | Someone came into the annex: reads who it was (kind 4 of _sub_InOutRoomMember: an arrival in the annex), and the annex screen adds them to its list (event 0x24) |
| `_cnet_RecvFromLbs_AnswerLobbyMember` | The server's answer with the list of players in the lobby: reads the list when the answer is good, then passes the result back to the code that asked |
| `_cnet_RecvFromLbs_NoticeLobbyLeaver` | Someone left the lobby: reads who it was (kind 1 of _sub_InOutRoomMember: kinds 0 and 1 are arrivals in and departures from the lobby, 2 and 3 a room, 4 and 5 ... |
| `_cnet_RecvFromLbs_NoticeLobbyCommer` | Someone came into the lobby: reads who it was (kind 0 of _sub_InOutRoomMember: an arrival in the lobby) |
| `Annex_RequestEntry` | Asks the server to let the player into the annex (command 0x6210) |
| `__cnet_SendReq_AnnexEntry` | Sends the message that asks to go into the annex (command 0x6210) |
| `_cnet_RecvFromLbs_RequestConnectionPair` | The server asks for the login key, early in the login |
| `_cnet_RecvFromLbs_RequestFirstData` | The server asks for the login's first data (the game's version and the player's keyboard and network details), during the login |
| `cnLBS_Send_UserMiniData` | Saves the player's short profile (the details other players see, data bytes long) on the server |
| `cnLBS_Read_MatchEntryJoinUser` | Asks the server which players in a room have signed up for the game about to start |
| `__cnet_bgProg_RoomSetRule` | Burst job 6, run one step each frame (30 a second) while a new room is set up |
| `RoomRule_AskChoiceName` | Asks for the name of one choice of one rule of a room (command 0x6608), for example the name of a difficulty level |
| `__cnet_SendReq_RoomSetPassword` | Sends the new room's password (command 0x660A) |
| `__cnet_SendReq_RoomSetRule` | Sends the choice for one rule of the new room (command 0x660B) |
| `__cnet_SendReq_AppointJump` | Asks to jump straight to a chosen plaza, lobby and room (command 0x6209), without going through each list |
| `__cnet_SendReq_RoomSetName` | Sends the new room's name (command 0x6609) |
| `__cnet_SendReq_RuleControl` | Asks for the control values of one choice of a room's rule (command 0x660E; what the values hold is not known yet) |
| `__cnet_SendReq_DlData` | Asks for one part of a file being downloaded from the lobby server (command 0x6882): the file's number in the server's list, where the part starts (in bytes ... |
| `__cnet_Recv_ByteString` | Reads one byte, then a text, from the answer: a rule's number and its caption, as the room settings screen shows them |
| `__cnet_SendReq_RoomEntry` | Goes into a room with its password (command 0x6406) |
| `__cnet_Recv_PieceName` | Reads a plaza's, lobby's or room's number (a 2-byte number), then its name (a text, its length first), from the answer |
| `__cnet_Recv_PieceStatus` | Reads a plaza's, lobby's or room's number (a 2-byte number), then its status byte (what each value stands for is not known yet), from the answer |
| `__cnet_Recv_PieceExplain` | Reads a plaza's, lobby's or room's number (a 2-byte number), then its description (a text, its length first), from the answer |
| `__cnet_SendReq_RoomCreate` | Makes a new room with the given number (command 0x6407) |
| `_cnet_RecvFromLbs_AnswerLobbyMatchEntryUser` | The answer to, or news of, command 0x640F. When it is good, keeps the three 2-byte numbers it holds in CnetSys_w; nothing we have found reads them back, and ... |
| `_cnet_RecvFromLbs_BothAnnexJoinUser` | The number of players in the annex, as an answer or as news: keeps it (Cnet_GetAnnexPlayerCount gives it out), then raises event 0x23, whose listener updates ... |
| `Annex_RequestMemberList` | Empties the annex's member list and asks the server for it again |
| `_cnet_RecvFromLbs_AnswerMatchEntryUser` | The answer with a room's two player counts for the game about to start: reads the room's number and the two counts into the room table, marks the counts as ... |
| `_cnet_RecvFromLbs_NoticeMatchEntryUser` | News that the two player counts for the game about to start changed in the player's own room: stores them in that room's entry (the player's room number is ... |
| `_cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList` | News of a player in a room signing up for the game about to start: clears the spare member entry, then, only when the room number in the news is the player's ... |
| `cnLBS_Init_LoginLobbyServer` | Clears the lobby client before a login: turns the connection's "active" mark off, empties all 128 waiting requests and the 12 burst jobs, forgets the plaza, ... |
| `cnLBS_LoginLobbyServer` | Starts a login to the lobby server as burst job 0: keeps the login settings, clears the login's notes, the echo timings, the user list, the warning message and ... |
| `cnLBS_Set_LoginFirstData` | Keeps the first data the game sends during the login (the game's version text and the player's keyboard and network details) |
| `cnetGet_Login_NoOfUserAccount` | Gives the number of accounts the server listed for this player (at most 3) |
| `cnetGet_Login_DecideUserID` | Copies out the id of the account logging in (the fourth entry of the login's user list, where cnLBS_Send_LoginUserAccount keeps it) |
| `cnetGet_Login_DecideUserHandle` | Copies out the handle (the name others see) of the account logging in |
| `_cnet_RecvFromLbs_AnswerEchoPacket` | An echo (a test message the server sends straight back) came back, during the login: adds the time it took (the receive counter times 16; the unit is not known ... |
| `_cnet_RecvFromLbs_AnswerUserId` | The server's answer to the account the player logs in as, at the end of the login |
| `_cnet_RecvFromLbs_NoticePatchData` | A part of a patch (an update to the game's online code that the server sends at login): adds it to the download while the login job runs |
| `_cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList` | The answer to command 0x6413: the entry type (a byte; what each value stands for is not known yet) of each player in the room who has signed up for the game |

### [cnlbsf.c](cnlbsf.c)

| Function | What it does |
|---|---|
| `__cnet_SendAns_WarningMessage` | Tells the server what the player did with its login warning message (command 0x6105): 1 when the player read it, 0 when the game skipped it |
| `__cnet_SendReq_TopInformation` | Sends the request for the server's top information (command 0x614C): the news notice the player sees after logging in |
| `cnLBS_Get_LoginWarningMessage` | Copies the server's login warning message into d, for the login screen to show |
| `_cnet_RecvFromLbs_AnswerBillEstimate` | File 1's reader for the server's bill estimate (command 0x6142, what the online service would cost): it does nothing: File 1 keeps a reader for the message but ... |
| `_cnet_RecvFromLbs_AnswerUserBinary` | The server's answer to command 0x6143 (what it asks is not known yet; nothing we have found sends it): passes the result back to the code that asked |
| `cnLBS_Get_TopInformation` | Copies the server's top information (the news notice) into d, for the notice screen to show |
| `__cnet_SendReq_MatchOpponentStatus` | Asks the server for the status of one player of the game about to start (command 0x6917), by the player's place in the game's list (counting from 1; what the ... |

### [cnlbsg.c](cnlbsg.c)

| Function | What it does |
|---|---|
| `__cnet_SendSet_ConnectionPair` | Answers the server's request for the login key (command 0x6101) with the key and the password of the login |
| `__cnet_SendSet_LoginFinish` | Tells the server that the login is done (command 0x6141), so the player moves on from the login screens into the lobby |
| `__cnet_SendSet_TelephoneNumber` | Answers the server's request (command 0x6102) with the telephone number from the login settings (the online service's accounts were tied to a telephone line) |
| `__cnet_SendSet_MiniDataRegist` | Saves the player's short profile on the server (command 0x6190): len bytes of data, scrambled |
| `__cnet_SendReq_EchoPacket` | Sends an echo (command 0x600E): a test message the server sends straight back, holding the text "0". It first sets the receive counter to 0, so the time until ... |
| `__cnet_Recv_UserIDandHandle` | Reads the accounts the server lists for this player, 3 at most: for each, its id (8 bytes), its handle (16 bytes; the name others see) and its short profile ... |
| `_cnet_RecvFromLbs_AnswerPersonalDataChange` | The server's answer to changing the player's personal details (name, address, telephone and the like; command 0x6181): passes the result back to the code that ... |
| `Lobby_AskMatchEntry` | Signs the player up for the game about to start in their room (enter 1), or takes the sign-up back (enter 0) |
| `_cnet_RecvFromLbs_MatchBattleCode` | The answer with the game's code (command 0x6915; a text the game servers use to tell games apart): keeps the text in the game's information, then asks for the ... |
| `_cnet_RecvFromLbs_MatchGameRule` | The answer with the game's rules (command 0x6914, a text): keeps the text in the game's information, then asks for the game server's address |
| `_cnet_RecvFromLbs_AnswerChatMessageTU` | The server's answer to a chat line sent to one player (TU: "to user"): passes the result back to the code that asked |
| `_cnet_RecvFromLbs_MatchStart` | News that the game is starting: raises event 1, which the room screens hear (File 1's listener is ServerMessage_BlockOnScreens, File 2's RoomScreen_NoteUpdate) |
| `__cnet_SendReq_PersonalDataChange` | Asks to start changing the player's personal details (command 0x6181: name, post code, address, telephone, age and mail address follow as their own messages) |
| `_cnet_RecvFromLbs_NoticePatchStart` | News that the server starts to send a patch (an update to the game's online code, sent at login) |
| `__cnet_Recv_PatchStart` | Reads a patch's details from the message just received: a text holding its two names, a 2-byte number (what it holds is not known yet), its version and its ... |
| `__cnet_Recv_PatchData` | Adds one part of a patch to the download space: reads two 2-byte numbers (the second is the part's length in bytes; the first is not used here), copies that ... |
| `_cnet_RecvFromLbs_RequestPatchFinish` | The server says the whole patch is sent |
| `cnLBS_Get_PatchInformation` | Gives the patch's details in p (28 bytes, cleared first): its version (4 bytes), then its first name (10 characters) and its second name (4 characters) |
| `cnLBS_Init_LobbyBgBurstProcess` | Clears all 12 burst jobs (the jobs of several messages, such as the login) |
| `__cnetSub_Return_BgProcess` | US File 1 takes the result by address, copies it, and matches the reply's command as well as its sequence |
| `__cnetSub_Run_BgProcess` | Runs one step of the lobby client's background work, each frame (30 a second): every waiting request whose state is 2 (it has a step to run while it waits) and ... |
| `__cnet_SendReq_MatchRejection` | Tells the server the game is refused (command 0x6918) |
| `_cnet_RecvFromLbs_AnswerPersonalRecordHeader` | The header of the player's record (the answer that starts it; part of burst job 8, which reads the record): how many types of entry it has, and the type of each |
| `_cnet_RecvFromLbs_AnswerPersonalRecordData` | One row of the player's record (part of burst job 8) |
| `_cnet_RecvFromLbs_AnswerPersonalRecordVide` | The rest of one row of the player's record (part of burst job 8): reads which part and row it is, then a text and six single bytes into that row (what they ... |
| `__cnet_SendSet_FirstData` | Answers the server's request for the login's first data (command 0x6103): three single bytes, the game's version text (10 characters, scrambled) and eight ... |
| `__cnet_SendReq_UserID` | Sends the id (6 characters) and handle of the account logging in (command 0x6132) |
| `__cnet_Recv_UserID` | Reads the 8-byte id the server gives the account logging in, into the fourth entry of the login's user list |
| `__cnet_SendSet_ChatMessage` | Sends a chat line: the text (len bytes, scrambled), then its kind (a byte from the caller, which the chat code sets) |
| `cnLBS_MatchStart` | Tells the server to start the room's game (command 0x6508) |
| `cnLBS_Read_MatchInfomation` | Starts reading the information of the game about to start, as burst job 7: clears the game's information, sends the first question (how many players the game ... |
| `_cnet_RecvFromLbs_MatchJoin` | The answer with the number of players in the game (command 0x6911): keeps it as the first byte of the game's information, then asks for the player's side |
| `_cnet_RecvFromLbs_MatchPlSide` | The answer with the player's side in the game (command 0x6912): the server counts sides from 1, the game from 0, so it takes 1 off (0 stays 0) and keeps it as ... |
| `_cnet_RecvFromLbs_MatchGameServerAddr` | The answer with the game server's address and port (the number that picks the program on that computer; command 0x6916): keeps both, then ends the reading of ... |
| `__cnet_SendReq_MatchJoin` | Asks how many players the game has (command 0x6911), the first question when the game's information is read |
| `__cnet_SendReq_MatchPlSide` | Asks for the player's side in the game (command 0x6912), sending side (its only caller sends 0) |
| `__cnet_SendReq_MatchOpponentInfo` | Asks for the details of one player of the game (command 0x6913), by the player's place in the game's list (counting from 1; what the details hold is not known ... |
| `cnLBS_Get_MatchInfomation` | Copies the game's information into d: the player count, the player's side, the game's code and rules, and each player's details |
| `cnLBS_Get_GameServerAddress` | Gives the game server's address and port, in the form the network library wants: the address's four bytes put together with the first in the lowest place, and ... |
| `cnLBS_Get_ChatMessage` | Copies the last chat line received into d: the sender, the text and four more bytes |
| `_cnet_RecvFromLbs_NoticeChatMessage` | A chat line from another player: keeps the sender's 8-byte id, a 16-byte field (not known yet), the text (up to 256 bytes) and four single bytes after it (not ... |
| `cnLBS_Get_ChatBinary` | Copies the last data message received into d (a chat message that carries data, not text, from one game to another) |
| `_cnet_RecvFromLbs_NoticeChatBinary` | A data message from another player (a chat message that carries data, not text): keeps the sender's 8-byte id and the 0x300 bytes (768) of data, then raises ... |
| `_cnet_RecvFromLbs_NoticeChatMessageTU` | A chat line sent to the player alone (TU: "to user"): keeps it as _cnet_RecvFromLbs_NoticeChatMessage does (sender, 16-byte field, text, four bytes after it), ... |
| `__cnet_Return_MatchInformation` | Ends the reading of the game's information (burst job 7) and tells the job's function res (0 done, -1 failed) |

### [cnlbsh.c](cnlbsh.c)

| Function | What it does |
|---|---|
| `cnLBS_LogoutLobbyServer` | Asks the lobby server to log the player out; cb hears the answer |
| `_cnet_RecvFromLbs_AnswerLogOut` | Handles the server's answer to the log-out request (0x6002): 0 for the callback when it went through, else -1 and the server's message is kept |
| `_cnet_RecvFromLbs_AnswerShutDown` | The server's answer to the request to close the connection (command 0x6006), as _cnet_RecvFromLbs_AnswerLogOut does it: the request's function hears 0 when it ... |
| `_cnet_RecvFromLbs_NoticeShutDown` | The server says it is shutting down: keeps its message and raises event 2, whose handler (flag_server_notice_1) has the lobby show the notice |
| `_cnet_RecvFromLbs_NoticeShutDownOpponent` | The server says another player was cut off (notice 0x6004): raises event 6; on the game start screen its handler marks the start failed |
| `_cnet_RecvFromLbs_NoticeMatchCancel` | The server cancels the match being set up: keeps its message and raises event 7; on the game start screen its handler (mark_mode5_notice_state2) marks the ... |
| `_cnet_RecvFromLbs_NoticeLobbyFull` | The server says the lobby is full: keeps its message and raises event 8, whose handler (flag_server_notice_2) has the lobby show the notice |
| `cnLBS_Set_RoomRuleFinish` | Tells the server a new room's rules are all sent; cb hears the answer |
| `__cnet_Recv_ServerMessage` | Copies the text message in the packet just received into CnetSys_w.srvmsg, cleared first |

### [file_download.c](file_download.c)

| Function | What it does |
|---|---|
| `async_request_begin` | async_request_begin: starts downloading the lobby's files from the server |
| `cnLBS_Get_FileDownloadInfo` | Gives the downloaded files: how many (into count), and the list (into list) saying where each one is in memory and its size in bytes |
| `Download_RequestFileList` | Asks the lobby server for the list of files to download (command 0x6881) |
| `read_file_sizes_answer` | Takes the server's answer to "which files are there?": how many, and each one's size in bytes |

### [front_end_menu_screen.c](front_end_menu_screen.c)

| Function | What it does |
|---|---|
| `FrontMenu_Run` | Runs front end screen 10 (in File 1 the lobby's main menu) each frame while it is up (FrontEnd_RunFrame calls it): its first frame sets it up ... |
| `FrontMenu_Setup` | Sets screen 10 up on its first frame: clears the screen's leftover buttons and boxes (clear_overlay_callback_pool) and its 32 bytes of step notes, then runs ... |
| `FrontMenu_RunStep` | Each frame of screen 10 after the first: sets a byte of the screen's notes (unk456) to 1 (what it marks is not known yet), then runs the screen's current step |
| `func_005BF800` | Runs the step of screen 10 (in File 1 the lobby's main menu) held in the screen's step notes: 0 the first step, 1 the cursor (File 1 also has 2, the next ... |
| `FrontMenu_FirstStep` | Screen 10's first step in File 1 (the lobby's main menu): puts up the menu's buttons from menu table 0x1F, with the cursor on the choice made last time (the ... |
| `FrontMenu_MoveCursor` | File 2's screen 10, each frame: two shoulder buttons (button bits 0x800 back and 0x400 on) switch between its two lists (three when the plaza table's last ... |

### [lb_bz23.c](lb_bz23.c)

| Function | What it does |
|---|---|
| `cnLbc_Set_NgServerId` | Notes that the lobby server just tried did not work, so the next try picks another ("Ng" is "no good"; the name is Monster Hunter's) |
| `Lobby_StartOver` | Lobby_StartOver: takes the player back to the start of the online lobby after the link to the lobby server is lost or dropped on purpose |

### [lb_cli.c](lb_cli.c)

| Function | What it does |
|---|---|
| `cnLbc_CheckInFloorOrder` | Gives back the number of the place the player chose at one level of the lobby: level 0 the plaza, 1 the lobby, 2 the room (bytes 0, 4 and 8 of the chosen-place ... |
| `get_selected_room_field` | Gives back one of three values the offline game takes when an online game starts (start_game_from_lobby keeps them for it; File 2's Session_PickVariant reads ... |
| `CallBack_Event_RoomProperty` | Hears event 0x29, news that a room's properties changed (the room's settings word; what each part holds is not known yet): reads them for the room the server ... |
| `CallBack_Event_RoomCapacity` | Hears event 0x1D, news of how full a room is: reads the room's five player counts (what each counts is not known yet) for the room the server named last into ... |
| `check_top_information_level` | Gives back 1 when the server's top information (the news the lobby shows at its start) is for this player, else 0 |

### [lb_cli_f1.c](lb_cli_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CallBack_Event_RoomStatus` | CallBack_Event_RoomStatus: keeps a lobby room's status when the server reports it (open, full, playing...) |

### [lbs_send_rule.c](lbs_send_rule.c)

| Function | What it does |
|---|---|
| `Lbs_AnswerMatchRecord` | Sends the lobby server the record of the game just played, when the server asks for it (command 0x6138), after the player comes back from a game to the lobby ... |

### [lobby_callbacks_f2.c](lobby_callbacks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyEnter_TakeAnswerF2` | Hears the lobby server's answer to "may I enter this lobby?", on the lobby list (Room_StepEnterPickedLobby asks) |
| `RoomMembers_TakeList` | Hears the server's answer to "who is in this room?" on the room screen (front end screen 0xE; Room_StepReadMembers asks) |
| `RoomPlayers_TakeCount` | Hears the server's answer to "how many players are in this room?" on the room screen (front end screen 0xE; Room_StepReadMembers asks) |

### [lobby_client_cnet_short.c](lobby_client_cnet_short.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_RequestBattleResult` | The server's message 0x6138 asks for the record of the game just played: the game sends it (Lbs_AnswerMatchRecord), but only while the login job (burst job 0) ... |
| `cnLBS_Read_PersonalRecord` | Starts burst job 8 (one of the lobby client's background jobs of several messages, run one step each frame: 30 a second), which asks the server for the ... |
| `__cnet_SendReq_PersonalRecord` | Asks the server for one part (part: 0 or 1) of one of the player's personal records (entry; command 0x6145) |
| `reset_net_session_state` | Clears the lobby client: marks it not connected, clears a few of its other numbers (their use is not known yet), and empties every waiting request and burst job |
| `_cnet_RecvFromLbs_AnswerPlazaEntry` | The server's answer to entering a plaza (command 0x6207): when it worked (result 0), the plaza becomes the one the player is in |
| `_cnet_RecvFromLbs_AnswerPlazaExit` | The server's answer to leaving the plaza (command 0x6306): when it worked, the player is in no plaza now |
| `_cnet_RecvFromLbs_AnswerLobbyEntry` | The server's answer to entering a lobby (command 0x6305): when it worked, the lobby becomes the one the player is in |
| `_cnet_RecvFromLbs_AnswerRoomCreate` | The server's answer to making a room (command 0x6407): when it worked, the new room becomes the one the player is in |
| `create_slot_sm_arm` | Makes a room: keeps the room's settings (name, password and rules) and starts burst job 6 (__cnet_bgProg_RoomSetRule), which sends them to the server, telling ... |
| `_cnet_RecvFromLbs_AnswerRoomEntry` | The server's answer to entering a room (command 0x6406): when it worked, the room becomes the one the player is in |
| `_cnet_RecvFromLbs_AnswerRoomNamePermission` | The server's answer to "may a room's name be changed?" (command 0x6601): when it worked, keeps its one byte (the answer) in the room rule table (the server's ... |
| `_cnet_RecvFromLbs_AnswerRoomPasswordPermission` | The server's answer to "may a room's password be set?" (command 0x6602): when it worked, keeps its one byte (1: yes; making a room sends the password only ... |
| `__cnet_bgProg_ReadPersonalRecord` | Burst job 8, one step each frame (30 a second): asks for each of the player's personal records in turn, waits for every answer, then tells the code that ... |

### [lobby_client_cnet_small.c](lobby_client_cnet_small.c)

| Function | What it does |
|---|---|
| `cnLBS_Answer_LoginWarningMessage` | Sends the player's answer to the warning message the server shows at the login (message 0x6105) |
| `cnLBS_Send_LoginFinish` | Tells the server that the login is done |
| `_cnet_RecvFromLbs_RequestTelephoneNumber` | The server asks for the telephone number (command 0x6102; the online service's accounts were tied to a telephone line): sends it the number from the login ... |
| `_cnet_RecvFromLbs_RequestPersonalDataRegist` | The server's request to register the player's personal details (command 0x6189): File 1 does nothing with it; it keeps a reader for the message but answers ... |
| `cnLBS_Set_BattleResult` | Keeps the record of the game just played (132 bytes) until the server asks for it (request 0x6138) |
| `Cnet_GetPlazaCount` | Copies the number of plazas the server gave into count |
| `Cnet_GetLobbyCount` | Copies the number of lobbies the server gave into count |
| `Cnet_GetRoomCount` | Copies the number of rooms the server gave into count |
| `cnetGet_Room_LastRecvNumber` | Copies into id the number of the plaza, lobby or room the server sent news of last |
| `snapshot_area_data_block` | Copies the room's rules (their names and choices) into d |
| `_cnet_RecvFromLbs_AnswerRoomSetName` | The answer to setting the room's name (command 0x6609): nothing to do |
| `_cnet_RecvFromLbs_AnswerRoomSetRule` | The answer to setting one of the room's rules (command 0x660B): nothing to do |
| `cnLBS_Get_AllocationProgressCount` | Copies into count how many answers the list being read takes in all (cnlbs.c and cnlbsd.c work it out), so the screen can show how far it has got |
| `Cnet_GetAnnexPlayerCount` | Copies into value the number of players in the annex (a side area of the lobby), as the server last sent it |
| `__cnet_Send_PatchLineCheck` | Answers the server's line check during a patch download (command 0x6124) with value, the 2-byte number the server sent, so the server sees the line works |
| `_cnet_RecvFromLbs_NoticePatchFooter` | News of the end of a patch (command 0x6123): nothing to do; the patch is checked when the server says it is complete (_cnet_RecvFromLbs_RequestPatchFinish) |
| `_cnet_RecvFromLbs_RequestRegurationVersion` | The server asks for the version of the service's terms the player agreed to (command 0x6110; "reguration" is Capcom's spelling of regulation): nothing to do, ... |
| `_cnet_RecvFromLbs_NoticeRegurationAddress` | News of where the service's terms can be read (command 0x6111): nothing to do |
| `_cnet_RecvFromLbs_AnswerRegurationData` | File 1's reader for the answer to a lobby web page request (command 0x6801, LOBBY_CMD_HTTP_GET); Capcom's name calls it the data of the service's terms ... |
| `_cnet_RecvFromLbs_AnswerRegurationAgree` | The answer to "the player agrees to the terms" (command 0x6112): nothing to do |
| `cnLBS_Send_ChatMessage` | Sends a chat line to the server: its kind, its text and the text's length |
| `PageObj_DoNothing` | Does nothing |

### [lobby_connect.c](lobby_connect.c)

| Function | What it does |
|---|---|
| `connect_ps2` | connect_ps2: opens the connection to the lobby server |
| `LobbyRecv_Reset` | LobbyRecv_Reset: gets ready to receive a new message from the lobby server |

### [lobby_events_f1.c](lobby_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_id_and_handle_windows` | Draws the windows for choosing and confirming the player's ID and handle name (the name others see) on the login screens: their rows of text ("ID:", "HN:", and ... |
| `func_0054DA20` | Hears event 3: a message (mail) from another player has arrived |
| `RoomMember_Leave` | Hears event 0x25, the server's news that a player left the annex (_sub_InOutRoomMember's kind 5), while front end screen 0xE (File 1's room screen) is up: ... |
| `Raised` | Gives back y moved by d (the callers pass -20: a text line drawn 20 pixels above its place in the table) |
| `draw_message_box_text` | Draws the text of one numbered message box (modal) inside a lobby web page's dialog box: its lines from the message box table (D_005DD390, by the box's number; ... |
| `func_005511B0` | Draws a message box's text, as a widget task (one thing on a lobby screen with its own small task, run each frame in steps) |

### [lobby_events_f2.c](lobby_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Chat_ShowPushedLine` | Hears event 5: a chat line came from the server |
| `func_0054CAC0` | Hears event 3: a message (mail) came from another player |
| `RoomMembers_DropLeaver` | Hears event 0x20: a player left the room |
| `RoomMember_Leave` | Hears event 0x25, the server's news that a player left the annex, while front end screen 0xC (File 2's room screen) is up: takes them out of the four member ... |

### [lobby_modal_tables_f1.c](lobby_modal_tables_f1.c)

**File 1 only.**

### [lobby_modal_tables_f2.c](lobby_modal_tables_f2.c)

**File 2 only.**

### [lobby_net.c](lobby_net.c)

| Function | What it does |
|---|---|
| `cnLBS_Set_CallBackNoticeEvent` | Keeps the function the lobby screens want called for one route (a kind of event the server sends, such as a member leaving) |
| `_cnetEvent_JumpCallBack` | Raises event route for the lobby screens: calls the function the login set to hear that number (cnLBS_Set_CallBackNoticeEvent keeps them), if there is one, ... |
| `cnLBS_Init_LobbyBgProcess` | Frees every request slot |
| `__cnetSub_Set_BgProcess` | Books one of the 128 waiting-request places for a request about to be sent: sets its state (1 waits for the answer, 2 also runs onTick each frame while it ... |
| `__cnetSub_Get_RestBgWork` | Counts the free request slots |
| `__cnet_SendSet_Logout` | Logs out of the lobby server (message 0x6002) |
| `__cnet_SendSet_ShutDown` | Asks the server to close the connection (message 0x6006) |
| `_cnet_RecvFromLbs_RequestLineCheck` | Answers the server's check that the connection still holds (message 0x6001), and notes that it did |
| `__cnet_SendSet_LineCheck` | Sends the answer to the server's line check (command 0x6001; the message carries no data after its header) |
| `_cnet_RecvFromLbs_NoticeAnnexLeaver` | Passes the server's notice that a member left the annex (message 0x6214) to the lobby screens: kind 5 of _sub_InOutRoomMember, raised as event 0x25 ... |
| `LobbyMsg_GetU8` | Reads one byte of a received message (at src) into dst |
| `LobbyMsg_GetU16` | Reads a 2-byte number of a received message (at src; high byte first) into dst |
| `LobbyMsg_GetU32` | Reads a 4-byte number of a received message (at src; high byte first) into dst |
| `GetRecvDataString` | Reads a text of a received message (a 2-byte length, then the letters) and ends it with a 0 |
| `GetRecvDataOption` | Copies n bytes of a received message as they are |
| `GetRecvDataOption3` | Reads a 2-byte length and then that many bytes of a received message, keeping at most max of them in dst; any bytes past max are skipped, not kept |
| `LobbyMsg_RecvU16` | Reads the first value of the message just received, a 2-byte number, into dst |
| `__cnet_Recv_ByteByteString` | Reads the message received as two bytes and a text |
| `LobbyPkt_Begin` | Starts an answer to a message from the server in pkt, the message being built: clears its data, writes its command code, its fixed header bytes (the message ... |
| `LobbyPkt_SetError` | Sets a reply's error byte: 255 refuses the server's request |
| `LobbyPkt_End` | Ends a message in pkt: writes the size of its data (the bytes after the header) into the header |
| `LobbyPkt_PutU8` | Adds one byte to the data of the message being built (pkt) |
| `LobbyPkt_PutU16` | Adds a 2-byte number (high byte first) to the data of the message being built (pkt) |
| `LobbyPkt_PutU32` | Adds a 4-byte number (high byte first) to the data of the message being built (pkt) |
| `LobbyPkt_PutBytes` | Adds n bytes from src, as they are, to the data of the message being built (pkt) |
| `__cnet_RecvFromLbs` | Finds and runs the handler of a message received: the first entry of the command tables with this code and kind that is one the game receives |
| `Lobby_RequestShutDown` | Asks the server to close the connection (LOBBY_CMD_SHUT_DOWN, 0x6006); onReply gets the answer |
| `Annex_RequestExit` | Asks to leave the annex (command 0x6211); onReply hears the server's answer |

### [lobby_record.c](lobby_record.c)

| Function | What it does |
|---|---|
| `LobbyRecord_CopyPersonal` | Copies the player's personal record from the server's answer into table (the records screen's own table), when the answer arrives (PersonalRecord_OnAnswer) |

### [lobby_server_requests_f2.c](lobby_server_requests_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Download_TakeFiles` | Takes the files the server sent, when the download ends (LoginFinish_RunStep hands it to the download as the function to tell) |
| `copy_lobby_halfword` | Hears event 0x23 (the number of players in the annex has come): copies that number into gAnnexPlayerCount for the room screens to show |
| `Cnet_SendConnPair` | File 2's reader for the server's request for the login key (command 0x6101), early in the login: keeps the one 2-byte number it sends (the login key number, ... |
| `Cnet_TakeEcho` | File 2's reader for an echo coming back during the login (command 0x600E; an echo is a test message the server sends straight back): adds the echo's time (the ... |
| `_cnet_RecvFromLbs_AnswerBillEstimate` | Does nothing: the server's answer about the bill estimate (command 0x6142, the price of play time) is ignored |
| `Cnet_SendPhone` | File 2's reader for the server's request for the telephone number (command 0x6102; the online service's accounts were tied to a telephone line): sends the ... |
| `func_005565B0` | Does nothing: File 2's reader for the server's command 0x6189 (register the player's personal details), which File 2 takes no action on |
| `Lbs_SendMatchRecord` | File 2's reader for the server's request for the record of the game just played (command 0x6138): sends it (Lbs_AnswerMatchRecord), but only while the login ... |
| `Record_ReadPersonal` | File 2's reader for one row of the player's record (command 0x6145; the records screens show the rows) |
| `Record_ReadPersonalText` | File 2's reader for the rest of one row of the player's record (command 0x6146): while the record job runs, on a good answer only (the message's category is 2, ... |
| `func_00557670` | Sends the lobby server command 0x61A0 with one byte (D_00638E42) |
| `Notice_Read` | File 2's reader for the answer to command 0x61A0, during the login |
| `ServerNotice_GetFirst` | Gives the first number of the answer to command 0x61A0: a time limit in seconds, which the login's news reader (CallBack_Event_Login) turns into frames |
| `ServerNotice_GetSecond` | Gives the second number of the answer to command 0x61A0: a second time limit in seconds, which the login's news reader (CallBack_Event_Login) turns into frames |
| `Lbs_RecvServerMsg` | File 2's reader for the server's command 0x6003 (the server closes the session): keeps the server's message and raises event 2, so the lobby shows the message ... |
| `Request_SetResult` | Writes the result byte of a message being built (byte 0xC of its work, the header's result) |
| `Reply_ReadPieceCount` | File 2's reader for the answer with the number of plazas (command 0x6203; Capcom's code calls a plaza, lobby or room a "piece") |
| `Cnet_GetPlazaName` | Copies the name of plaza number room (plazas are numbered from 1) from the plaza table into dst, for the plaza list to draw |
| `Cnet_GetPlazaPlayerCounts` | Copies the first n player counts of plaza number room into out, for the room list |
| `Cnet_GetPlazaExplanation` | Copies the description of plaza number room (the line under its name; 0x62 bytes into the plaza's table entry, 0x4902 for the first) into dst, for the plaza ... |
| `Lbs_GetLobbyCount` | Gives the number of lobbies the server sent (the lobby count of the lobby client's notes), for the lobby list |
| `Cnet_GetLobbyName` | Copies the name of lobby number room (lobbies are numbered from 1) from the lobby table into dst, for the lobby list (0x1E bytes into the lobby's 0x164-byte ... |
| `Cnet_GetLobbyStatus` | Gives a lobby's status byte (what its values stand for is not known yet), by the lobby's number, for the lobby list |
| `Cnet_GetLobbyExplanation` | Copies the description of lobby number room (0x62 bytes into its table entry; 0x56EA for the first) into dst, for the lobby list |
| `Cnet_RecvLobbyCount` | File 2's reader for the answer with the number of rooms (command 0x6401), despite its name: when there is no error it reads the count into the room count of ... |
| `func_0055B2B0` | File 2's reader for the answer to "may a room's name be changed?" (command 0x6601): when there is no error it keeps the answer's one byte (D_00654904), then ... |
| `func_0055B3E0` | File 2's reader for the answer to "may a room's password be set?" (command 0x6602): as func_0055B2B0, keeping the byte in D_00654905 |
| `func_0055BDF0` | File 2's reader for the answer to "how many rules does a room have?" (command 0x6603): as func_0055B2B0, keeping the count in D_00654906 |
| `func_0055C220` | Does nothing: File 2's reader for the server's command 0x6609 (the answer to setting a room's name; the room setup job does not wait for it), which File 2 ... |
| `func_0055C230` | Does nothing: File 2's reader for the server's command 0x660B (the answer to setting one of a room's rules; the room setup job does not wait for it), which ... |
| `Reply_ReadIdAndValues` | Reads an id (a 2-byte number: the plaza's, lobby's or room's number) and then n 2-byte numbers (its player counts) from the server's message, into id and vals |
| `UserSearch_GetPlace` | Gives where the player searched for is: the plaza (cls), lobby (area) and room (floor) numbers and a kind byte (what its values stand for is not known yet) |
| `UserSearch_Send` | Starts a search for a player by their id (arg0) as a waiting request; arg1 is the function that hears the server's answer |
| `UserSearch_CopyPlace` | Gives where the player searched for is, as UserSearch_GetPlace does: the two are the same code under two names, one for each screen that reads it (this one ... |
| `UserSearch_ReadPlace` | Reads where a searched-for player is from the server's answer: the plaza, lobby and room numbers (2-byte numbers) and the kind byte |
| `Patch_Recv` | File 2's reader for one part of a patch (command 0x6122; an update to the game's online code that the server sends at login): adds it to the download while the ... |
| `func_005607A0` | Does nothing: File 2's reader for the server's command 0x6123 (the end of a patch; the patch is checked when the server says it is complete), which File 2 ... |
| `func_00560960` | Does nothing: File 2's reader for the server's command 0x6110 (the version of the service's terms), which File 2 takes no action on |
| `func_00560970` | Does nothing: File 2's reader for the server's command 0x6111 (where the service's terms can be read), which File 2 takes no action on |
| `func_00560980` | File 2's reader for the answer to a lobby web page request (command 0x6801): calls code outside this program (func_703A40, in the network library; what it does ... |
| `func_00560990` | Does nothing: File 2's reader for the server's command 0x6112 (the answer to agreeing to the service's terms), which File 2 takes no action on |
| `Chat_Send` | Sends your typed chat line: the chat line (chat_line_f2.c) calls it with where to send (kind), the text and its length in bytes, which go on unchanged to ... |
| `func_00560B80` | File 2's reader for a data message from another player (command 0x6708; a chat message that carries data, not text): reads the sender's 8-byte id (into ... |
| `func_00560DE0` | File 2's reader for command 0x670E, the second kind of data message: the same code as func_00560B80 (sender's id and data, then event 0xC) |
| `func_00561B20` | Does nothing: the fourth step (after start, run and quit) of each of File 2's web browser modes: the normal browser, the page poster and the page reader (their ... |
| `Lbs_RecvServerMsgCb` | File 2's reader for a text from the server (command 0x6010): keeps the server's message, then raises event 0x2B when it is news (File 2's ... |

### [net_downloads.c](net_downloads.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_DlData` | Asks the server for n bytes of one file (by its number in the server's list), starting off bytes into it (command 0x6882); done hears the answer |
| `_cnet_RecvFromLbs_AnswerDlData` | The server's answer to request 0x6882 (a part of a file): reads which file, where in it and how long the part is, copies the part to its place in the file's ... |
| `__cnet_CallBack_Result_DlFileList` | Runs when the answer to the file list request arrives: tells the download job the list is in (1), so it goes on to the files, or that the request failed (2) |
| `__cnet_CallBack_Result_DlData` | Hears the answer to one part of a download: counts the part for the download job, or sets the count to 100 when it failed (a mark well past any file's count of ... |
| `Download_RunJob` | The download job (burst job 11), one step each frame (30 a second) while it runs: asks for the list of files, then each file 0x200 bytes (512) at a time, one ... |

### [net_level0_list.c](net_level0_list.c)

| Function | What it does |
|---|---|
| `__cnet_Recv_ByteByte` | Reads two one-byte numbers from the message just received from the lobby server, into first and second: a rule's number and its value |
| `cnLBS_Read_PlazaCount` | cnLBS_Read_PlazaCount: asks the lobby server how many "plazas" (the lobby's top-level areas) there are (server request 0x6203) (cnLBS: lobby server request) |
| `LobbyReq_PlazaName` | Asks the lobby server for the name of one plaza (command 0x6204) |

### [net_level1_list.c](net_level1_list.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_LobbyCount` | Asks the lobby server how many lobbies there are (command 0x6301) |
| `cnLBS_Read_LobbyName` | Asks the lobby server for the name of one lobby (command 0x6302) |

### [net_level1_settings.c](net_level1_settings.c)

| Function | What it does |
|---|---|
| `RoomRule_RequestEditable` | Asks the lobby server whether one of a room's rules may be changed (command 0x6605) |

### [net_level1_settings_f2.c](net_level1_settings_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PersonalData_RequestSendF2` | File 2's request that saves the player's short profile (the details other players see) on the lobby server (command 0x6190) |
| `Mail_RequestSendF2` | File 2's request that sends a mail to another player through the lobby server (command 0x6704) |

### [net_level2_list.c](net_level2_list.c)

| Function | What it does |
|---|---|
| `cnLBS_LobbyExit` | Tells the lobby server the player is leaving the lobby they are in (command 0x6408) |
| `cnLBS_Read_RoomCount` | Asks the lobby server how many rooms the lobby has (command 0x6401) |
| `__cnet_SendReq_MatchEntryUser` | __cnet_SendReq_MatchEntryUser: asks the lobby server who has signed up for the game being set up in a room (command 0x6412) |
| `LobbyReq_RoomPlayers` | Asks the lobby server how many players are in a room (command 0x6403, through __cnet_SendReq_PieceJoinUser) |

### [net_level2_records.c](net_level2_records.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_RoomPasswordPermission` | Asks the lobby server whether a room's password may be set (command 0x6602) |
| `__cnet_Recv_RuleControl` | Reads the start of the server's answer about a room's rule: the rule's number and one of its choices, a byte each |

### [net_levels_enter.c](net_levels_enter.c)

| Function | What it does |
|---|---|
| `__cnet_KeepEntryFloorInfo` | Notes id as the plaza (level 0), lobby (level 1) or room (level 2) the player asked to enter; when the server says yes, __cnet_SetEntryFloorInfo makes it the ... |
| `cnLBS_PlazaEntry` | Asks the server to let the player into plaza id (request 0x6207) when they pick a plaza from the plaza list |
| `cnLBS_LobbyEntry` | Asks the server to let the player into lobby id (request 0x6305) when they pick a lobby |
| `cnLBS_RoomCreate` | Asks the server to make room id, with the player as its host (request 0x6407), when they choose to make a room |
| `cnLBS_RoomEntry` | Asks the server to let the player into room id, with the room's password (request 0x6406), when they pick a room |
| `LobbyReq_EnterLevels` | Asks the server to move the player to a plaza, a lobby and a room in one go (request 0x6209), as when they find a friend and go to them, or go back to the plaza |

### [net_login.c](net_login.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_NoticeUserId` | Handles the server's notice 0x6131, the account's user IDs and handles (the names other players see): reads them and gives event 1 to the login's callback |
| `LobbyNotify_LoginDone` | Handles the server's news that the login is over (command 0x6104): ends the login job (__cnet_Login_Return), when one is running, so the login screens move on ... |
| `__cnet_Login_Return` | Ends the login job and gives event 0 to its callback, when a login is running |
| `_cnet_RecvFromLbs_AnswerTopInformation` | Handles the server's answer with the top information (command 0x614C; the news notice shown after the login) |
| `_cnet_RecvFromLbs_RequestWarningMessage` | Handles the server's warning to the player during the login (command 0x6105; for example, maintenance coming): gathers its parts as ... |

### [net_party.c](net_party.c)

| Function | What it does |
|---|---|
| `cnLBS_AnswerAdminMessage` | Tells the lobby server that the player has seen its notice from the service's staff (command 0x6706) |
| `_cnet_RecvFromLbs_AnswerUserSearch` | _cnet_RecvFromLbs_AnswerUserSearch: takes the lobby server's answer to "find a user" (requests 0x6709 and 0x670A) (_cnet_RecvFromLbs: message from the lobby ... |

### [net_patch.c](net_patch.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_ReqestPatchLineCheck` | _cnet_RecvFromLbs_ReqestPatchLineCheck: answers the lobby server's line test during log-in (server request 0x6124) |
| `__cnet_CheckCheckSum` | __cnet_CheckCheckSum: checks that a block of data arrived undamaged |

### [net_patch_f1.c](net_patch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `cnLBS_Answer_PatchFinish` | cnLBS_Answer_PatchFinish: tells the lobby server that an update to the game (a "patch") has finished downloading (cnLBS: lobby server request) |

### [net_setup_patch_f1.c](net_setup_patch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_cancel_check` | Counts the frames Start is held on the first controller (heldFrames goes back to 0 when it is let go) |
| `NetSetup_Dnas` | The online disc check (DNAS, Sony's check that the disc is genuine before the game goes online) when network play starts, one step a frame |

### [page_poster.c](page_poster.c)

| Function | What it does |
|---|---|
| `BsPosterQuit` | The page poster's last stage (the page poster sends the player's account details, as a filled-in web form, to the account's web page): leaves the browser with ... |
| `PageReader_WaitAnswer` | A page reader step (the page reader asks for a web page, reads it and ends): waits for the browser's answer to its request |
| `PageReader_StartParse` | A page reader step: starts reading the page that came (working out what is in it and how it is laid out) and goes on a step |
| `PageReader_WaitParse` | A page reader step: reads one slice of the page each frame (1 asks for one slice); when the reader says it is done (2), moves to the last stage |
| `PageReader_FailAfterAnswer` | A page reader step that ends in failure: once the browser's answer to the request has come, it leaves the browser with -1 (failed) |
| `PageReader_Quit` | The page reader's last stage: leaves the browser with success (1) |
| `BsPoster_RunStage` | Top mode 1 of the web browser (gBrowserTopModes[1]), the page poster, which sends the player's account details to the account's web page: runs its current ... |
| `BsPosterInit` | The page poster's first stage: clears the web form and the browser's result, then goes on to the next stage, at step 0 |
| `BsPosterMain` | The page poster's second stage: runs its current step, once a frame (30 a second), while the form is filled in and posted |
| `BsPoster00_PostData0` | The page poster's first step: fills the web form's two fields (the user id and the connection id: the number of this console's connection to the service) and ... |
| `Browser_RunPageReader` | Top mode 2 of the web browser (the third entry of the top mode table, gBrowserTopModes), once a frame: runs the current stage of the page reader, a second ... |
| `PageReader_Start` | The page reader's first stage: clears the browser's result and goes on to the next stage, at step 0 |
| `PageReader_RunStage` | The page reader's second stage: runs its current step, once a frame (if the reader ever runs: nothing sets its top mode) |
| `PageReader_RequestPage` | The page reader's first step: asks for the address the browser started with (the browser's start address, startUrl, which Browser_TakeStartUrl keeps) and goes ... |

### [picked_room_property.c](picked_room_property.c)

| Function | What it does |
|---|---|
| `LobbyDialog_GetGrow` | Gives the first setting of the lobby room the player picked (a 2-byte value; which setting it is has not been worked out yet) |

### [received_message_header.c](received_message_header.c)

| Function | What it does |
|---|---|
| `__cnetSub_RecvThreeData` | __cnetSub_RecvThreeData: reads the front part (the "header") of a message that has arrived from the lobby server, and runs the function that deals with that ... |

### [recv_times_f2.c](recv_times_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_AnswerTimeLimits` | File 2's reader for the answer to command 0x61A1: two time limits the lobby server sends, during the login |

Made by `tools/signs.py`.
