/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsf.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define __cnet_SendAns_WarningMessage func_00556880
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

void cnLBS_Get_LoginWarningMessage(CNET_H1004 *d);

int cnLBS_Answer_LoginWarningMessage(void);


// src: MH1 0x005AAAA0
void __cnet_SendAns_WarningMessage(int arg0) {
    SetSendCommand(&send_work, MH2V(GV(0x14, 0x12), 0x12));
    SetSendData8(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

int cnLBS_Send_LoginFinish(void);

void _cnet_RecvFromLbs_AnswerBillEstimate(void);

void _cnet_RecvFromLbs_AnswerUserBinary(void);

int cnLBS_Read_TopInformation();

int cnLBS_Get_TopInformation(CNET_B1004 *d);


// src: MH1 0x005AAC80
int __cnet_SendReq_TopInformation(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0x1F, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}
