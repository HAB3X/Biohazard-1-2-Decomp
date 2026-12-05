/* NETWK.BIN: File 1's lobby mail, user search and room rule requests and replies.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define __cnet_Recv_MemberSub func_0055EFB0
#define cnLBS_Get_LobbyName func_0055A310
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"

// src: MH1 0x005BBB70 (the code of _cnet_RecvFromLbs_BothRoomJoinInfo)
void func_0055ACF0(void) {
    u16 id;
    CNET_PIECE *p;

    if (CnetSys_w.rres == 0) {
        int r = GetRecvData16(&id, recv_work);
        p = &CnetSys_w.room[id - 1];
        GetRecvData16(&p->ri[4], GetRecvData16(&p->ri[2], GetRecvData16(&p->ri[3], GetRecvData16(&p->ri[1], GetRecvData16(&p->ri[0], r)))));
        p->flags |= 0x20;
    }
    _cnet_Return_CallBack(0x1D);
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0055EA00(void) {
    _cnet_Return_CallBack(0);
}

/* Outbreak's value: 0xA2 (source: GV(0xF5, 0x11E)) */
// src: MH1 0x005A2EA0 (the code of MH1's cnLBS_AnswerAdminMessage; sends 0x6914 GAMEDIFF (query))
void func_005604C0(void) {
    SetSendCommand(&send_work, BY_GAME(0xA2, 0xA6));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Outbreak's value: 0x6C (source: GV(0xB2, 0xD0)) */
// src: MH1 0x005A3470 (the code of MH1's __cnet_SendReq_PersonalDataChange; sends 0x660C UNKN660C (query))
int func_0055E9B0(void) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x6C, 0x70)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

int cnLBS_Get_LobbyName();

/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055AC80(int arg0) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x88, 0x8C)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x440 (source: GV(0x300, 0x3C0)) */
// src: MH1 0x005A6190 (the code of MH1's __cnet_Recv_RoomMember)
void func_0055BB50(void) {
    memset(CnetSys_w.room_member, 0, 0x440);
    __cnet_Recv_MemberSub(&CnetSys_w.n_room_member, CnetSys_w.room_member);
}
