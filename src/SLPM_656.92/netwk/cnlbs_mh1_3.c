/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/cnlbs_mh1_3.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define __cnet_Recv_MemberSub func_0055EFB0
#define cnLBS_Get_LobbyName func_0055A310
#define cnLBS_AnswerAdminMessage func_005604C0
#define __cnet_SendReq_PersonalDataChange func_0055E9B0
#define __cnet_SendReq_RoomJoinInfo func_0055AC80
#define __cnet_Recv_RoomMember func_0055BB50
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on
int cnLBS_Get_ConditionSearchUser(void **arg0);
int cnLBS_Get_PlazaCount(u16 *arg0);
int cnLBS_Get_LobbyCount(u16 *arg0);
int cnLBS_Get_RoomCount(u16 *arg0);
int cnetGet_Room_LastRecvNumber(u16 *arg0);

void SetSendData32();
void SetSendData8();
int func_0055A930(int arg0);
int func_0055B130(int arg0);
int func_0055B2A0(int arg0);
int func_0055B650(int arg0);
int func_0055B890(int arg0);
int func_0055C710(int arg0);
int func_0055E250(int arg0);
int __cnet_SendReq_RoomProperty(int arg0);
int __cnet_SendReq_SetRoomProperty(int arg0);

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055A930(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x8c) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055B130(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x97) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055B2A0(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x95) & 0xFFFF;
    SetSendData32(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055B650(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x58) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055B890(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x85) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055C710(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x88) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055E250(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x5c) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int __cnet_SendReq_RoomProperty(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x9c) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int __cnet_SendReq_SetRoomProperty(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x9a) & 0xFFFF;
    SetSendData8(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}
