/* NETWK.BIN: lobby server client requests (plazas, lobbies, rooms).
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define __cnet_Recv_RoomMember func_0055EED0
#define cnLBS_Get_LobbyName func_0055A980
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"

void __cnet_Recv_RoomMember(void);

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0055EC10(void) {
    _cnet_Return_CallBack(0);
}

int func_0055ECB0(void);

// src: MH1 0x005AD7E0 (the same code as cnLBS_LogoutLobbyServer, other symbols)
int func_0055EC20(int arg0) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055ECB0();
        return slot;
    }
    return -1;
}

/* Outbreak's value: 0xA9 (source: GV(0xF5, 0x11E)) */
// src: MH1 0x005A2EA0 (the code of MH1's cnLBS_AnswerAdminMessage; sends 0x6915 GAMESESSION (query))
void func_00560500(void) {
    SetSendCommand(&send_work, BY_GAME(0xA9, 0xAD));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Outbreak's value: 0xD5 (source: GV(0xB2, 0xD0)) */
// src: MH1 0x005A3470 (the code of MH1's __cnet_SendReq_PersonalDataChange; sends 0x6211 LEAVEAGL (query))
int LobbyPkt_CurrentPlace(void) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0xD5, 0xDA)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

int cnLBS_Get_LobbyName();

/* Outbreak's value: 0x93 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055B130(int arg0) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x93, 0x97)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x440 (source: GV(0x300, 0x3C0)) */
