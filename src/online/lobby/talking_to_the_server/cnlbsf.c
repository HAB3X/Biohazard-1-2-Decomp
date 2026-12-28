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
   Tells the server what the player did with its login warning message (command 0x6105): 1 when the player read it, 0
   when the game skipped it. Runs from the login warning screen (LoginWarning_RunStep, through
   cnLBS_Answer_LoginWarningMessage).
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

/* Sends the request for the server's top information (command 0x614C): the news notice the player sees after logging
   in. Gives back the message's order number, which the server's answer carries back. Runs from
   cnLBS_Read_TopInformation.
   Name: from Monster Hunter 1's symbols.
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
   Copies the server's login warning message into d, for the login screen to show. Runs when the login reports that a
   warning is waiting (CallBack_Event_Login).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AAA40
void cnLBS_Get_LoginWarningMessage(CNET_H1004 *d) {
    *d = CnetSys_w.warnmsg;
}

/* cnLBS_Read_TopInformation: cnLBS_ stands for lobby server request.
   Asks the server for its top information (the news notice shown after login); the function cb hears when it has
   arrived. First it readies the space the notice arrives in: 4,096 bytes of the login's buffer, with the old notice
   cleared (the original does this twice). Gives back the number of the waiting request, or -1 when all 128 are in use.
   Runs when the notice screen opens (TopInfo_StepNotice).
   Name: from Monster Hunter 1's symbols.
   Code note: written in C's old style, as Monster Hunter's source has it; the shared list of these functions gives no
   input types, so each input arrives as a full 4-byte number, as in the original.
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
/* File 1's reader for the server's bill estimate (command 0x6142, what the online service would cost): it does nothing:
   File 1 keeps a reader for the message but makes no use of it. Runs when that message arrives (the lobby's table of
   message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH1-SYM lobby 0x005AAB20 (Monster Hunter 2 has the same code at 0x00707C80)
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}
#endif

/* _cnet_RecvFromLbs_AnswerUserBinary: _cnet_RecvFromLbs_ stands for message from the lobby server.
   The server's answer to command 0x6143 (what it asks is not known yet; nothing we have found sends it): passes the
   result back to the code that asked. Runs when that message arrives (the lobby's table of message readers calls it).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void _cnet_RecvFromLbs_AnswerUserBinary(void) {
    _cnet_Return_CallBack(0);
}

/* cnLBS_Get_TopInformation: cnLBS_ stands for lobby server request.
   Copies the server's top information (the news notice) into d, for the notice screen to show. Always gives back 0.
   Runs on the notice screen once the notice has arrived (TopInfo_StepNotice).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AAC40
int cnLBS_Get_TopInformation(CNET_B1004 *d) {
    *d = CnetSys_w.topinfo;
    return 0;
}

/* __cnet_SendReq_MatchOpponentStatus: __cnet_SendReq_ stands for request to the lobby server.
   Asks the server for the status of one player of the game about to start (command 0x6917), by the player's place in
   the game's list (counting from 1; what the status holds is not known yet). Runs while the game's information is read,
   once for each player (_cnet_RecvFromLbs_MatchOpponentInfo and _cnet_RecvFromLbs_MatchOpponentStatus ask for the next
   one).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005AC9E0 (same shape as MH1's __cnet_SendReq_MatchOpponentStatus)
void __cnet_SendReq_MatchOpponentStatus(int index) {
    SetSendCommand(&send_work, LBS_CMD(LOBBY_CMD_MATCH_OPPONENT_STATUS, 0xAA));
    SetSendData8(&send_work, index);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}
