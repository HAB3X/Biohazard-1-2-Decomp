/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsg.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

void __cnet_Login_Return(void);

void _cnet_RecvFromLbs_RequestTelephoneNumber(void);

void _cnet_RecvFromLbs_RequestPersonalDataRegist(void);

void _cnet_RecvFromLbs_RequestBattleResult(void);

void __cnet_SendAns_BattleResult(void);

void _cnet_RecvFromLbs_AnswerPersonalRecordHeader(void);

void _cnet_RecvFromLbs_AnswerPersonalRecordData(void);

void _cnet_RecvFromLbs_AnswerPersonalRecordVide(void);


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

void __cnet_SendSet_FirstData(void);

void __cnet_SendReq_UserID(void);


// src: MH1 0x005AB680
void __cnet_SendSet_LoginFinish(void) {
    SetSendCommand(&send_work, GV(0x1A, 0x18));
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
    int cmd = SetSendCommand(&send_work, GV(0x21, 0x1D)) & 0xFFFF;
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

int __cnet_Recv_UserIDandHandle(void);

int __cnet_Recv_UserID(void);

void cnLBS_Send_ChatMessage(int a, int b);

void cnLBS_Get_ChatMessage(CNET_CHAT *d);

void __cnet_SendSet_ChatMessage(int arg0, int arg1, int arg2);

void _cnet_RecvFromLbs_NoticeChatMessage(void);

void cnLBS_Send_ChatBinary(void);

void cnLBS_Get_ChatBinary(CNET_B308 *d);

void __cnet_SendSet_ChatBinary(int arg0, int arg1);

void _cnet_RecvFromLbs_NoticeChatBinary(void);

int cnLBS_Send_ChatMessageTU(int arg0, int arg1, int arg2, int arg3);

int __cnet_SendSet_ChatMessageTU(int arg0, int arg1, int arg2);

void func_005604C0();
// src: MH1 0x005AC690 (the code of MH1's _cnet_RecvFromLbs_MatchBattleCode; calls func_005604C0)
void func_00560130(void) {
    CNET_RES res;
    u8 *p;

    if (CnetSys_w.burst[GV(7, 9)].state != 0 && CnetSys_w.rcat != 0x10) {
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

    if (CnetSys_w.burst[GV(7, 9)].state != 0 && CnetSys_w.rcat != 0x10) {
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

void _cnet_RecvFromLbs_NoticeChatMessageTU(void);

int cnLBS_Send_ChatBinaryTU(int arg0, int arg1, int arg2, int arg3);

int __cnet_SendSet_ChatBinaryTU(int arg0, int arg1, int arg2);

void _cnet_RecvFromLbs_AnswerChatBinaryTU(void);

void _cnet_RecvFromLbs_NoticeChatBinaryTU(void);


// src: MH1 0x005ABF80
void _cnet_RecvFromLbs_MatchStart(void) {
    _cnetEvent_JumpCallBack(1, 0);
}

int cnLBS_MatchEntry(int arg0, int arg1);

int __cnet_SendReq_MatchEntry(int arg0);

void _cnet_RecvFromLbs_MatchEntry(void);

int cnLBS_MatchStart(void);

int cnLBS_Read_MatchInfomation(int cb);

void _cnet_RecvFromLbs_MatchJoin(void);

void _cnet_RecvFromLbs_MatchPlSide(void);

#if LBNET_G
#define CN_MATCH_BUSY CnetSys_w.burst[9].state
#else
#define CN_MATCH_BUSY CNW(u8, 0xF34)
#endif

void _cnet_RecvFromLbs_MatchOpponentInfo(void);

void _cnet_RecvFromLbs_MatchOpponentStatus(void);

void _cnet_RecvFromLbs_MatchBattleCode(void);

void _cnet_RecvFromLbs_MatchGameRule(void);

void _cnet_RecvFromLbs_MatchGameServerAddr(void);

void __cnet_Return_MatchInformation(CNET_RES res);

int __cnet_SendReq_MatchJoin(void);

void __cnet_SendReq_MatchPlSide(int arg0);

void __cnet_SendReq_MatchOpponentInfo(int arg0);

void __cnet_SendReq_MatchOpponentStatus(int arg0);

void __cnet_SendReq_MatchGameRule(void);

void __cnet_SendReq_MatchBattleCode(void);

void __cnet_SendReq_MatchMcsIpAddr(void);


// src: MH1 0x005ACB00
int __cnet_SendReq_MatchRejection(void) {
    int cmd = SetSendCommand(&send_work, MH2V(GV(0xAD, 0xCB), 0xE9)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

int cnLBS_Get_MatchInfomation(CNET_W5D4 *d);

void cnLBS_Get_GameServerAddress(u32 *addr, u16 *port);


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

void _cnet_RecvFromLbs_NoticePatchData(void);


// src: MH1 0x005ACD90
void __cnet_Recv_PatchData(void) {
    u16 a;
    u16 b;

    GetRecvDataOption(CnetSys_w.patch_ptr, GetRecvData16(&a, GetRecvData16(&b, recv_work)), a);
    CnetSys_w.patch_ptr += a;
}

void _cnet_RecvFromLbs_ReqestPatchLineCheck(void);

int __cnet_Send_PatchLineCheck(int arg0);

void _cnet_RecvFromLbs_NoticePatchFooter(void);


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

int cnLBS_Answer_PatchFinish(void);

int __cnet_Send_PatchFinish(void);


// src: MH1 0x005ACFC0
int cnLBS_Get_PatchInformation(u8 *p) {
    memset(p, 0, 0x1C);
    strncpy(p + 4, CnetSys_w.patch_a, 0xA);
    strncpy(p + 0x14, CnetSys_w.patch_b, 4);
    *(int *)p = CnetSys_w.patch_ver;
    return 0;
}

int __cnet_CheckCheckSum();

void _cnet_RecvFromLbs_RequestRegurationVersion(void);

void _cnet_RecvFromLbs_NoticeRegurationAddress(void);

void _cnet_RecvFromLbs_AnswerRegurationData(void);

void cnLBS_Send_RegurationAgree(void);

void _cnet_RecvFromLbs_AnswerRegurationAgree(void);

void cnLBS_Set_CallBackNoticeEvent(int idx, void (*fn)());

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

void cnLBS_Init_LobbyBgProcess(void);


// src: MH1 0x005AD260
void cnLBS_Init_LobbyBgBurstProcess(void) {
    memset((u8 *)&CnetSys_w + 0xE18, 0, MH2V(GV(0x1B0, 0x258), 0x280));
}

int __cnetSub_Set_BgProcess();


// src: MH1 0x005AD310
int __cnetSub_Return_BgProcess(CNET_RES res, int mode, int slot) {
    if (mode == 1) {
        for (slot = 0; slot < 0x80; slot++) {
            if (mode == 1 && CnetSys_w.rseq == CnetSys_w.bg[slot].cmd) {
                CnetSys_w.bg[slot].state = 0;
                CnetSys_w.bg[slot].x19 = 0;
                if (CnetSys_w.bg[slot].done != 0) CnetSys_w.bg[slot].done(res, &res);
                return slot;
            }
        }
    } else if (mode == 2) {
        CnetSys_w.bg[slot].state = 0;
        CnetSys_w.bg[slot].x19 = 0;
        if (CnetSys_w.bg[slot].done != 0) CnetSys_w.bg[slot].done(res, &res);
        return slot;
    }
    return -1;
}


// src: MH1 0x005AD440
void __cnetSub_Run_BgProcess(void) {
    int i;

    for (i = 0; i < 0x80; i++) {
        if (CnetSys_w.bg[i].state == 2) {
            if (CnetSys_w.bg[i].cb != 0) CnetSys_w.bg[i].cb(i);
        }
    }
    for (i = 0; i < MH2V(GV(12, 15), 0x10); i++) {
        if (CnetSys_w.burst[i].state == 1) {
            if (CnetSys_w.burst[i].run != 0) CnetSys_w.burst[i].run(i);
        }
    }
}

int __cnetSub_Get_RestBgWork(void);

int __cnet_RecvFromLbs(int cmd, int from, int cat, int x);
