/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsg.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define pl_infoget_ctr D_0023C058
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;


void __cnet_Login_Return(void);


void _cnet_RecvFromLbs_RequestTelephoneNumber(void);

void _cnet_RecvFromLbs_RequestPersonalDataRegist(void);

void _cnet_RecvFromLbs_RequestBattleResult(void);

void __cnet_SendAns_BattleResult(void);


// src: MH1 0x005AAFC0
void _cnet_RecvFromLbs_AnswerPersonalRecordHeader(void) {
    u8 n;
    int r;
    int i;

    if (CNW(u8, 0xF58) != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            r = GetRecvData8(&n, recv_work);
            if (n > 2) {
                CNW(u8, 0x30CAC) = n;
                for (i = 0; i < n; i++) {
                    r = GetRecvData8(CNWP(0x30CAD) + i, r);
                }
            } else {
                CNW(u8, 0x30CAC) = 2;
            }
            CNW(s8, 0x30CAD) = 1;
            CNW(s8, 0x30CAE) = 0x11;
        }
        CNW(s8, 0xF5A) = 1;
    }
}


// src: MH1 0x005AB0C0
void _cnet_RecvFromLbs_AnswerPersonalRecordData(void) {
    u8 a;
    u8 b;
    int r;
    int i;
    u8 *p;

    if (CNW(u8, 0xF58) != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = CNWP(0x30CB8) + a * 0x3480 + b * 0x118;
            p[0] = a;
            p[1] = b;
            r = GetRecvData32(p + 0x28, GetRecvData32(p + 0x24, GetRecvData32(p + 0x20, GetRecvData32(p + 0x1C, GetRecvData32(p + 0x18, GetRecvData32(p + 0x14, GetRecvData8(p + 0xC, GetRecvData32(p + 8, GetRecvData32(p + 4, GetRecvData32(p + 0x10, r))))))))));
            if (a == 1) {
                if (CnetSys_w.rseq2 > 0x27) {
                    for (i = 0; i < 3; i++) {
                        r = GetRecvDataOption3(p + 0x91 + i * 0x11, 0x10, GetRecvDataOption3(p + 0x79 + i * 8, 8, GetRecvData8(p + 0x76 + i, GetRecvData8(p + 0x73 + i, r))));
                    }
                    for (i = 0; i < 3; i++) {
                        r = GetRecvDataOption3(p + 0xE2 + i * 0x11, 0x10, GetRecvDataOption3(p + 0xCA + i * 8, 8, GetRecvData8(p + 0xC7 + i, GetRecvData8(p + 0xC4 + i, r))));
                    }
                }
            }
        }
        CNW(u8, 0xF5A)++;
    }
}


// src: MH1 0x005AB310
void _cnet_RecvFromLbs_AnswerPersonalRecordVide(void) {
    u8 a;
    u8 b;
    int r;
    u8 *p;

    if (CNW(u8, 0xF58) != 0) {
        if (CnetSys_w.rcat == 2 && CnetSys_w.rres == 0) {
            r = GetRecvData8(&b, GetRecvData8(&a, recv_work));
            p = CNWP(0x30CB8) + a * 0x3480 + b * 0x118;
            GetRecvData8(p + 0x72, GetRecvData8(p + 0x71, GetRecvData8(p + 0x70, GetRecvData8(p + 0x6F, GetRecvData8(p + 0x6E, GetRecvData8(p + 0x6D, GetRecvDataString(p + 0x2C, r)))))));
        }
        CNW(u8, 0xF5A)++;
    }
}


void __cnet_SendSet_ConnectionPair(void);



// src: MH1 0x005AB4F0
void __cnet_SendSet_FirstData(void) {
    u8 *s0 = (u8 *)&CnetSys_w.firstdata;

    SetSendCommand(&send_work, GV(0x11, 0xF));
    SetSendData8(&send_work, s0[0]);
    SetSendData8(&send_work, s0[1]);
    SetSendData8(&send_work, s0[2]);
    SetSendStringData2(&send_work, s0 + 4, 0xA);
    SetSendData16(&send_work, *(u16 *)(s0 + 0x14));
    SetSendData16(&send_work, *(u16 *)(s0 + 0x16));
    SetSendData16(&send_work, *(u16 *)(s0 + 0x18));
    SetSendData16(&send_work, *(u16 *)(s0 + 0x1A));
    SetSendData16(&send_work, *(u16 *)(s0 + 0x1C));
    SetSendData16(&send_work, *(u16 *)(s0 + 0x1E));
    SetSendData16(&send_work, *(u16 *)(s0 + 0x20));
    SetSendData16(&send_work, *(u16 *)(s0 + 0x22));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


// src: MH1 0x005AB600
void __cnet_SendReq_UserID(void) {
    SetSendCommand(&send_work, GV(0x16, 0x14));
    SetSendStringData2(&send_work, CnetSys_w.login_users[3].id, 6);
    SetSendStringData2(&send_work, CnetSys_w.login_users[3].handle, strlen(CnetSys_w.login_users[3].handle) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


void __cnet_SendSet_LoginFinish(void);



void __cnet_SendSet_TelephoneNumber(void);



int __cnet_SendSet_MiniDataRegist(int arg0, int arg1);



extern char D_005F2E20[];
void __cnet_SendReq_EchoPacket(void);


int __cnet_Recv_UserIDandHandle(void);


// src: MH1 0x005AB8D0
int __cnet_Recv_UserID(void) {
    GetRecvDataOption3(CNWP(0x1576), 8, &recv_work);
    return 0;
}

void cnLBS_Send_ChatMessage(int a, int b);


void cnLBS_Get_ChatMessage(CNET_CHAT *d);



/* Outbreak's value: 0xDE (source: GV(0xE8, 0xFB)) */
// src: MH1 0x005AB960
void __cnet_SendSet_ChatMessage(int arg0, int arg1, int arg2) {
    SetSendCommand(&send_work, BY_GAME(0xDE, 0xE3));
    SetSendStringData2(&send_work, arg1, arg2);
    SetSendData8(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


void _cnet_RecvFromLbs_NoticeChatMessage(void);


void cnLBS_Send_ChatBinary(void);


void cnLBS_Get_ChatBinary(CNET_B308 *d);


void __cnet_SendSet_ChatBinary(int arg0, int arg1);


void _cnet_RecvFromLbs_NoticeChatBinary(void);


int cnLBS_Send_ChatMessageTU(int arg0, int arg1, int arg2, int arg3);

int __cnet_SendSet_ChatMessageTU(int arg0, int arg1, int arg2);

void _cnet_RecvFromLbs_AnswerChatMessageTU(void);


void _cnet_RecvFromLbs_NoticeChatMessageTU(void);


int cnLBS_Send_ChatBinaryTU(int arg0, int arg1, int arg2, int arg3);


/* Outbreak's value: 0xF0 (source: MH2V(GV(0xFB, 0x102), 0x126)) */
int __cnet_SendSet_ChatBinaryTU(int arg0, int arg1, int arg2);


void _cnet_RecvFromLbs_AnswerChatBinaryTU(void);

void _cnet_RecvFromLbs_NoticeChatBinaryTU(void);


void _cnet_RecvFromLbs_MatchStart(void);


int cnLBS_MatchEntry(int arg0, int arg1);

int __cnet_SendReq_MatchEntry(int arg0);

void _cnet_RecvFromLbs_MatchEntry(void);


/* Outbreak's value: 0x9C (source: MH2V(GV(0xA1, 0xBF), 0xDD)) */
// src: MH1 0x005AC090
int cnLBS_MatchStart(void) {
    SetSendCommand(&send_work, BY_GAME(0x9C, 0xA0));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return 0;
}


/* Outbreak's value: 0x634 (source: MH2V(GV(0x5D4, 0x704), 0xE84)) */
// src: MH1 0x005AC0D0
int cnLBS_Read_MatchInfomation(int cb) {
    if (CnetSys_w.burst[GV(7, 9)].state == 0) {
        memset(&CnetSys_w.matchinfo, 0, 0x634);
        __cnet_SendReq_MatchJoin();
        CnetSys_w.burst[GV(7, 9)].cb = (void *)cb;
        CnetSys_w.burst[GV(7, 9)].state = 1;
        CnetSys_w.burst[GV(7, 9)].x21 = 0;
        CnetSys_w.burst[GV(7, 9)].run = 0;
        return 0;
    }
    return -1;
}


// src: MH1 0x005AC150
void _cnet_RecvFromLbs_MatchJoin(void) {
    u8 v;
    R7 res;
    if (CnetSys_w.burst[GV(7, 9)].state != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                __cnet_Recv_Byte(&v);
                CNW(u8, 0x30310) = v;
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        __cnet_SendReq_MatchPlSide(0);
    }
}


// src: MH1 0x005AC1E0
void _cnet_RecvFromLbs_MatchPlSide(void) {
    u8 v;
    R7 res;

    if (CnetSys_w.burst[GV(7, 9)].state != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                __cnet_Recv_Byte(&v);
                if (v != 0) v -= 1;
                CNW(u8, 0x30311) = v;
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        pl_infoget_ctr = 1;
        __cnet_SendReq_MatchOpponentInfo(1);
    }
}

#if LBNET_G
#define CN_MATCH_BUSY CnetSys_w.burst[9].state
#else
#define CN_MATCH_BUSY CNW(u8, 0xF34)
#endif

void _cnet_RecvFromLbs_MatchOpponentInfo(void);

void _cnet_RecvFromLbs_MatchOpponentStatus(void);

void _cnet_RecvFromLbs_MatchBattleCode(void);

void _cnet_RecvFromLbs_MatchGameRule(void);


// src: MH1 0x005AC7B0
void _cnet_RecvFromLbs_MatchGameServerAddr(void) {
    CNET_RES res;

    if (CN_MATCH_BUSY != 0) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                res.val = 0;
                GetRecvDataString(CNWP(0x30308), GetRecvDataString(CNWP(0x30300), recv_work));
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        res.val = 0;
        __cnet_Return_MatchInformation(res);
    }
}

void __cnet_Return_MatchInformation(CNET_RES res);


/* Outbreak's value: 0x9E (source: MH2V(GV(0xA3, 0xC1), 0xDF)) */
// src: MH1 0x005AC8D0
int __cnet_SendReq_MatchJoin(void) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x9E, 0xA2)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}


/* Outbreak's value: 0xA0 (source: MH2V(GV(0xA5, 0xC3), 0xE1)) */
// src: MH1 0x005AC920
void __cnet_SendReq_MatchPlSide(int arg0) {
    SetSendCommand(&send_work, BY_GAME(0xA0, 0xA4));
    SetSendData8(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


/* Outbreak's value: 0xA4 (source: MH2V(GV(0xA9, 0xC7), 0xE5)) */
// src: MH1 0x005AC980
void __cnet_SendReq_MatchOpponentInfo(int arg0) {
    SetSendCommand(&send_work, BY_GAME(0xA4, 0xA8));
    SetSendData8(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

void __cnet_SendReq_MatchOpponentStatus(int arg0);

void __cnet_SendReq_MatchGameRule(void);

void __cnet_SendReq_MatchBattleCode(void);

void __cnet_SendReq_MatchMcsIpAddr(void);


int __cnet_SendReq_MatchRejection(void);



// src: MH1 0x005ACB50
int cnLBS_Get_MatchInfomation(CNET_W5D4 *d) {
    *d = CnetSys_w.matchinfo;
    return 0;
}


// src: MH1 0x005ACB90
void cnLBS_Get_GameServerAddress(u32 *addr, u16 *port) {
    int p;
    u32 v;
    u32 a, b, c;
    a = CnetSys_w.gsaddr[0];
    b = (CnetSys_w.gsaddr[1] << 8) & 0xFF00;
    a = a | b;
    c = (CnetSys_w.gsaddr[2] << 16) & 0xFF0000;
    c = c | a;
    v = (CnetSys_w.gsaddr[3] << 24) & 0xFF000000;
    v = v | c;
    *addr = v;
    p = (CnetSys_w.gsport[1] + (CnetSys_w.gsport[0] << 8)) & 0xFFFF;
    *port = (p << 8 & 0xFF00) | (p >> 8 & 0xFF);
}


void _cnet_RecvFromLbs_NoticePatchStart(void);



void __cnet_Recv_PatchStart(void);


void _cnet_RecvFromLbs_NoticePatchData(void);


void __cnet_Recv_PatchData(void);



void _cnet_RecvFromLbs_ReqestPatchLineCheck(void);



/* Outbreak's value: 0xBD (source: MH2V(GV(0xC2, 0xE0), 0xFE)) */
int __cnet_Send_PatchLineCheck(int arg0);


void _cnet_RecvFromLbs_NoticePatchFooter(void);


void _cnet_RecvFromLbs_RequestPatchFinish(void);


int cnLBS_Answer_PatchFinish(void);

int __cnet_Send_PatchFinish(void);


int cnLBS_Get_PatchInformation(u8 *p);



int __cnet_CheckCheckSum();


void _cnet_RecvFromLbs_RequestRegurationVersion(void);

void _cnet_RecvFromLbs_NoticeRegurationAddress(void);

void _cnet_RecvFromLbs_AnswerRegurationData(void);

void cnLBS_Send_RegurationAgree(void);

void _cnet_RecvFromLbs_AnswerRegurationAgree(void);


void cnLBS_Set_CallBackNoticeEvent(int idx, void (*fn)());



void _cnetEvent_JumpCallBack();



void _cnet_Return_CallBack();



void cnLBS_Init_LobbyBgProcess(void);



void cnLBS_Init_LobbyBgBurstProcess(void);



int __cnetSub_Set_BgProcess();



int __cnetSub_Return_BgProcess(CNET_RES res, int mode, int slot);



void __cnetSub_Run_BgProcess(void);



int __cnetSub_Get_RestBgWork(void);


int __cnet_RecvFromLbs(int cmd, int from, int cat, int x);
