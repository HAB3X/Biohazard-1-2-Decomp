/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > cnlbsf.c */
/* NETWK.BIN: the lobby client's answer to the login's warning message, the request for the server's top information,
 * and the opponents' status in a match.
 * Each function stands alone; read them in any order.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsf.c. */

#include "capcom/lbnet_proto.h"
#include "common.h"
#include "netwk_ver.h"
#include "capcom/lobby_cmd.h"

/* __cnet_SendAns_WarningMessage: lobby client, send ans warning message.
   Answers the server's warning message at the login (0x6105).
   File 1 JP/US + File 2 only. */
// src: MH1 0x005AAAA0
void __cnet_SendAns_WarningMessage(int answer) {
    SetSendCommand(&send_work, LOBBY_CMD_WARNING_MESSAGE);
    SetSendData8(&send_work, answer);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* __cnet_SendReq_TopInformation: request to the lobby server, top information.
   Asks for the top information (request 0x614C); returns the packet's sequence number.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005AAC80
int __cnet_SendReq_TopInformation(void) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_TOP_INFORMATION) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* cnLBS_Get_LoginWarningMessage: lobby server request, get login warning message.
   Copies out the login's warning message.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005AAA40
void cnLBS_Get_LoginWarningMessage(CNET_H1004 *d) {
    *d = CnetSys_w.warnmsg;
}

/* cnLBS_Read_TopInformation: lobby server request, read top information.
   Asks for the top information; cb is the callback. The original clears the buffers twice. Returns the request's slot,
   -1 when none is free.
   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005AAB40
int cnLBS_Read_TopInformation(cb)
int cb; {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    CnetSys_w.xff0 = 0;
    CnetSys_w.xff4 = 0x1000;
    CnetSys_w.xff8 = CnetSys_w.loginbuf.b;
    memset(&CnetSys_w.topinfo, 0, sizeof(CnetSys_w.topinfo));
    memset(&CnetSys_w.loginbuf, 0, sizeof(CnetSys_w.loginbuf));
    CnetSys_w.xff0 = 0;
    CnetSys_w.xff4 = 0x1000;
    CnetSys_w.xff8 = CnetSys_w.loginbuf.b;
    memset(&CnetSys_w.topinfo, 0, sizeof(CnetSys_w.topinfo));
    memset(&CnetSys_w.loginbuf, 0, sizeof(CnetSys_w.loginbuf));
    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_TopInformation();
        return slot;
    }
    return -1;
}

#ifdef VERSION_F1
/* _cnet_RecvFromLbs_AnswerBillEstimate: message from the lobby server, answer bill estimate.
   The answer to the server's bill estimate (command 0x6189): File 1 does nothing with it.
   File 1 JP/US only. */
// src: MH2 0x00707C80
// src: MH1-SYM lobby 0x005AAB20
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}
#endif

/* _cnet_RecvFromLbs_AnswerUserBinary: message from the lobby server, answer user binary.
   The answer to request 0x6143: reports the result to the request's callback.
   File 1 JP/US + File 2 only. */
void _cnet_RecvFromLbs_AnswerUserBinary(void) {
    _cnet_Return_CallBack(0);
}

/* cnLBS_Get_TopInformation: lobby server request, get top information.
   Copies out the top information.
   File 1 JP/US + File 2 only. */
// src: MH1 0x005AAC40
int cnLBS_Get_TopInformation(CNET_B1004 *d) {
    *d = CnetSys_w.topinfo;
    return 0;
}

/* __cnet_SendReq_MatchOpponentStatus: request to the lobby server, match opponent status.
   Asks for the status of one player of the match (request 0x6917).
   File 1 JP/US + File 2 only. */
// src: MH1 0x005AC9E0 (same shape as MH1's __cnet_SendReq_MatchOpponentStatus)
void __cnet_SendReq_MatchOpponentStatus(int index) {
    SetSendCommand(&send_work, LOBBY_CMD_MATCH_OPPONENT_STATUS);
    SetSendData8(&send_work, index);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}
