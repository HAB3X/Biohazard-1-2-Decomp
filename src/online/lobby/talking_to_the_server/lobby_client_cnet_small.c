/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lobby_client_cnet_small.c */
/* NETWK.BIN: small pieces of the lobby client (the part of the game that talks to Capcom's lobby server): readers of
   the counts of plazas, lobbies and rooms, the answer to the login's warning message, the record of the game just
   played kept for the server, and the server's messages that need nothing done. Each function stands alone.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"
#include "lobby_talking_to_the_server_decls.h"
#include "online_secure_web_decls.h"
#include "lobby_client_cnet_small_decls.h"
#include "capcom/lobby_cmd.h"

/* cnLBS_Answer_LoginWarningMessage: cnLBS_ stands for lobby server request.
   Sends the player's answer to the warning message the server shows at the login (message 0x6105). Runs when the player
   answers it (LoginWarning_RunStep). Answers 0.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnLBS_Answer_LoginWarningMessage(int answer) {
    __cnet_SendAns_WarningMessage(answer);
    return 0;
}

/* cnLBS_Send_LoginFinish: cnLBS_ stands for lobby server request.
   Tells the server that the login is done. The last login screen (LoginFinish_RunStep) runs it. Answers 0.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnLBS_Send_LoginFinish(void) {
    __cnet_SendSet_LoginFinish();
    return 0;
}

/* The server asks for the telephone number (command 0x6102; the online service's accounts were tied to a telephone
   line): sends it the number from the login settings. Runs during the login, when the server asks (the lobby's table of
   message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestTelephoneNumber(void) {
    __cnet_SendSet_TelephoneNumber();
}

/* The server's request to register the player's personal details (command 0x6189): File 1 does nothing with it; it
   keeps a reader for the message but answers nothing, so the server's request goes unanswered. Runs when that message
   arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestPersonalDataRegist(void) {
}

/* Keeps the record of the game just played (132 bytes) until the server asks for it (request 0x6138). File 2's battle
   result code (BattleResult_RecordF2) runs it as a game ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cnLBS_Set_BattleResult(NetBlock84 *src) {
    D_0064CA94[0] = *src;
}

/* Cnet_GetPlazaCount: Cnet_ stands for lobby client.
   Copies the number of plazas the server gave into count. Answers 0. The plaza list reads it when the list comes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Cnet_GetPlazaCount(u16 *count) {
    *count = CNET_F1(u16, 0x488C);
    return 0;
}

/* Cnet_GetLobbyCount: Cnet_ stands for lobby client.
   Copies the number of lobbies the server gave into count. Answers 0. The lobby list reads it when the list comes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Cnet_GetLobbyCount(u16 *count) {
    *count = CNET_F1(u16, 0x488E);
    return 0;
}

/* Cnet_GetRoomCount: Cnet_ stands for lobby client.
   Copies the number of rooms the server gave into count. Answers 0. The room list reads it when the list comes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Cnet_GetRoomCount(u16 *count) {
    *count = CNET_F1(u16, 0x4890);
    return 0;
}

/* Copies into id the number of the plaza, lobby or room the server sent news of last. Always gives back 0. The news
   listeners read it to know which entry to update: the room property, room capacity and room status events, the player
   counts and the game sign-up counts.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnetGet_Room_LastRecvNumber(u16 *id) {
    *id = CnetSys_w.last_id;
    return 0;
}

/* Copies the room's rules (their names and choices) into d. Answers 0. Runs when the player opens a room's details
   (ChosenRoom_Open).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005BF950 (same shape as cnLBS_Get_RoomRuleAllocation)
int snapshot_area_data_block(int unused, CNET_RULETBL *d) {
    *d = CnetSys_w.ruletbl;
    return 0;
}

/* _cnet_RecvFromLbs_AnswerRoomSetName: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The answer to setting the room's name (command 0x6609): nothing to do. The room setup job does not wait for it; it
   waits only for the answer to "settings finished". Runs when that message arrives (the lobby's table of message
   readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRoomSetName(void) {
}

/* _cnet_RecvFromLbs_AnswerRoomSetRule: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The answer to setting one of the room's rules (command 0x660B): nothing to do. The room setup job does not wait for
   it; it waits only for the answer to "settings finished". Runs when that message arrives (the lobby's table of message
   readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRoomSetRule(void) {
}

/* cnLBS_Get_AllocationProgressCount: cnLBS_ stands for lobby server request.
   Copies into count how many answers the list being read takes in all (cnlbs.c and cnlbsd.c work it out), so the screen
   can show how far it has got. Answers 0.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnLBS_Get_AllocationProgressCount(u16 *count) {
    *count = CNET_F1(u16, 0x1032);
    return 0;
}

/* Copies into value the number of players in the annex (a side area of the lobby), as the server last sent it. Always
   gives back 0. The annex screen reads it to show the count (Annex_ReadPlayerCount, AnnexCount_OnResult; File 2's
   copy_lobby_halfword).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Cnet_GetAnnexPlayerCount(u16 *value) {
    *value = CNET_F1(u16, 0x32706);
    return 0;
}

/* __cnet_Send_PatchLineCheck: __cnet_ stands for lobby client.
   Answers the server's line check during a patch download (command 0x6124) with value, the 2-byte number the server
   sent, so the server sees the line works. Gives back the message's order number. Runs from
   _cnet_RecvFromLbs_ReqestPatchLineCheck.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int __cnet_Send_PatchLineCheck(int value) {
    int seq = (u16)SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_PATCH_LINE_CHECK, 0xC1));

    SetSendData16(&send_work, value);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* _cnet_RecvFromLbs_NoticePatchFooter: _cnet_RecvFromLbs_ stands for message from the lobby server.
   News of the end of a patch (command 0x6123): nothing to do; the patch is checked when the server says it is complete
   (_cnet_RecvFromLbs_RequestPatchFinish). Runs when that message arrives (the lobby's table of message readers calls
   it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_NoticePatchFooter(void) {
}

/* The server asks for the version of the service's terms the player agreed to (command 0x6110; "reguration" is Capcom's
   spelling of regulation): nothing to do, and no answer is sent. Runs when that message arrives (the lobby's table of
   message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestRegurationVersion(void) {
}

/* News of where the service's terms can be read (command 0x6111): nothing to do. Runs when that message arrives (the
   lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_NoticeRegurationAddress(void) {
}

/* File 1's reader for the answer to a lobby web page request (command 0x6801, LOBBY_CMD_HTTP_GET); Capcom's name calls
   it the data of the service's terms ("reguration" is Capcom's spelling of regulation). Monster Hunter 1 passes it to
   its web page reader; Outbreak calls code outside this program at address 0x00714A40, which in the web page program
   (NETHTTP.BIN) is the step that reads the body of a web answer. Whether that program is the one in memory at the time
   is not known. File 2's twin is func_00560980. Runs when that message arrives (the lobby's table of message readers
   calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRegurationData(void) {
    func_00714A40();
}

/* The answer to "the player agrees to the terms" (command 0x6112): nothing to do. Runs when that message arrives (the
   lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRegurationAgree(void) {
}

/* cnLBS_Send_ChatMessage: cnLBS_ stands for lobby server request.
   Sends a chat line to the server: its kind, its text and the text's length. Runs when the player sends a chat line
   (SendChat).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void cnLBS_Send_ChatMessage(int kind, int text, int len) {
    __cnet_SendSet_ChatMessage(kind, text, len);
}

/* Does nothing. The web page's objects get it as both their task and their drawing step when the page's objects are
   cleared (Page_AllocObjs), so an unused object does nothing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageObj_DoNothing(void) {
}
