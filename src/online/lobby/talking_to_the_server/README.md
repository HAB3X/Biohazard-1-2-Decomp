# Talking to the server

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **talking to the server**

**This folder:** The messages to and from the lobby server.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [automatic_room_choice.c](automatic_room_choice.c)

| Function | What it does |
|---|---|
| `service_auto_room_flow` | Each frame while nothing else holds the screen: runs the automatic room choice |
| `dispatch_auto_room_flow` | Runs the stage of the automatic room choice that its work says |
| `dispatch_auto_room_search` | Shows the status and runs the step of the room search: list thirty rooms, pick one, then join it |
| `AutoRoom_RunFrame` | Each frame while nothing else holds the screen: runs the step after the room was joined, then updates the lobby's players |
| `AutoRoom_StartMatch` | Starts the match from the joined room, then waits before starting over |

### [cnf_work_f1.c](cnf_work_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TitleNotice_Run` | The first notice when you choose Network Play, over the title picture: it fades in over 10 frames, waits 10 more, then asks you to accept (confirm button) or ... |
| `NetFile_RunScreen` | The network settings file screen of File 1's network start, one step a frame (the front end's mode 2) |
| `ConnError_Show` | The connection error message, one frame at a time: after 20 frames it puts up the dialogue box and shows the message for the network library's error code ... |

### [cnf_work_f2.c](cnf_work_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CnfWork_Start` | Runs File 2's network front end |
| `CnfWork_SetMode` | Switches the front end to a new mode, at its step 0 |
| `CnfWork_DrawBackground` | Draws the front end's background: two layers of one picture, each scrolling at its own speed and wrapping at 512 |
| `CnfWork_Draw` | The front end's drawing each frame: the scrolling background (while scrollBgOn is set) and the menu text (unless bit 1 of unkE is set) |
| `NetFront_RunModes` | Runs the front end's current mode, one a frame, and picks the next mode from its answer |
| `NetFront_ModeStart` | Mode 0, the start: waits for the network screens to be ready, clears the front end's results, puts in the default name (D_005FCFC0) when the name is empty, and ... |
| `CnfWork_AskFirstPage` | Mode 1: fades in, shows the first question (message 0x37) and waits |
| `CnfWork_ReadCard` | Mode 2: after a short wait, reads and checks the network settings file on the memory card (CnfWork_SetupCardJob, then CnfWork_RunCardJob each frame until it ... |
| `func_005CA3D0` | Mode 6, after the player chose to join: runs the network settings screens (run_settings_screens), with the yes/no choice from unk10 |
| `CnfWork_Connect` | Mode 7: connects to the network (the same steps as File 1's connect_to_network), with the connecting picture and progress bar |
| `func_005CA660` | Mode 0x1A: reads byte 0xC81 of the network settings file (one of the sixteen choice bytes check_option_flags checks; what it chooses is not known) and marks ... |
| `CnfWork_OpenStartPage` | Mode 0x23: opens KDDI's start page (CRS-top.jsp, the address at f2_D_005FCFE0) in the web browser and waits for the browser to finish |
| `CnfWork_RunLobby` | Mode 0x25: after the wait (sub frames), clears the settings work, sets up the lobby and runs it |
| `NetFront_ModeLeave` | Modes 0x28, 0x2A and 0x2B: leaves the front end |
| `CnfWork_ShowConnectError` | The connection error page: after 20 frames, shows the error box with the message for the network library's error code (gConnErrorKind) |
| `CnfWork_SetupCardJob` | Sets the front end up for a memory card job: clears the card job's state, keeps the job's kind (only kind 0 is run by CnfWork_RunCardJob), and points the ... |
| `CnfWork_RunCardJob` | Runs one frame of the memory card job: for kind 0, loads the card icon first, then runs the card steps and the card library (McActMain) |
| `CnfWork_RunCardSteps` | The memory card steps of the front end's card job, one step a frame (cardStep) |
| `CnfWork_CopyOutSettings` | Copies the network settings file into the work's write buffer and sets its checksum, ready to save |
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
| `cnLBS_Get_RoomStatus` | Copies out a room's status byte (from its table entry, n - 1) |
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
| `__cnet_SendReq_RoomRestTime` | Asks how much time the room has left (0x6409); returns the packet's sequence number |
| `__cnet_CallBack_Result_Plaza_NumOfPlaza` | Burst job 2's callback for the plaza count: moves the job on |
| `Cnet_GetAnnexMember` | Copies member idx of the annex's list: id, handle name and mini data |
| `__cnet_Recv_AnnexMember` | Receives the annex's member list |
| `__cnet_Recv_LobbyMember` | Receives the lobby's member list |
| `__cnet_Recv_MemberSub` | Reads a member list: up to 4 members of 0x110 bytes (id, handle name, mini data), skipping fields past the third |
| `_cnet_RecvFromLbs_NoticeMailMessage` | Mail has come for the player: reads it and raises event 3 |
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
| `Mail_RequestSend` | Sends a mail message to another player; the answer goes to the request's slot |
| `__cnet_SendReq_MatchEntry` | Sends the request to enter the room's match (enter 1) or take the entry back (enter 0); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerSetRoomProperty` | The server's answer to setting a room's property: reports it to the request's callback |
| `_cnet_RecvFromLbs_NoticeRoomCommer` | Someone came into the player's room: reads who it was |
| `_cnet_RecvFromLbs_NoticeRoomLeaver` | Someone left the player's room: reads who it was |
| `cnLBS_Read_RoomRuleAllocation` | Starts burst job 5, which reads all of the given room's rules; cb hears each step |
| `__cnet_SendReq_RoomMember` | Sends the request for a room's member list; returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerSearchUser` | The server's answer to a player search: reads where the player is and reports to the request's callback |
| `_cnet_RecvFromLbs_AnswerTopPageJump` | The server's answer to jumping back to the top page: forgets the plaza, lobby and room the player was in, and reports to the request's callback |
| `_cnet_RecvFromLbs_BothGameJoin` | The server's notice or answer about joining a game: reports it with event 13 |
| `_cnet_RecvFromLbs_NoticePlazaRemove` | The server took a plaza away: keeps its message and raises event 9 |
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
| `_cnet_RecvFromLbs_MatchOpponentStatus` | The answer with one player's status in the match: keeps it and asks for the next player's; after the last one it asks for the battle code |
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
| `Room_RequestLeave` | Sends request 0x6501, which leaves the room; cb is the callback |
| `cnLBS_Read_RoomProperty` | Asks for a room's property; cb is the callback |
| `cnLBS_Read_RoomPasswordInfo` | Asks for a room's password information; cb is the callback |
| `_cnet_RecvFromLbs_AnswerRuleListName` | The name of one choice of a room's rule: stores it in the rule table and marks it received |
| `Room_GetRestTime` | Gives the time the room has left; a is not used |
| `__cnet_SendReq_SendMail` | Sends a mail to the user with the 6-byte id user_id (request 0x6704); returns the packet's sequence number |
| `__cnet_SendReq_SearchUser` | Searches for the user with the 6-byte id user_id (request 0x6703); returns the packet's sequence number |
| `__cnet_SendSet_PersonalDataName` | Sends the name of the personal data (0x6182) |
| `__cnet_SendSet_PersonalDataZip` | Sends the postcode of the personal data (0x6183) |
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
| `_cnet_RecvFromLbs_AnswerAppointJump` | The answer to a jump to a chosen place: the player is now in its plaza, lobby and room |
| `cnLBS_Send_ChatBinaryTU` | Sends a binary message to one user (to is the user's 6-byte id); cb is the callback |
| `_cnet_RecvFromLbs_AnswerRuleListPermission` | The permission of a room's rule: stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRuleListNow` | The current choice of a room's rule: stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRuleListNumOf` | The number of choices of a room's rule: stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRoomRestTime` | The time a room has left: stores it |
| `__cnet_SendSet_ChatBinaryTU` | Sends a binary message to the user with the 6-byte id to (request 0x670D); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerChatBinaryTU` | The answer to a binary message to one user: reports the result to the request's callback |
| `_cnet_RecvFromLbs_NoticeChatBinaryTU` | A binary message from one user: keeps the sender and the data and raises event 0xC |
| `__cnet_SendReq_MatchMcsIpAddr` | Asks for the game session's information (0x6916 GSINFO) |
| `__cnet_SendReq_AnnexJoinUser` | Asks for the number of players (0x6212 AGLPLAYERCNT); returns the request's command index |
| `__cnet_SendReq_SetRoomProperty` | Sets the room's property; returns the packet's sequence number |
| `_cnet_RecvFromLbs_BothRoomJoinInfo` | A room's join information: stores its five halfwords in the room table |
| `_cnet_RecvFromLbs_AnswerLobbyMatchEntry` | The server's answer to entering a lobby's match entry: gives the result to the request's callback |
| `__cnet_SendReq_MatchGameRule` | Asks for the match's game rule (request 0x6914) |
| `__cnet_SendReq_RoomSetFinish` | Ends the settings of a new room (request 0x660C); returns the packet's sequence number |
| `__cnet_SendReq_RoomJoinInfo` | Asks for a room's join information (request 0x640B); returns the packet's sequence number |
| `__cnet_Recv_RoomMember` | Clears the room's member list and reads it from the received packet |
| `__cnet_SendReq_AnnexMember` | Asks for the members of the annex (request 0x6213); returns the packet's sequence number |
| `__cnet_SendReq_RoomNamePermission` | Asks whether the room's name may be changed (0x6601); returns the packet's sequence number |
| `__cnet_Send_PatchFinish` | Answers the server's 0x6125, the end of a patch; returns the packet's sequence number |
| `__cnet_SendReq_RoomPasswordInfo` | Asks for a room's password information (request 0x6405); returns the packet's sequence number |
| `__cnet_SendReq_RuleListHeadWord` | Asks for the caption of a room's rule (request 0x6604); returns the packet's sequence number |
| `__cnet_SendReq_RuleNumOfChoice` | Asks how many choices a room's rule has (request 0x6607); returns the packet's sequence number |
| `__cnet_SendReq_RuleListNow` | Asks for the current choice of a room's rule (request 0x6606); returns the packet's sequence number |
| `RoomRule_AskEditable` | Asks whether one of a room's rules may be changed (0x6605); returns the packet's sequence number |
| `Lbs_RequestFileList` | Asks the server for the list of files to download (0x6881); returns the packet's sequence number |
| `__cnet_SendReq_NumOfRule` | Asks how many rules a room has (request 0x6603); returns the packet's sequence number |
| `cnLBS_Get_RecvMessage` | Copies out the received mail: a, b and c may each be 0 when not wanted |
| `_cnet_RecvFromLbs_AnswerSendMail` | The answer to a sent mail: reports the result to the request's callback |
| `__cnet_Recv_MailMessage` | Reads a mail's three strings from the received packet |
| `cnLBS_Get_SerchUserPlace` | Gives the place of the user a search found: three ids and a byte |
| `cnLBS_Get_SerchUserPlaceMessage` | Copies out the text that came with the user a search found |
| `__cnet_Recv_SearchUser` | Reads a user search's answer: the place of the user and a text; the leading string is dropped |
| `_cnet_RecvFromLbs_RequestAdminMessage` | A message from the server's administrator: keeps its two strings and raises event 4 |

### [cnlbs_f2.c](cnlbs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UserSearch_TakeAnswerF2` | UserSearch_TakeAnswerF2: takes the lobby server's answer to "where is this player?". If the search worked, it reads where the player is (which plaza, lobby and ... |
| `UserSearch_RequestByIdF2` | UserSearch_RequestByIdF2: asks the lobby server to find a player by their id (server request 0x6707) |
| `Cnet_SendAfterEchoTest` | Cnet_SendAfterEchoTest: sends lobby server message 0x61A1, which carries nothing but its number |
| `Cnet_GetPlazaCountF2` | Cnet_GetPlazaCountF2: gives the number of plazas (the lobby's top-level areas) the server reported |

### [cnlbsd.c](cnlbsd.c)

| Function | What it does |
|---|---|
| `_cnet_CallBack_Result_Rule_NumOfRule` | The server's answer to one of burst job 5's single requests (the rule count, the name and password permissions): marks the job's answer 1 when it worked ... |
| `_cnet_CallBack_Result_RoomRuleCaption` | The server's answer to one of burst job 5's rule requests: tells the job's caller (its callback) that one more answer came (val 2, id 0xB), so the room screen ... |
| `__cnet_bgProg_ReadRoomRule` | Burst job 5, one step each frame: reads all of one room's rules (b->x14 is the room) into CnetSys_w.ruletbl, then tells the caller (b->cb) it is done (val 0) ... |

### [cnlbse.c](cnlbse.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_AnswerMiniDataRegist` | The server's answer to saving the player's short details (mini data): passes the result to the request's callback |
| `_cnet_CallBack_Result_RoomSetFinish` | The server's answer to the last setting of a new room (job 6): marks the step done (1) or failed (2) |
| `__cnet_Recv_GameJoin` | Reads the answer about the game being joined; there is nothing in it to read |
| `__cnet_Recv_NumOfPiece` | Reads a count of plazas, lobbies or rooms from the answer |
| `_cnet_RecvFromLbs_AnswerAnnexEntry` | The server's answer to going into the annex: passes the result to the request's callback |
| `_cnet_RecvFromLbs_AnswerAnnexMember` | The server's answer with the annex's members: reads them and tells the request's callback |
| `_cnet_RecvFromLbs_NoticeAnnexCommer` | Someone came into the annex: reads who it was |
| `_cnet_RecvFromLbs_AnswerLobbyMember` | The server's answer with the lobby's members: reads them and tells the request's callback |
| `_cnet_RecvFromLbs_NoticeLobbyLeaver` | Someone left the lobby: reads who it was |
| `_cnet_RecvFromLbs_NoticeLobbyCommer` | Someone came into the lobby: reads who it was |
| `Annex_RequestEntry` | Asks to go into the annex (LOBBY_CMD_ANNEX_ENTRY, 0x6210); the callback gets the server's answer |
| `__cnet_SendReq_AnnexEntry` | Sends the request to go into the annex (0x6210) |
| `_cnet_RecvFromLbs_RequestConnectionPair` | The server asks for the login key: keeps its number and answers with the coded key and password |
| `_cnet_RecvFromLbs_RequestFirstData` | The server asks for the login's first data: sends echoes first when the line is to be timed, else the data |
| `cnLBS_Send_UserMiniData` | Saves the player's short details (mini data) on the server |
| `cnLBS_Read_MatchEntryJoinUser` | Asks the server which players wait to start a game in a room (the match entry); the callback gets the answer |
| `__cnet_bgProg_RoomSetRule` | Job 6's steps, run once a frame while a new room is set up: sends the room's name, its password (when there is one and the server allows it) and each rule the ... |
| `RoomRule_AskChoiceName` | Asks for the name of one of a rule's choices (LOBBY_CMD_RULE_CHOICE_NAME, 0x6608) |
| `__cnet_SendReq_RoomSetPassword` | Sends the new room's password (request 0x660A) |
| `__cnet_SendReq_RoomSetRule` | Sends the choice for one rule of the new room (request 0x660B) |
| `__cnet_SendReq_AppointJump` | Jumps straight to a chosen plaza, lobby and room (request 0x6209) |
| `__cnet_SendReq_RoomSetName` | Sends the new room's name (request 0x6609) |
| `__cnet_SendReq_RuleControl` | Asks for the values of one choice of a room's rule (request 0x660E) |
| `__cnet_SendReq_DlData` | Asks for one part of a file being downloaded (request 0x6882): the file's number, where the part starts and how many bytes it holds |
| `__cnet_Recv_ByteString` | Reads a byte and a text from the answer |
| `__cnet_SendReq_RoomEntry` | Goes into a room with its password (request 0x6406) |
| `__cnet_Recv_PieceName` | Reads a plaza's, lobby's or room's number (16 bits) and then its name (a text, its length first) from the answer |
| `__cnet_Recv_PieceStatus` | Reads a number and a status byte from the answer |
| `__cnet_Recv_PieceExplain` | Reads a plaza's, lobby's or room's number (16 bits) and then its description (a text, its length first) from the answer |
| `__cnet_SendReq_RoomCreate` | Makes a new room (request 0x6407) |
| `_cnet_RecvFromLbs_AnswerLobbyMatchEntryUser` | The answer to, or notice of, 0x640F: keeps its three halfwords |
| `_cnet_RecvFromLbs_BothAnnexJoinUser` | The number of players in the annex: keeps it |
| `Annex_RequestMemberList` | Empties the annex's member list and asks for it; cb is the callback |
| `_cnet_RecvFromLbs_AnswerMatchEntryUser` | A room's two counts of players waiting to start a game: stores them in the room table |
| `_cnet_RecvFromLbs_NoticeMatchEntryUser` | The counts of players waiting to start a game changed in the player's room: stores them in the room table |
| `_cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList` | A player of the player's room is waiting to start a game: keeps the player's id and type as the room's one member |
| `cnLBS_Init_LoginLobbyServer` | Empties the request and job slots, the place the player is in and the battle result, before a login |
| `cnLBS_LoginLobbyServer` | Starts a login to the lobby server as job 0: keeps the login settings, clears the login's notes, echo timings and buffers, and gives the job its callback |
| `cnLBS_Set_LoginFirstData` | Sets the first data the game sends after the login |
| `cnetGet_Login_NoOfUserAccount` | Answers the number of users the login server sent back |
| `cnetGet_Login_DecideUserID` | Copies out the id of the user who logs in (the fourth entry of the user list) |
| `cnetGet_Login_DecideUserHandle` | Copies out the handle (the name others see) of the user who logs in |
| `_cnet_RecvFromLbs_AnswerEchoPacket` | An echo came back from the server (the game sends four to time the line): adds its time, sends the next echo, and after the fourth sends the first data with ... |
| `_cnet_RecvFromLbs_AnswerUserId` | The server's answer to the login's user id: gives the chosen id and handle to the login's callback (result 2), or reads the server's message and reports an ... |
| `_cnet_RecvFromLbs_NoticePatchData` | A part of a patch sent by the server: adds it to the download while a login is running |
| `_cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList` | The entry types of the room's members (the answer to 0x6413): sets the type of each member listed, found by id |

### [cnlbsf.c](cnlbsf.c)

| Function | What it does |
|---|---|
| `__cnet_SendAns_WarningMessage` | Answers the server's warning message at the login (0x6105) |
| `__cnet_SendReq_TopInformation` | Asks for the top information (request 0x614C); returns the packet's sequence number |
| `cnLBS_Get_LoginWarningMessage` | Copies out the login's warning message |
| `_cnet_RecvFromLbs_AnswerBillEstimate` | The answer to the server's bill estimate (command 0x6189): File 1 does nothing with it |
| `_cnet_RecvFromLbs_AnswerUserBinary` | The answer to request 0x6143: reports the result to the request's callback |
| `cnLBS_Get_TopInformation` | Copies out the top information |
| `__cnet_SendReq_MatchOpponentStatus` | Asks for the status of one player of the match (request 0x6917) |

### [cnlbsg.c](cnlbsg.c)

| Function | What it does |
|---|---|
| `__cnet_SendSet_ConnectionPair` | Answers the server's 0x6101 with the encoded key and the password of the login |
| `__cnet_SendSet_LoginFinish` | Tells the server that the login is done (0x6141) |
| `__cnet_SendSet_TelephoneNumber` | Answers the server's 0x6102 with the telephone number |
| `__cnet_SendSet_MiniDataRegist` | Registers the user's mini data (request 0x6190); returns the packet's sequence number |
| `__cnet_SendReq_EchoPacket` | Sends an echo (request 0x600E) and restarts the count until it comes back |
| `__cnet_Recv_UserIDandHandle` | Reads the users the login server returned, three at most: the id, handle and mini data of each |
| `_cnet_RecvFromLbs_AnswerPersonalDataChange` | The answer to request 0x6181: reports the result to the request's callback |
| `Lobby_AskMatchEntry` | Enters the room's match (enter 1) or takes the entry back (enter 0); the callback gets the server's answer |
| `_cnet_RecvFromLbs_MatchBattleCode` | The match's answer 0x6915: keeps its string and asks for the game rule |
| `_cnet_RecvFromLbs_MatchGameRule` | The match's game rule (0x6914): keeps its string and asks for the game server |
| `_cnet_RecvFromLbs_AnswerChatMessageTU` | The answer to a chat message to one user: reports the result to the request's callback |
| `_cnet_RecvFromLbs_MatchStart` | The match starts: raises event 1 |
| `__cnet_SendReq_PersonalDataChange` | Asks to change the personal data (request 0x6181); returns the packet's sequence number |
| `_cnet_RecvFromLbs_NoticePatchStart` | The server starts to send a patch: reads what it is and starts at the beginning of the download buffer |
| `__cnet_Recv_PatchStart` | Reads a patch's two names, version and size from the received packet |
| `__cnet_Recv_PatchData` | Appends a part of a patch to the download buffer |
| `_cnet_RecvFromLbs_RequestPatchFinish` | The patch is complete: checks its sum and gives the login's callback result 3, or 9 when it is wrong |
| `cnLBS_Get_PatchInformation` | Gives the patch's version and its two names |
| `cnLBS_Init_LobbyBgBurstProcess` | Clears the burst jobs |
| `__cnetSub_Return_BgProcess` | Ends a request: frees its slot and runs its callback with the answer res |
| `__cnetSub_Run_BgProcess` | Runs, each frame, every request slot waiting for its next step (state 2) and every burst job that is running |
| `__cnet_SendReq_MatchRejection` | Refuses the match (0x6918); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerPersonalRecordHeader` | The header of the player's record: how many parts it has, 2 at least, and their types |
| `_cnet_RecvFromLbs_AnswerPersonalRecordData` | One entry of the player's record: its numbers and, for part 1, the ids and handles of two groups of three users |
| `_cnet_RecvFromLbs_AnswerPersonalRecordVide` | The text and six bytes of one entry of the player's record |
| `__cnet_SendSet_FirstData` | Answers the server's 0x6103 with the first data of the login |
| `__cnet_SendReq_UserID` | Sends the id and handle of the user who logs in (request 0x6132) |
| `__cnet_Recv_UserID` | Reads the id the server gives the user who logs in |
| `__cnet_SendSet_ChatMessage` | Sends a chat line: len bytes of text, then its kind |
| `cnLBS_MatchStart` | Asks the server to start the match (0x6508) |
| `cnLBS_Read_MatchInfomation` | Starts to read the match's information in burst slot 7; -1 when it is already running |
| `_cnet_RecvFromLbs_MatchJoin` | The number of players in the match (0x6911): keeps it and asks for the player's own side |
| `_cnet_RecvFromLbs_MatchPlSide` | The player's side in the match (0x6912), from 1: keeps it from 0 and asks about the first player |
| `_cnet_RecvFromLbs_MatchGameServerAddr` | The game server's address and port (0x6916): keeps them and ends the match information |
| `__cnet_SendReq_MatchJoin` | Asks how many players the match has (request 0x6911); returns the packet's sequence number |
| `__cnet_SendReq_MatchPlSide` | Asks for the player's side in the match (request 0x6912) |
| `__cnet_SendReq_MatchOpponentInfo` | Asks for the information of one player of the match (request 0x6913) |
| `cnLBS_Get_MatchInfomation` | Copies out the match's information |
| `cnLBS_Get_GameServerAddress` | Gives the game server's address and its port, the port in network byte order |
| `cnLBS_Get_ChatMessage` | Copies out the received chat message |
| `_cnet_RecvFromLbs_NoticeChatMessage` | A chat message: keeps the sender, the text and its last four bytes and raises event 5 |
| `cnLBS_Get_ChatBinary` | Copies out the received binary message |
| `_cnet_RecvFromLbs_NoticeChatBinary` | A binary message: keeps the sender and the data and raises event 0xC |
| `_cnet_RecvFromLbs_NoticeChatMessageTU` | A chat message from one user: keeps the sender, the text and its last four bytes and raises event 0x2A |
| `__cnet_Return_MatchInformation` | Ends the match information and calls its callback; on an error the match is refused first |

### [cnlbsh.c](cnlbsh.c)

| Function | What it does |
|---|---|
| `cnLBS_LogoutLobbyServer` | Logs out of the lobby server; cb is the callback |
| `_cnet_RecvFromLbs_AnswerLogOut` | The answer to request 0x6002: gives the result to the request's callback |
| `_cnet_RecvFromLbs_AnswerShutDown` | The answer to the shutdown request (0x6006): gives the result to the request's callback |
| `_cnet_RecvFromLbs_NoticeShutDown` | The server shuts down: keeps its message and raises event 2 |
| `_cnet_RecvFromLbs_NoticeShutDownOpponent` | Notice 0x6004, another player was cut off: raises event 6 |
| `_cnet_RecvFromLbs_NoticeMatchCancel` | The match is cancelled: keeps the server's message and raises event 7 |
| `_cnet_RecvFromLbs_NoticeLobbyFull` | The lobby is full: keeps the server's message and raises event 8 |
| `cnLBS_Set_RoomRuleFinish` | Ends the settings of a new room; cb is the callback |
| `__cnet_Recv_ServerMessage` | Reads the server's message from the received packet |

### [file_download.c](file_download.c)

| Function | What it does |
|---|---|
| `async_request_begin` | async_request_begin: starts downloading the lobby's files from the server |
| `cnLBS_Get_FileDownloadInfo` | cnLBS_Get_FileDownloadInfo: gives the downloaded files: how many, and the list saying where each one is and its size |
| `Download_RequestFileList` | Download_RequestFileList: asks the lobby server for the list of files to download (server request 0x6881) |
| `read_file_sizes_answer` | read_file_sizes_answer: takes the server's answer to "which files are there?": how many, and each one's size |

### [front_end_menu_screen.c](front_end_menu_screen.c)

| Function | What it does |
|---|---|
| `FrontMenu_Run` | Runs front-end screen 10: its first step sets it up, the second runs it |
| `FrontMenu_Setup` | Sets the menu screen up: clears the widgets and the screen's work, then runs its first step |
| `FrontMenu_RunStep` | The running step of front-end screen 10: runs the menu's current step; when the player backs out (-2), FrontEnd_GoToScreen2 leaves for front-end screen 2 (in ... |
| `func_005BF800` | Runs the step held in the menu screen's work (File 2 has only the first two); -1 for any other step |
| `FrontMenu_FirstStep` | Screen 10's first step: puts up the widgets of menu table 0x1F with the cursor on the choice made last time |
| `FrontMenu_MoveCursor` | The list screen's running step (File 2's screen 10): the two shoulder buttons (0x800, 0x400) switch between its two lists (three when ... |

### [lb_bz23.c](lb_bz23.c)

| Function | What it does |
|---|---|
| `cnLbc_Set_NgServerId` | cnLbc_Set_NgServerId: notes that the lobby server just tried did not work, so it is not tried again ("Ng" is "no good"; the name is Monster Hunter's) |
| `Lobby_StartOver` | Lobby_StartOver: takes the player back to the start of the online lobby after the link to the lobby server is lost or dropped on purpose |

### [lb_cli.c](lb_cli.c)

| Function | What it does |
|---|---|
| `cnLbc_CheckInFloorOrder` | Returns the number chosen at a lobby level: 0 plaza, 1 lobby, 2 room |
| `get_selected_room_field` | Returns one of the three values the offline game takes back when the online play ends (start_game_from_lobby keeps them at D_002F88B8, D_002F88C0 and ... |
| `CallBack_Event_RoomProperty` | Notice: reads the property of the room the server has just named into its PlazaInfo entry |
| `CallBack_Event_RoomCapacity` | Notice: reads the five counts of the room the server has just named into its PlazaInfo entry |
| `check_top_information_level` | True when the lobby was entered in a way (gLobbyEntryKind) that level lets through: 1 only way 1, 2 ways 1 and 3, 3 all three |

### [lb_cli_f1.c](lb_cli_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CallBack_Event_RoomStatus` | CallBack_Event_RoomStatus: keeps a lobby room's status when the server reports it (open, full, playing...) |

### [lbs_send_rule.c](lbs_send_rule.c)

| Function | What it does |
|---|---|
| `Lbs_AnswerMatchRecord` | Lbs_AnswerMatchRecord: sends the lobby server the record of the game just played, when the server asks for it (server message 0x6138) (Lbs: lobby server) |

### [lobby_callbacks_f2.c](lobby_callbacks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyEnter_TakeAnswerF2` | LobbyEnter_TakeAnswerF2: called when the lobby server answers "may I enter this lobby?". If the screen was waiting for that answer (request 5): on yes (0) the ... |
| `RoomMembers_TakeList` | RoomMembers_TakeList: called when the server answers "who is in this room?" on the room screen (0xE) |
| `RoomPlayers_TakeCount` | RoomPlayers_TakeCount: called when the server answers "how many players are in this room?" on the room screen (lobby screen 14, 0xE) |

### [lobby_client_cnet_short.c](lobby_client_cnet_short.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_RequestBattleResult` | The server's message 0x6138 asks for the record of the game just played: the game sends it (Lbs_AnswerMatchRecord), but only while the login job (burst job 0) ... |
| `cnLBS_Read_PersonalRecord` | Starts burst job 8 (a burst job is one of the lobby client's background jobs, run one step a frame), which asks the server for the player's personal records |
| `__cnet_SendReq_PersonalRecord` | Sends the server request 0x6145: one part (part) of one personal record (entry) |
| `reset_net_session_state` | Clears the lobby client's state: not connected, its words at bytes 4 to 0x13 and 0x1469 (not named yet), and every request slot and burst job |
| `_cnet_RecvFromLbs_AnswerPlazaEntry` | The server's answer to request 0x6207 (enter a plaza): when it worked (result 0) the plaza becomes the one the player is in |
| `_cnet_RecvFromLbs_AnswerPlazaExit` | The server's answer to request 0x6306 (leave the plaza): when it worked, the player is in no plaza now |
| `_cnet_RecvFromLbs_AnswerLobbyEntry` | The server's answer to request 0x6305 (enter a lobby): when it worked, the lobby becomes the one the player is in |
| `_cnet_RecvFromLbs_AnswerRoomCreate` | The server's answer to request 0x6407 (make a room): when it worked, the new room becomes the one the player is in |
| `create_slot_sm_arm` | Makes a room: keeps the room's settings (name, password and rules) and starts burst job 6 (__cnet_bgProg_RoomSetRule), which sends them to the server, telling ... |
| `_cnet_RecvFromLbs_AnswerRoomEntry` | The server's answer to request 0x6406 (enter a room): when it worked, the room becomes the one the player is in |
| `_cnet_RecvFromLbs_AnswerRoomNamePermission` | The server's answer to request 0x6601: when it worked, keeps its one byte, the permission for a room's name, in the rule table |
| `_cnet_RecvFromLbs_AnswerRoomPasswordPermission` | The server's answer to request 0x6602: when it worked, keeps its one byte, the permission for a room's password, in the rule table |
| `__cnet_bgProg_ReadPersonalRecord` | Burst job 8, one step each frame: asks for each personal record in turn, waits for every answer, then tells the caller |

### [lobby_client_cnet_small.c](lobby_client_cnet_small.c)

| Function | What it does |
|---|---|
| `cnLBS_Answer_LoginWarningMessage` | Answers the server's message at the login (0x6105) with the player's answer |
| `cnLBS_Send_LoginFinish` | Tells the server that the login is done (__cnet_SendSet_LoginFinish) |
| `_cnet_RecvFromLbs_RequestTelephoneNumber` | The server's request 0x6102: sends the telephone number |
| `_cnet_RecvFromLbs_RequestPersonalDataRegist` | The server's request 0x6189: nothing to do |
| `cnLBS_Set_BattleResult` | Keeps the record of the match just played until the server asks for it (0x6138) |
| `Cnet_GetPlazaCount` | The number of plazas |
| `Cnet_GetLobbyCount` | The number of lobbies |
| `Cnet_GetRoomCount` | The number of rooms |
| `cnetGet_Room_LastRecvNumber` | The number of the plaza, lobby or room received last |
| `snapshot_area_data_block` | Copies the room's rules, names and choices |
| `_cnet_RecvFromLbs_AnswerRoomSetName` | The answer to request 0x6609: nothing to do |
| `_cnet_RecvFromLbs_AnswerRoomSetRule` | The answer to request 0x660B: nothing to do |
| `cnLBS_Get_AllocationProgressCount` | How many answers the list being read takes in all (cnlbs.c and cnlbsd.c work it out) |
| `Cnet_GetAnnexPlayerCount` | Copies out the number of players in the annex |
| `__cnet_Send_PatchLineCheck` | Answers 0x6124 with a halfword; returns the packet's sequence number |
| `_cnet_RecvFromLbs_NoticePatchFooter` | The server's notice 0x6123: nothing to do |
| `_cnet_RecvFromLbs_RequestRegurationVersion` | The server's request 0x6110: nothing to do |
| `_cnet_RecvFromLbs_NoticeRegurationAddress` | The server's notice 0x6111: nothing to do |
| `_cnet_RecvFromLbs_AnswerRegurationData` | The answer with the server's regulation data |
| `_cnet_RecvFromLbs_AnswerRegurationAgree` | The answer to request 0x6112: nothing to do |
| `cnLBS_Send_ChatMessage` | Sends a chat line: its kind, its text and the text's length |
| `PageObj_DoNothing` | An empty step |

### [lobby_connect.c](lobby_connect.c)

| Function | What it does |
|---|---|
| `connect_ps2` | connect_ps2: opens the connection to the lobby server |
| `LobbyRecv_Reset` | LobbyRecv_Reset: gets ready to receive a new message from the lobby server |

### [lobby_events_f1.c](lobby_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_id_and_handle_windows` | Draws the windows for choosing and confirming the player's ID and handle name: their rows of text ("ID:", "HN:", and 未登録, "not registered", for an empty one), ... |
| `func_0054DA20` | A message from another player: unless the sender is in D_008B5440, moves the kept message lines down one (up to 8) and puts the new one first |
| `RoomMember_Leave` | A member leaving the room (screen 0xE): removes it from the room's member list and from the 0x820-byte records at 0xD8588 of the data gScreenWorkMem points to, ... |
| `Raised` | Gives y moved by d (the callers pass -20: a text line drawn 20 pixels above its place in the table) |
| `draw_message_box_text` | Draws the text of message box number modal on a lobby web page's dialog: its lines from D_005DD390 (each in its colour, 20 pixels above its place), then what ... |
| `func_005511B0` | A message box's text, as a widget task |

### [lobby_events_f2.c](lobby_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Chat_ShowPushedLine` | Shows a pushed chat line unless its kind does not belong on the screen: on screen 4 only a line of kind 4 from one of the four listed players |
| `func_0054CAC0` | A message from another player: unless the sender is in D_008B5440, moves the kept message lines down one (up to 8), puts the new one first and plays the ... |
| `RoomMembers_DropLeaver` | A player left: drops them from the four member slots, moves the others up and clears the last |
| `RoomMember_Leave` | A member leaving the room (screen 0xC): removes it from the room's member list and from the 0x820-byte records at 0xC3048 of the data gScreenWorkMem points to, ... |

### [lobby_modal_tables_f1.c](lobby_modal_tables_f1.c)

**File 1 only.**

### [lobby_modal_tables_f2.c](lobby_modal_tables_f2.c)

**File 2 only.**

### [lobby_net.c](lobby_net.c)

| Function | What it does |
|---|---|
| `cnLBS_Set_CallBackNoticeEvent` | Keeps the function the lobby screens want called for one route (a kind of event the server sends, such as a member leaving) |
| `_cnetEvent_JumpCallBack` | Calls the function kept for this route, if there is one, with kind 1 and the route |
| `cnLBS_Init_LobbyBgProcess` | Frees every request slot |
| `__cnetSub_Set_BgProcess` | Books a free request slot for a request about to be sent, with the functions to call on its answer |
| `__cnetSub_Get_RestBgWork` | Counts the free request slots |
| `__cnet_SendSet_Logout` | Logs out of the lobby server (message 0x6002) |
| `__cnet_SendSet_ShutDown` | Asks the server to close the connection (message 0x6006) |
| `_cnet_RecvFromLbs_RequestLineCheck` | Answers the server's check that the connection still holds (message 0x6001), and notes that it did |
| `__cnet_SendSet_LineCheck` | Sends the answer to the server's line check (0x6001, with no payload) |
| `_cnet_RecvFromLbs_NoticeAnnexLeaver` | Passes the server's notice that a member left the annex (message 0x6214) to the lobby screens as event 5 |
| `LobbyMsg_GetU8` | Reads one byte of a received message into \*out |
| `LobbyMsg_GetU16` | Reads a 2-byte number (high byte first) of a received message |
| `LobbyMsg_GetU32` | Reads a 4-byte number (high byte first) of a received message |
| `GetRecvDataString` | Reads a text of a received message (a 2-byte length, then the letters) and ends it with a 0 |
| `GetRecvDataOption` | Copies n bytes of a received message as they are |
| `GetRecvDataOption3` | Reads a 2-byte length and that many bytes, keeping at most max of them |
| `LobbyMsg_RecvU16` | Reads the first field of the message received, a 2-byte number |
| `__cnet_Recv_ByteByteString` | Reads the message received as two bytes and a text |
| `LobbyPkt_Begin` | Starts a reply message with its command code, and with the sequence number of the message it answers |
| `LobbyPkt_SetError` | Sets a reply's error byte: 255 refuses the server's request |
| `LobbyPkt_End` | Ends a message: writes the payload's size into its header |
| `LobbyPkt_PutU8` | Adds one byte to a message's payload |
| `LobbyPkt_PutU16` | Adds a 2-byte number (high byte first) to a message's payload |
| `LobbyPkt_PutU32` | Adds a 4-byte number (high byte first) to a message's payload |
| `LobbyPkt_PutBytes` | Adds n bytes to a message's payload as they are |
| `__cnet_RecvFromLbs` | Finds and runs the handler of a message received: the first entry of the command tables with this code and kind that is one the game receives |
| `Lobby_RequestShutDown` | Asks the server to close the connection (LOBBY_CMD_SHUT_DOWN, 0x6006); onReply gets the answer |
| `Annex_RequestExit` | Asks to leave the annex (LOBBY_CMD_ANNEX_EXIT, 0x6211); onReply gets the server's answer |

### [lobby_record.c](lobby_record.c)

| Function | What it does |
|---|---|
| `LobbyRecord_CopyPersonal` | Copies the player's record, as cnLBS_Read_PersonalRecord asked for it, into table: the number of entries, each entry's parts (kind, values and state; two in ... |

### [lobby_server_requests_f2.c](lobby_server_requests_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Download_TakeFiles` | Takes the files the server sent: when the download worked (res.val 0) it copies the download list's rows into gDownloadFiles and each file's bytes into one ... |
| `copy_lobby_halfword` | Copies the number of players in the annex (a lobby's extra area) into gAnnexPlayerCount for the online front end |
| `Cnet_SendConnPair` | Runs when the server sends its connection pair (two numbers that pair this console with the server): reads it, sends it back, then sends the next command ... |
| `Cnet_TakeEcho` | Runs when the server's echo comes back while you log in: adds the echo's time (sixteen times D_0064C6DC, in the server's ticks) to a total and sends another ... |
| `_cnet_RecvFromLbs_AnswerBillEstimate` | Does nothing: the server's answer about the bill estimate (the price of play time) is ignored |
| `Cnet_SendPhone` | Runs when the server asks for it: sends the telephone number (cnet: Capcom's lobby client) |
| `func_005565B0` | Does nothing: an empty place in the lobby server's message table |
| `Lbs_SendMatchRecord` | Runs when the server asks (request 0x6138) for the record of the last match: sends it, while one is kept (D_0064C4E8) |
| `Record_ReadPersonal` | Reads one entry of a player's record (the numbers the records pages show) when the server sends it, while the record request waits (D_0064C608) |
| `Record_ReadPersonalText` | Reads the text and six bytes of one entry of a player's record when the server sends them, while the record request waits, and counts one more entry read |
| `func_00557670` | Sends the lobby server command 0x61A0 with one byte (D_00638E42) after the connection pair |
| `Notice_Read` | Runs when a server notice comes: while a request waits for it (burst slot 0) and no error is set, it keeps the notice's two numbers and tells the request ... |
| `ServerNotice_GetFirst` | Gives the first number of the last server notice |
| `ServerNotice_GetSecond` | Gives the second number of the last server notice |
| `Lbs_RecvServerMsg` | Runs when the server sends a message to show: reads it and signals event 2 |
| `Request_SetResult` | Writes a send request's result (byte 0xC of the request) |
| `Reply_ReadPieceCount` | Runs when an answer in pieces starts: reads how many pieces will follow (when there is no error), then lets the waiting request go on |
| `Cnet_GetPlazaName` | Copies plaza room's name (plazas are numbered from 1) into dst; the plaza list draws it |
| `Cnet_GetPlazaPlayerCounts` | Copies the first n player counts of plaza room's list into out, for the room list |
| `Cnet_GetPlazaExplanation` | Copies plaza room's explanation (the line under its name) into dst, for the plaza list |
| `Lbs_GetLobbyCount` | Gives the number of lobbies the server sent, for the lobby list |
| `Cnet_GetLobbyName` | Copies lobby room's name (lobbies are numbered from 1) into dst, for the lobby list |
| `Cnet_GetLobbyStatus` | Gives lobby room's status byte, for the lobby list |
| `Cnet_GetLobbyExplanation` | Copies lobby room's explanation into dst, for the lobby list |
| `Cnet_RecvLobbyCount` | Runs when the lobby list's answer starts: reads how many lobbies follow (when there is no error), then lets the waiting request go on |
| `func_0055B2B0` | Runs when its server answer comes: reads one setting byte into D_00654904 (when there is no error), then lets the waiting request go on |
| `func_0055B3E0` | As func_0055B2B0, for the setting byte D_00654905 |
| `func_0055BDF0` | As func_0055B2B0, for the setting byte D_00654906 |
| `func_0055C220` | Does nothing: an empty place in the lobby server's message table |
| `func_0055C230` | Does nothing: an empty place in the lobby server's message table |
| `Reply_ReadIdAndValues` | Reads an id and then n 2-byte numbers from the server's message |
| `UserSearch_GetPlace` | Gives where the user you searched for is: the plaza, lobby and room numbers and a kind byte |
| `UserSearch_Send` | Starts a search for a user (by id arg0) in the background (a request slot; arg1 is passed to the slot) |
| `UserSearch_CopyPlace` | Gives where the user you searched for is, as UserSearch_GetPlace does (the two are the same code) |
| `UserSearch_ReadPlace` | Reads where a searched-for user is from the server's answer: the plaza, lobby and room numbers and the kind byte |
| `Patch_Recv` | Runs when part of a patch (an update the server sends) arrives: reads it while a patch is expected (D_0064C4E8) |
| `func_005607A0` | Does nothing: an empty place in the lobby server's message table |
| `func_00560960` | Does nothing: an empty place in the lobby server's message table |
| `func_00560970` | Does nothing: an empty place in the lobby server's message table |
| `func_00560980` | Runs when its server message comes: calls func_703A40 in the network library (what it does is not known yet) |
| `func_00560990` | Does nothing: an empty place in the lobby server's message table |
| `Chat_Send` | Sends your typed chat line: the chat line (chat_line_f2.c) calls it with where to send (kind), the text and its length in bytes, which go on unchanged to ... |
| `func_00560B80` | Runs when its server notice comes: reads an 8-byte part and a text of up to 0x300 bytes, then signals event 0xC (a notice has come) |
| `func_00560DE0` | As func_00560B80, for the second kind of notice in the table (the same code) |
| `func_00561B20` | Does nothing: an empty place in the lobby server's message table |
| `Lbs_RecvServerMsgCb` | Runs when the server sends a message to show while a request waits: reads it and lets the request go on with answer 0x2B. Name: worked out from what it does |

### [net_downloads.c](net_downloads.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_DlData` | Asks for n bytes of a file from off on (request 0x6882); done gets the reply |
| `_cnet_RecvFromLbs_AnswerDlData` | The answer to request 0x6882: puts the part of the file in its place and counts it |
| `__cnet_CallBack_Result_DlFileList` | The answer to the request for the list of files to download: tells the download job the list has arrived (1), so it goes on to download the files, or that the ... |
| `__cnet_CallBack_Result_DlData` | The answer to one part of a file being downloaded: counts the part, or sets the count to 100 when it failed |
| `Download_RunJob` | The download job, a step a frame while it runs: asks for the list of files, then each file 0x200 bytes at a time (waiting until every part of a file has ... |

### [net_level0_list.c](net_level0_list.c)

| Function | What it does |
|---|---|
| `__cnet_Recv_ByteByte` | __cnet_Recv_ByteByte: reads two one-byte numbers from the message just received from the lobby server |
| `cnLBS_Read_PlazaCount` | cnLBS_Read_PlazaCount: asks the lobby server how many "plazas" (the lobby's top-level areas) there are (server request 0x6203) (cnLBS: lobby server request) |
| `LobbyReq_PlazaName` | LobbyReq_PlazaName: asks the lobby server for the name of one plaza (the top level of the lobby: Req, request) |

### [net_level1_list.c](net_level1_list.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_LobbyCount` | cnLBS_Read_LobbyCount: asks the lobby server how many lobbies there are (server request 0x6301) (cnLBS: lobby server request) |
| `cnLBS_Read_LobbyName` | cnLBS_Read_LobbyName: asks the lobby server for the name of one lobby (server request 0x6302) (cnLBS: lobby server request) |

### [net_level1_settings.c](net_level1_settings.c)

| Function | What it does |
|---|---|
| `RoomRule_RequestEditable` | RoomRule_RequestEditable: asks the lobby server whether one of a room's rules may be changed |

### [net_level1_settings_f2.c](net_level1_settings_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PersonalData_RequestSendF2` | PersonalData_RequestSendF2: sends the player's own details to the lobby server (server request 0x6190) |
| `Mail_RequestSendF2` | Mail_RequestSendF2: sends a mail to another player through the lobby server (server request 0x6704) |

### [net_level2_list.c](net_level2_list.c)

| Function | What it does |
|---|---|
| `cnLBS_LobbyExit` | cnLBS_LobbyExit: tells the lobby server the player is leaving the lobby they are in (server request 0x6408) (cnLBS: lobby server request) |
| `cnLBS_Read_RoomCount` | cnLBS_Read_RoomCount: asks the lobby server how many rooms the lobby has (server request 0x6401) (cnLBS: lobby server request) |
| `__cnet_SendReq_MatchEntryUser` | __cnet_SendReq_MatchEntryUser: asks the lobby server who has joined the game being set up in a room (__cnet_SendReq: request to the lobby server) |
| `LobbyReq_RoomPlayers` | LobbyReq_RoomPlayers: asks the lobby server for the players who have joined a room (Req: request) |

### [net_level2_records.c](net_level2_records.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_RoomPasswordPermission` | cnLBS_Read_RoomPasswordPermission: asks the lobby server whether a room's password may be changed (cnLBS: lobby server request) |
| `__cnet_Recv_RuleControl` | __cnet_Recv_RuleControl: reads the start of the server's answer about a room's rule: the rule's number and one of its choices, a byte each |

### [net_levels_enter.c](net_levels_enter.c)

| Function | What it does |
|---|---|
| `__cnet_KeepEntryFloorInfo` | Keeps id as the plaza (level 0), lobby (1) or room (2) being entered |
| `cnLBS_PlazaEntry` | Enters plaza id (request 0x6207); done gets the reply |
| `cnLBS_LobbyEntry` | Enters lobby id (request 0x6305) |
| `cnLBS_RoomCreate` | Creates room id (request 0x6407) |
| `cnLBS_RoomEntry` | Enters room id with a password (request 0x6406) |
| `LobbyReq_EnterLevels` | Jumps to a plaza, lobby and room at once (request 0x6209) |

### [net_login.c](net_login.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_NoticeUserId` | The server's notice 0x6131, with the account's users: event 1 for the login's callback |
| `LobbyNotify_LoginDone` | The server's notice 0x6104: the login is over |
| `__cnet_Login_Return` | Ends the login, with event 0 for its callback |
| `_cnet_RecvFromLbs_AnswerTopInformation` | The answer to request 0x614C: gathers its parts (up to 1,536 bytes each; the last is marked) and, once it is whole, takes a byte and a string out of it |
| `_cnet_RecvFromLbs_RequestWarningMessage` | The server's request 0x6105 during the login: gathers its parts as above and, once it is whole, takes a byte, a halfword and two strings out of it, the second ... |

### [net_party.c](net_party.c)

| Function | What it does |
|---|---|
| `cnLBS_AnswerAdminMessage` | cnLBS_AnswerAdminMessage: tells the lobby server that its notice to the players (server message 0x6706) has been received |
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
| `start_cancel_check` | Counts the frames Start is held on the first pad (back to 0 once it is let go) |
| `NetSetup_Dnas` | The DNAS check of the network start, one step a frame: loads the DNAS overlay, fades in, shows the DNAS window and progress bar, and runs the connection ... |

### [page_poster.c](page_poster.c)

| Function | What it does |
|---|---|
| `BsPosterQuit` | Ends the page poster with success (the same code as MH1's BsPosterQuit) |
| `PageReader_WaitAnswer` | Waits for the browser's answer: on success keeps the page it points to and goes on a step, else ends the page reader with a failure |
| `PageReader_StartParse` | Starts reading the page the answer pointed to and goes on a step |
| `PageReader_WaitParse` | Waits for the page to be read; when it says so, moves the page reader to its last stage |
| `PageReader_FailAfterAnswer` | Waits for the browser's answer, then ends the page reader with a failure |
| `PageReader_Quit` | Ends the page reader with success (the same code as MH1's BsPosterQuit) |
| `BsPoster_RunStage` | Runs the page poster's stage (the first of its two step counters) |
| `BsPosterInit` | Starts the page poster: clears the form and goes on to its next stage |
| `BsPosterMain` | Runs the step within the page poster's first stage |
| `BsPoster00_PostData0` | Fills the post's two fields and sends it to its address; when a field or the address is empty, goes to the last stage instead |
| `Browser_RunPageReader` | The browser's mode 2 (the third entry of gBrowserTopModes, the browser's mode table; the page poster is mode 1): runs the current stage of the page reader, a ... |
| `PageReader_Start` | The page reader's first stage: clears gBrowserResult and goes on to its next stage, step 0 |
| `PageReader_RunStage` | The page reader's second stage: runs its current step |
| `PageReader_RequestPage` | The page reader's first step: asks the browser for the page whose address the browser keeps at offset 0x4F7A0 of its work, then goes on a step |

### [picked_room_property.c](picked_room_property.c)

| Function | What it does |
|---|---|
| `LobbyDialog_GetGrow` | LobbyDialog_GetGrow: gives the first setting of the lobby room the player picked (gLobbyDialogGrow; which setting it is has not been read yet) |

### [received_message_header.c](received_message_header.c)

| Function | What it does |
|---|---|
| `__cnetSub_RecvThreeData` | __cnetSub_RecvThreeData: reads the front part (the "header") of a message that has arrived from the lobby server, and runs the function that deals with that ... |

### [recv_times_f2.c](recv_times_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_AnswerTimeLimits` | _cnet_RecvFromLbs_AnswerTimeLimits: takes two time limits the lobby server sends (_cnet_RecvFromLbs: message from the lobby server) |

Made by `tools/signs.py`.
