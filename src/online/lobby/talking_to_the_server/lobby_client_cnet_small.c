/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > lobby_client_cnet_small.c */
/* NETWK.BIN: small getters and answers of the lobby client: the numbers of plazas, lobbies and rooms, the login's
 * warning answer, the match record kept for the server, and the server messages that need nothing done.
 * Each function stands alone; read them in any order. */
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"
#include "lobby_talking_to_the_server_decls.h"
#include "online_secure_web_decls.h"
#include "lobby_client_cnet_small_decls.h"
#include "capcom/lobby_cmd.h"

/* The record of the match just played (lbs_send_rule.c), as words for the copy. */


/* cnLBS_Answer_LoginWarningMessage: lobby server request, answer login warning message.
   Answers the server's message at the login (0x6105) with the player's answer.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnLBS_Answer_LoginWarningMessage(int answer) {
    __cnet_SendAns_WarningMessage(answer);
    return 0;
}

/* cnLBS_Send_LoginFinish: lobby server request, send login finish.
   Tells the server that the login is done (__cnet_SendSet_LoginFinish).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnLBS_Send_LoginFinish(void) {
    __cnet_SendSet_LoginFinish();
    return 0;
}

/* _cnet_RecvFromLbs_RequestTelephoneNumber: message from the lobby server, request telephone number.
   The server's request 0x6102: sends the telephone number.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestTelephoneNumber(void) {
    __cnet_SendSet_TelephoneNumber();
}

/* The server's request 0x6189: nothing to do.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestPersonalDataRegist(void) {
}

/* cnLBS_Set_BattleResult: lobby server request, set battle result.
   Keeps the record of the match just played until the server asks for it (0x6138).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cnLBS_Set_BattleResult(NetBlock84 *src) {
    D_0064CA94[0] = *src;
}

/* Cnet_GetPlazaCount: lobby client, get plaza count.
   The number of plazas.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Cnet_GetPlazaCount(u16 *count) {
    *count = CNET_F1(u16, 0x488C);
    return 0;
}

/* Cnet_GetLobbyCount: lobby client, get lobby count.
   The number of lobbies.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 Cnet_GetLobbyCount(u16 *count) {
    *count = CNET_F1(u16, 0x488E);
    return 0;
}

/* Cnet_GetRoomCount: lobby client, get room count.
   The number of rooms.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Cnet_GetRoomCount(u16 *count) {
    *count = CNET_F1(u16, 0x4890);
    return 0;
}

/* The number of the plaza, lobby or room received last.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnetGet_Room_LastRecvNumber(u16 *id) {
    *id = CnetSys_w.last_id;
    return 0;
}

/* Copies the room's rules, names and choices.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005BF950 (same shape as cnLBS_Get_RoomRuleAllocation)
int snapshot_area_data_block(int unused, CNET_RULETBL *d) {
    *d = CnetSys_w.ruletbl;
    return 0;
}

/* _cnet_RecvFromLbs_AnswerRoomSetName: message from the lobby server, answer room set name.
   The answer to request 0x6609: nothing to do.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRoomSetName(void) {
}

/* _cnet_RecvFromLbs_AnswerRoomSetRule: message from the lobby server, answer room set rule.
   The answer to request 0x660B: nothing to do.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRoomSetRule(void) {
}

/* cnLBS_Get_AllocationProgressCount: lobby server request, get allocation progress count.
   How many answers the list being read takes in all (cnlbs.c and cnlbsd.c work it out).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 cnLBS_Get_AllocationProgressCount(u16 *count) {
    *count = CNET_F1(u16, 0x1032);
    return 0;
}

/* Cnet_GetAnnexPlayerCount: lobby client, get annex player count.
   Copies out the number of players in the annex.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 Cnet_GetAnnexPlayerCount(u16 *value) {
    *value = CNET_F1(u16, 0x32706);
    return 0;
}

/* __cnet_Send_PatchLineCheck: lobby client, send patch line check.
   Answers 0x6124 with a halfword; returns the packet's sequence number.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int __cnet_Send_PatchLineCheck(int value) {
    int seq = (u16)SetSendCommand(&send_work, LOBBY_CMD_PATCH_LINE_CHECK);

    SetSendData16(&send_work, value);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* _cnet_RecvFromLbs_NoticePatchFooter: message from the lobby server, notice patch footer.
   The server's notice 0x6123: nothing to do.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_NoticePatchFooter(void) {
}

/* The server's request 0x6110: nothing to do.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_RequestRegurationVersion(void) {
}

/* The server's notice 0x6111: nothing to do.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_NoticeRegurationAddress(void) {
}

/* The answer with the server's regulation data. MH1 passes it on to _cnet_RecvFromLbs_AnswerBrowserMethodGet;
   Outbreak jumps to 0x00714A40, outside NETWK.BIN. In NETHTTP.BIN that address is func_00714A40 of cp_http.c, the
   step that reads the body of an HTTP answer; whether that module is the one in memory here is not known.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRegurationData(void) {
    func_00714A40();
}

/* The answer to request 0x6112: nothing to do.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void _cnet_RecvFromLbs_AnswerRegurationAgree(void) {
}

/* cnLBS_Send_ChatMessage: lobby server request, send chat message.
   Sends a chat line: its kind, its text and the text's length.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void cnLBS_Send_ChatMessage(int kind, int text, int len) {
    __cnet_SendSet_ChatMessage(kind, text, len);
}

/* An empty step. The web page's work objects get it as both their task and their draw step when the page's objects
   are cleared (Page_AllocObjs), so an unused object does nothing.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void PageObj_DoNothing(void) {
}
