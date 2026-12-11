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

typedef struct NetSlotSm {
    void *unk0;
    void (*done)(CNET_RES, CNET_RES *, struct NetSlotSm *);           /* 0x04 completion callback */
    u8 unk8[0x18];
    u8 active;                  /* 0x20 */
    u8 state;                   /* 0x21 */
    u8 result;                  /* 0x22 1 ok, 2 failed */
} NetSlotSm;
extern NetSlotSm D_0064C5A0;
extern s8 D_0064CA2A[], D_0064CA6B[];
extern u8 D_00654905[], D_00654906[];
int func_0055AEE0();
int func_0055E820();
int func_0055E8A0();
int func_0055E920();

/* Steps the room-name set request: send the name, notify the members, wait for the reply, then report. */
void func_0055DB40(void);
#ifdef NON_MATCHING   /* 3 words at the start: the original loads the table address into a2 first and leaves a nop in the branch delay slot; ours folds the first load into lui at and fills the slot */
void func_0055DB40(void) {
    CNET_RES res;
    s32 i;
    NetSlotSm *p = &D_0064C5A0;
    void (*cb)(CNET_RES, CNET_RES *, NetSlotSm *);

    if (p->active != 0) switch (p->state) {
    case 0:
        p->state = 2;
        p->result = 0;
        func_0055E820(D_0064CA2A);
        if (D_0064CA6B[0] != 0 && D_00654905[0] == 1) {
            func_0055E8A0(D_0064CA6B);
        }
        break;
    case 2:
        p->state = 4;
        for (i = 0; i < D_00654906[0]; i++) {
            if (CnetSys_w.ruletbl.e[i].perm == 1) {
                func_0055E920(i & 0xFF, CnetSys_w.unk_0x137A[0x4A + i]);
            }
        }
        break;
    case 1:
    case 3:
        break;
    case 4:
        p->state++;
        func_0055AEE0(_cnet_CallBack_Result_RoomSetFinish);
        break;
    case 5:
        if (p->result == 1) {
            res.val = 0;
            p->active = 0;
            p->state = 0;
            cb = p->done;
            cb(res, &res, p);
        } else if (p->result == 2) {
            res.val = -1;
            p->active = 0;
            p->state = 0;
            cb = p->done;
            cb(res, &res, p);
        }
        break;
    }
}
#endif
