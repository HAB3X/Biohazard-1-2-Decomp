/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsf.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

void cnLBS_Get_LoginWarningMessage(CNET_H1004 *d);

int cnLBS_Answer_LoginWarningMessage(void);


/* Outbreak's value: 0xA6 (source: MH2V(GV(0x14, 0x12), 0x12)) */
// src: MH1 0x005AAAA0 (the code of MH1's __cnet_SendAns_WarningMessage)
void __cnet_SendAns_WarningMessage(int arg0) {
    SetSendCommand(&send_work, BY_GAME(0xA6, 0xAA));
    SetSendData8(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

int cnLBS_Send_LoginFinish(void);

void _cnet_RecvFromLbs_AnswerBillEstimate(void);

void _cnet_RecvFromLbs_AnswerUserBinary(void);

int cnLBS_Read_TopInformation();

int cnLBS_Get_TopInformation(CNET_B1004 *d);

int __cnet_SendReq_TopInformation(void);
