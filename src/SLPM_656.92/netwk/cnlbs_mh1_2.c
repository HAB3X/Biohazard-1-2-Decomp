/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/cnlbs_mh1_2.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define SetSendData32 SetSendData8
#define __cnet_Recv_MemberSub func_0055EFB0
#define __cnet_Recv_RoomMember func_0055EF70
#define __cnet_SendReq_RoomMember __cnet_SendReq_RoomPasswordInfo
#define __cnet_SendReq_RuleControl __cnet_SendSet_ChatBinaryTU
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on
int cnLBS_Get_ConditionSearchUser(void **arg0);
int cnLBS_Get_PlazaCount(u16 *arg0);
int cnLBS_Get_LobbyCount(u16 *arg0);
int cnLBS_Get_RoomCount(u16 *arg0);
int cnetGet_Room_LastRecvNumber(u16 *arg0);

void __cnet_SendSet_PersonalDataAge(void);
int __cnet_SendReq_SearchUser(int arg0);
int func_0055F710(int arg0);

/* Outbreak's value: 0xB3 (source: GV(0xB8, 0xD6)) */
// src: MH1 0x005A3730
void __cnet_SendSet_PersonalDataAge(void) {
    SetSendCommand(&send_work, 0xb7);
    SetSendData8(&send_work, CnetSys_w.pdata.age);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Outbreak's value: 0xE0 (source: MH2V(GV(0xEA, 0x109), 0x151)) */
// src: MH1 0x005A2D50
int __cnet_SendReq_SearchUser(int arg0) {
    int cmd = SetSendCommand(&send_work, 0xe5) & 0xFFFF;
    SetSendStringData2(&send_work, arg0, MH2V(6, 0xC));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0xE0 (source: MH2V(GV(0xEA, 0x109), 0x151)) */
// src: MH1 0x005A2D50
int func_0055F710(int arg0) {
    int cmd = SetSendCommand(&send_work, 0xe7) & 0xFFFF;
    SetSendStringData2(&send_work, arg0, MH2V(6, 0xC));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}
