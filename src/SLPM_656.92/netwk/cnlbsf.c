/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/cnlbsf.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsf.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define __cnet_SendAns_WarningMessage func_00556880
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

int __cnet_SendSet_Logout(void);
int __cnet_SendSet_ShutDown(void);
int __cnet_SendReq_MatchRejection(void);
int __cnet_SendReq_TimingValue(void);
int LobbyPkt_CurrentPlace(void);
int func_0055ECB0(void);
int func_00560860(void);
int func_005D10B0(void);

// src: MH1 0x005AAC80
int __cnet_SendSet_Logout(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0x2, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005AAC80
int __cnet_SendSet_ShutDown(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0x4, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005AAC80
int __cnet_SendReq_MatchRejection(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0xb1, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005AAC80
int __cnet_SendReq_TimingValue(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0xd8, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005AAC80
int LobbyPkt_CurrentPlace(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0xda, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005AAC80
int func_0055ECB0(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0xdc, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005AAC80
int func_00560860(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0xc3, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005AAC80
int func_005D10B0(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0xce, 0x1B), 0x1B)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}
