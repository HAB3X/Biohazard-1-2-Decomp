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

/* _cnet_RecvFromLbs_RequestTelephoneNumber: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's request 0x6102: sends it the telephone number.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestTelephoneNumber(void) {
    __cnet_SendSet_TelephoneNumber();
}

/* The server's request 0x6189 (register personal data): the game does nothing with it.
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

/* Copies the number of the plaza, lobby or room the server sent last into id. Answers 0. The room capacity event
   (CallBack_Event_RoomCapacity) reads it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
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
   The answer to request 0x6609 (set the room's name): nothing to do.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRoomSetName(void) {
}

/* _cnet_RecvFromLbs_AnswerRoomSetRule: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The answer to request 0x660B (set the room's rules): nothing to do.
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

/* Copies the number of players in the annex (a part of the lobby; what the player sees of it is not known yet) into
   value. Answers 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Cnet_GetAnnexPlayerCount(u16 *value) {
    *value = CNET_F1(u16, 0x32706);
    return 0;
}

/* __cnet_Send_PatchLineCheck: __cnet_ stands for lobby client.
   Answers the server's message 0x6124 (the line check for an update patch) with a 16-bit value. Answers the packet's
   sequence number.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int __cnet_Send_PatchLineCheck(int value) {
    int seq = (u16)SetSendCommand(&send_work, LOBBY_CMD_PATCH_LINE_CHECK);

    SetSendData16(&send_work, value);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* _cnet_RecvFromLbs_NoticePatchFooter: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's notice 0x6123 (the end of an update patch): nothing to do.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_NoticePatchFooter(void) {
}

/* The server's request 0x6110 (the rules' version): nothing to do.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestRegurationVersion(void) {
}

/* The server's notice 0x6111 (where the rules are): nothing to do.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_NoticeRegurationAddress(void) {
}

/* The answer with the server's rules ("reguration" in Capcom's spelling). Monster Hunter 1 passes it on to
   _cnet_RecvFromLbs_AnswerBrowserMethodGet; Outbreak jumps to 0x00714A40, outside NETWK.BIN. In NETHTTP.BIN that
   address is func_00714A40 of cp_http.c, the step that reads the body of a web answer; whether that program is the one
   in memory here is not known.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRegurationData(void) {
    func_00714A40();
}

/* The answer to request 0x6112 (agree to the rules): nothing to do.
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
