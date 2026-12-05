/* NETWK.BIN: lobby server login, chat and match requests.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsg.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"

// src: MH1 0x005AB430
void __cnet_SendSet_ConnectionPair(void) {
    char sp10[0x10];

    SetSendCommand(&send_work, 0xD);
    mmbbc_encode(sp10, CnetSys_w.login.key, (((send_work.seq_h << 8) & 0xFFFF) + send_work.seq_l) & 0xFFFF);
    SetSendData16(&send_work, 0xA);
    SetSendStringData(&send_work, sp10, 0xA);
    SetSendEncodeStringData(&send_work, CnetSys_w.login.pass, strlen(CnetSys_w.login.pass) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

// src: MH1 0x005AB680
void __cnet_SendSet_LoginFinish(void) {
    SetSendCommand(&send_work, 0x1A);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

// src: MH1 0x005AB6C0
void __cnet_SendSet_TelephoneNumber(void) {
    SetSendCommand(&send_work, 0xF);
    SetSendStringData2(&send_work, CnetSys_w.login.tel, strlen(CnetSys_w.login.tel) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

// src: MH1 0x005AB720
int __cnet_SendSet_MiniDataRegist(int arg0, int arg1) {
    int cmd = SetSendCommand(&send_work, 0x21) & 0xFFFF;
    SetSendStringData2(&send_work, arg0, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

extern char D_005F2E20[];
// src: MH1 0x005AB7A0
void __cnet_SendReq_EchoPacket(void) {
    CnetSys_w.rcnt = 0;
    SetSendCommand(&send_work, 0xA);
    SetSendStringData2(&send_work, D_005F2E20 /* "0" */, 1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

void func_005604C0();
int memset();
int GetRecvData8();
int GetRecvDataOption3();
extern u8 D_0064CB1C[], D_0064CB18[];
extern u8 recv_work[];
typedef struct { u8 id[8]; u8 handle[0x14]; u8 data[0xF0]; } NetCharaRecv;

// src: MH2 NetLogin_ReadCharas
s32 __cnet_Recv_UserIDandHandle(void) {
    u8 n;
    s32 i;
    s32 p;
    u8 *c;

    memset(D_0064CB1C, 0, 0x430);
    p = GetRecvData8(&n, recv_work);
    if (n > 3) {
        n = 3;
    }
    D_0064CB18[0] = n;
    for (i = 0; i < n; i++) {
        c = (u8 *)&CnetSys_w + i * sizeof(NetCharaRecv);
        p = GetRecvDataOption3(c + 0x146C, 8, p);
        p = GetRecvDataOption3(c + 0x1474, 0x10, p);
        p = GetRecvDataOption3(c + 0x1488, 0xF0, p);
    }
    return 0;
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_005590C0(void) {
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A5070 (the same code as func_0055AB90, other symbols)
int func_0055FA80(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_SetRoomProperty(arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005AC690 (the code of MH1's _cnet_RecvFromLbs_MatchBattleCode; calls func_005604C0)
void func_00560130(void) {
    CNET_RES res;
    u8 *p;

    if (CnetSys_w.burst[7].state != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                GetRecvDataString(CNWP(0x30312), recv_work);
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        func_005604C0();
    }
}

void func_00560540();
// src: MH1 0x005AC720 (the code of MH1's _cnet_RecvFromLbs_MatchGameRule; calls func_00560540)
void func_005601C0(void) {
    CNET_RES res;
    u8 *p;

    if (CnetSys_w.burst[7].state != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                GetRecvDataString(CNWP(0x30323), recv_work);
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        func_00560540();
    }
}

// src: MH1 0x005ABD10
void _cnet_RecvFromLbs_AnswerChatMessageTU(void) {
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005ABF80
void _cnet_RecvFromLbs_MatchStart(void) {
    _cnetEvent_JumpCallBack(1, 0);
}

#if LBNET_G
#define CN_MATCH_BUSY CnetSys_w.burst[9].state
#else
#define CN_MATCH_BUSY CNW(u8, 0xF34)
#endif

void __cnet_Return_MatchInformation(CNET_RES res);

// src: MH1 0x005ACB00
int __cnet_SendReq_MatchRejection(void) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0xAD, 0xB1)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005ACC20
void _cnet_RecvFromLbs_NoticePatchStart(void) {
    if (CnetSys_w.burst[0].state != 0) {
        if (CnetSys_w.rcat == 16) {
            __cnet_Recv_PatchStart();
            CnetSys_w.patch_cnt = 0;
            CnetSys_w.x1004 = 0;
            CnetSys_w.patch_ptr = CNW(s32, 0x1054);
            return;
        }
        if (CnetSys_w.rcat == 2) {
            return;
        }
    }
}

// src: MH1 0x005ACCA0
void __cnet_Recv_PatchStart(void) {
    char b[0x18];

    memset(b, 0, 0x18);
    GetRecvData32(&CnetSys_w.patch_size, GetRecvData32(&CnetSys_w.patch_ver, GetRecvData16(&CnetSys_w.patch_x, GetRecvDataString(b, recv_work))));
    memset(&CnetSys_w.patch_b, 0, 8);
    memcpy(&CnetSys_w.patch_b, b, 4);
    memset(&CnetSys_w.patch_a, 0, 0x10);
    memcpy(&CnetSys_w.patch_a, b + 4, 0xA);
}

// src: MH1 0x005ACD90
void __cnet_Recv_PatchData(void) {
    u16 a;
    u16 b;

    GetRecvDataOption(CnetSys_w.patch_ptr, GetRecvData16(&a, GetRecvData16(&b, recv_work)), a);
    CnetSys_w.patch_ptr += a;
}

// src: MH1 0x005ACEB0
void _cnet_RecvFromLbs_RequestPatchFinish(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if (__cnet_CheckCheckSum(CNW(s32, 0x1054), CnetSys_w.patch_ver, CnetSys_w.patch_size) != 0) {
            res.val = 0;
            res.id = 3;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        res.val = -1;
        res.id = 9;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

// src: MH1 0x005ACFC0
int cnLBS_Get_PatchInformation(u8 *p) {
    memset(p, 0, 0x1C);
    strncpy(p + 4, CnetSys_w.patch_a, 0xA);
    strncpy(p + 0x14, CnetSys_w.patch_b, 4);
    *(int *)p = CnetSys_w.patch_ver;
    return 0;
}

int __cnet_CheckCheckSum();

void _cnetEvent_JumpCallBack();

// src: MH1 0x005AD1B0
void _cnet_Return_CallBack(arg)
int arg; {
    CNET_RES res;

    if (CnetSys_w.rcat == 0x10) {
        if (arg != 0) {
            _cnetEvent_JumpCallBack(arg, 0);
        }
        return;
    }
    if (CnetSys_w.rcat == 2) {
        if (CnetSys_w.rres == 0) {
            res.val = 0;
        } else {
            res.val = -1;
            __cnet_Recv_ServerMessage();
        }
        __cnetSub_Return_BgProcess(res, 1, 0);
    }
}

// src: MH1 0x005AD260
void cnLBS_Init_LobbyBgBurstProcess(void) {
    memset((u8 *)&CnetSys_w + 0xE18, 0, 0x1B0);
}

int __cnetSub_Set_BgProcess();

// src: MH1 0x005AD310
int __cnetSub_Return_BgProcess(CNET_RES res, int mode, int slot) {
    if (mode == 1) {
        for (slot = 0; slot < 0x80; slot++) {
            if (mode == 1 && CnetSys_w.rseq == CnetSys_w.bg[slot].cmd) {
                CnetSys_w.bg[slot].state = 0;
                CnetSys_w.bg[slot].x19 = 0;
                if (CnetSys_w.bg[slot].done != 0) {
                    CnetSys_w.bg[slot].done(res, &res);
                }
                return slot;
            }
        }
    } else if (mode == 2) {
        CnetSys_w.bg[slot].state = 0;
        CnetSys_w.bg[slot].x19 = 0;
        if (CnetSys_w.bg[slot].done != 0) {
            CnetSys_w.bg[slot].done(res, &res);
        }
        return slot;
    }
    return -1;
}

// src: MH1 0x005AD440
void __cnetSub_Run_BgProcess(void) {
    int i;

    for (i = 0; i < 0x80; i++) {
        if (CnetSys_w.bg[i].state == 2) {
            if (CnetSys_w.bg[i].cb != 0) {
                CnetSys_w.bg[i].cb(i);
            }
        }
    }
    for (i = 0; i < 12; i++) {
        if (CnetSys_w.burst[i].state == 1) {
            if (CnetSys_w.burst[i].run != 0) {
                CnetSys_w.burst[i].run(i);
            }
        }
    }
}
