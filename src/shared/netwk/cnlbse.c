/* NETWK.BIN: lobby server notices and member replies.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbse.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void _cnet_RecvFromLbs_AnswerMiniDataRegist(void) {
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A83A0
void _cnet_CallBack_Result_RoomSetFinish(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[6].res = 1;
        return;
    }
    CnetSys_w.burst[6].res = 2;
}

// src: MH1 0x005A8FC0
void __cnet_Recv_GameJoin(void) {
}

// src: MH1 0x005A8FD0
void __cnet_Recv_NumOfPiece(u16 *d) {
    GetRecvData16(d, recv_work);
}

void func_0055EED0();
/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0055EB40(void) {
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A94A0 (the code of MH1's _cnet_RecvFromLbs_AnswerAnnexMember; calls func_0055EED0)
void func_0055EE90(void) {
    if (CNW(s8, 0xFEC) == 0) {
        func_0055EED0();
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A9530
void _cnet_RecvFromLbs_NoticeAnnexCommer(void) {
    _sub_InOutRoomMember(4);
}

void func_0055EF70();
// src: MH1 0x005A96C0 (the code of MH1's _cnet_RecvFromLbs_AnswerLobbyMember; calls func_0055EF70)
void func_0055EF30(void) {
    if (CNW(s8, 0xFEC) == 0) {
        func_0055EF70();
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A9860
void _cnet_RecvFromLbs_NoticeLobbyLeaver(void) {
    _sub_InOutRoomMember(1);
}

// src: MH1 0x005A9870
void _cnet_RecvFromLbs_NoticeLobbyCommer(void) {
    _sub_InOutRoomMember(0);
}

// src: MH1 0x005A9E70
int cnLBS_Read_TimingValue(int arg0) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_TimingValue();
        return slot;
    }
    return -1;
}

// src: MH1 0x005A9F50
int __cnet_SendReq_TimingValue(void) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0xD3, 0xD8)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005AA590
void _cnet_RecvFromLbs_RequestConnectionPair(void) {
    GetRecvData16(CNWP(0xFEE), &recv_work);
    __cnet_SendSet_ConnectionPair();
}

// src: MH1 0x005AA5C0
void _cnet_RecvFromLbs_RequestFirstData(void) {
    if (CNW(u8, 0x1034) != 0) {
        __cnet_SendReq_EchoPacket();
        return;
    }
    __cnet_SendSet_FirstData();
}

// src: MH1 0x005AA790
int cnLBS_Send_UserMiniData(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_MiniDataRegist(arg0, arg1);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A5070 (the same code as func_0055AB90, other symbols)
int func_0055F0E0(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomProperty(arg0);
        return slot;
    }
    return -1;
}
