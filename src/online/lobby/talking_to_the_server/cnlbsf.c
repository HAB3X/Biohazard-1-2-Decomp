/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > cnlbsf.c */
/* NETWK.BIN: a few of the lobby client's messages to and from the lobby server: the answer to the warning message the
   server can show at login, the request for the server's top information (the notice the player sees after logging in),
   and the request for an opponent's status in a match. Each function stands alone; read them in any order.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsf.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "capcom/lbnet_proto.h"
#include "common.h"
#include "netwk_ver.h"
#include "capcom/lobby_cmd.h"

/* __cnet_SendAns_WarningMessage: __cnet_ stands for lobby client.
   Sends the player's answer to the server's login warning message (command 0x6105), after the player has read it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AAAA0
void __cnet_SendAns_WarningMessage(int answer) {
    SetSendCommand(&send_work, LOBBY_CMD_WARNING_MESSAGE);
    SetSendData8(&send_work, answer);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Sends the request for the server's top information (request 0x614C); returns the request's sequence number (the
   number the server's reply carries back).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AAC80
int __cnet_SendReq_TopInformation(void) {
    int seq = SetSendCommand(&send_work, LOBBY_CMD_TOP_INFORMATION) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* cnLBS_Get_LoginWarningMessage: cnLBS_ stands for lobby server request.
   Copies the server's login warning message out to d, for the login screen to show.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AAA40
void cnLBS_Get_LoginWarningMessage(CNET_H1004 *d) {
    *d = CnetSys_w.warnmsg;
}

/* cnLBS_Read_TopInformation: cnLBS_ stands for lobby server request.
   Asks the server for its top information (the notice shown after login); cb is the function called when it arrives.
   First it gets the receive space ready: 4,096 bytes from the login buffer, with the old notice cleared (the original
   does this twice). Returns the background job slot, or -1 when none is free.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   match: an old-style definition, as in Monster Hunter's source; lbnet_proto.h declares it without a prototype, so
   callers' arguments arrive promoted to int.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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
/* _cnet_RecvFromLbs_AnswerBillEstimate: _cnet_RecvFromLbs_ stands for message from the lobby server.
   File 1's handler for the server's bill estimate (command 0x6189): it does nothing.
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x00707C80
// src: MH1-SYM lobby 0x005AAB20
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}
#endif

/* _cnet_RecvFromLbs_AnswerUserBinary: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The handler for the server's answer to request 0x6143: tells the request's waiting function it is done (result 0).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerUserBinary(void) {
    _cnet_Return_CallBack(0);
}

/* cnLBS_Get_TopInformation: cnLBS_ stands for lobby server request.
   Copies the server's top information out to d, for the notice screen (TopInfo_StepNotice); always returns 0.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AAC40
int cnLBS_Get_TopInformation(CNET_B1004 *d) {
    *d = CnetSys_w.topinfo;
    return 0;
}

/* Asks the server for the status of player index of the match (request 0x6917), while the match's players are listed.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC9E0 (same shape as MH1's __cnet_SendReq_MatchOpponentStatus)
void __cnet_SendReq_MatchOpponentStatus(int index) {
    SetSendCommand(&send_work, LOBBY_CMD_MATCH_OPPONENT_STATUS);
    SetSendData8(&send_work, index);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}
