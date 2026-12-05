/* NETWK.BIN: lobby server login warning and top information.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsf.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#include "common.h"
#include "mh1/lbnet_proto.h"

// src: MH1 0x005AAA40
void cnLBS_Get_LoginWarningMessage(CNET_H1004 *d) {
    *d = CnetSys_w.warnmsg;
}

// src: MH1 0x005AAB40
int cnLBS_Read_TopInformation(cb)
int cb; {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    CnetSys_w.xff0 = 0;
    CnetSys_w.xff4 = 0x1000;
    CnetSys_w.xff8 = CnetSys_w.loginbuf.b;
    memset(&CnetSys_w.topinfo, 0, 0x1004);
    memset(&CnetSys_w.loginbuf, 0, 0x2000);
    CnetSys_w.xff0 = 0;
    CnetSys_w.xff4 = 0x1000;
    CnetSys_w.xff8 = CnetSys_w.loginbuf.b;
    memset(&CnetSys_w.topinfo, 0, 0x1004);
    memset(&CnetSys_w.loginbuf, 0, 0x2000);
    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_TopInformation();
        return slot;
    }
    return -1;
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void _cnet_RecvFromLbs_AnswerUserBinary(void) {
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005AAC40
int cnLBS_Get_TopInformation(CNET_B1004 *d) {
    *d = CnetSys_w.topinfo;
    return 0;
}

int __cnet_SendReq_TopInformation(void);
