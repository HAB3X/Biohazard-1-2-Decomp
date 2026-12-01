/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbse.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define __cnet_Login_Return __cnet_Recv_PatchData
#define __cnet_Recv_MemberSub func_0055EFB0
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

void _cnet_CallBack_Result_RoomSetFinish(CNET_RES res);

void __cnet_bgProg_RoomSetRule(void);


/* Outbreak's value: 0x3E (source: 0x32), 0x43 (source: 0x46), 0x70 (source: GV(0x7B, 0x76)) */
// src: MH1 0x005A85D0
int __cnet_SendReq_PieceCount(kind)
int kind; {
    int cmd;

    switch (kind & 0xFFFF) {
    case 0:
        cmd = SetSendCommand(&send_work, 0x3E) & 0xFFFF;
        break;
    case 1:
        cmd = SetSendCommand(&send_work, 0x43) & 0xFFFF;
        break;
    case 2:
        cmd = SetSendCommand(&send_work, 0x70) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

int __cnet_SendReq_PieceName();

int __cnet_SendReq_PieceJoinUser();

int __cnet_SendReq_PieceStatus();


/* Outbreak's value: 0x3B (source: 0x3C), 0x4F (source: GV(0x50, 0x51)), 0x8B (source: GV(0x90, 0x81)) */
// src: MH1 0x005A88F0
int __cnet_SendReq_PieceExplain(kind, arg1)
int kind;
int arg1; {
    int cmd;

    switch (kind & 0xFFFF) {
    case 0:
        cmd = SetSendCommand(&send_work, 0x3B) & 0xFFFF;
        break;
    case 1:
        cmd = SetSendCommand(&send_work, 0x4F) & 0xFFFF;
        break;
    case 2:
        cmd = SetSendCommand(&send_work, 0x8B) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}


/* Outbreak's value: 0x2F (source: 0x30), 0x41 (source: 0x42), 0x6E (source: GV(0x73, 0x71)) */
// src: MH1 0x005A89C0
int __cnet_SendReq_PieceEntry(kind, arg1)
int kind;
int arg1; {
    int cmd;

    switch (kind & 0xFFFF) {
    case 0:
        cmd = SetSendCommand(&send_work, 0x2F) & 0xFFFF;
        break;
    case 1:
        cmd = SetSendCommand(&send_work, 0x41) & 0xFFFF;
        break;
    case 2:
        cmd = SetSendCommand(&send_work, 0x6E) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}


/* Outbreak's value: 0x6E (source: 0x73) */
// src: MH1 0x005A8A90
int __cnet_SendReq_RoomEntry(int arg0, int arg1) {
    int cmd = SetSendCommand(&send_work, 0x6E) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendStringData2(&send_work, arg1, strlen(arg1) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

int __cnet_SendReq_PieceExit();

int __cnet_SendReq_NumOfRule(int arg0);

int __cnet_SendReq_RuleListHeadWord(int arg0, int arg1);

int __cnet_SendReq_RuleNumOfChoice(int arg0, int arg1);

int __cnet_SendReq_RuleListNow(int arg0, int arg1);

int __cnet_SendReq_RuleListPermission(int arg0, int arg1);

int __cnet_SendReq_RuleListName(int arg0, int arg1, int arg2);

int __cnet_SendReq_RuleControl(int arg0, int arg1, int arg2);


void __cnet_Recv_GameJoin(void);


void __cnet_Recv_NumOfPiece(u16 *d);


// src: MH1 0x005A8FE0
void __cnet_Recv_PieceName(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

void __cnet_Recv_PieceJoinUser(void *a, void *b);

void __cnet_Recv_PieceJoinUserMH(void *a, void *b, void *c);


// src: MH1 0x005A90B0
void __cnet_Recv_PieceStatus(void *a, void *b) {
    GetRecvData8(b, GetRecvData16(a, recv_work));
}


// src: MH1 0x005A90F0
void __cnet_Recv_PieceExplain(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}


void __cnet_Recv_RuleControl(void *a, void *b, void *c);



/* Outbreak's value: 0x52 (source: GV(0x53, 0x6A)) */
// src: MH1 0x005A9180
int __cnet_SendReq_RoomCreate(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x52) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

int __cnet_SendReq_RoomSetName(int arg0);

int __cnet_SendReq_RoomSetPassword(int arg0);

int __cnet_SendReq_RoomSetRule(int arg0, int arg1);

int __cnet_SendReq_RoomSetFinish(void);

void _cnet_RecvFromLbs_AnswerLobbyMatchEntry(void);


// src: MH1 0x005A93E0
void _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser(void) {
    if (CNW(s8, 0xFEC) == 0) {
        GetRecvData16(CNWP(0x302F4), GetRecvData16(CNWP(0x302F2), GetRecvData16(CNWP(0x302F0), &recv_work)));
    }
    _cnet_Return_CallBack(MH2V(GV(0x22, 0x1C), 0x1C));
}

void _cnet_RecvFromLbs_AnswerAnnexEntry(void);

void _cnet_RecvFromLbs_AnswerAnnexExit(void);


// src: MH1 0x005A9460
void _cnet_RecvFromLbs_BothAnnexJoinUser(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_Word(CNWP(0x302FC));
    }
    _cnet_Return_CallBack(0x23);
}

void _cnet_RecvFromLbs_AnswerAnnexMember(void);

void __cnet_Recv_AnnexMember(void);


void _cnet_RecvFromLbs_NoticeAnnexLeaver(void);



void _cnet_RecvFromLbs_NoticeAnnexCommer(void);


int cnLBS_Read_LobbyMemberList();

int cnLBS_Get_LobbyMemberList();

int __cnet_SendReq_LobbyMemberList(int arg0);

void _cnet_RecvFromLbs_AnswerLobbyMember(void);

void __cnet_Recv_LobbyMember(void);


void __cnet_Recv_MemberSub();



void _cnet_RecvFromLbs_NoticeLobbyLeaver(void);


void _cnet_RecvFromLbs_NoticeLobbyCommer(void);

int cnLBS_Read_MatchEntryJoinUser(int arg0, int arg1);


// src: MH1 0x005A9900
int cnLBS_Get_MatchEntryJoinUser(idx, a, b)
int idx;
u16 *a;
u16 *b; {
    if (idx != 0) {
        *a = CnetSys_w.room[(u16)idx - 1].ma;
        *b = CnetSys_w.room[(u16)idx - 1].mb;
    }
    return 0;
}


// src: MH1 0x005A9940
void _cnet_RecvFromLbs_AnswerMatchEntryUser(void) {
    u16 id;

    if (CnetSys_w.rres == 0) {
        GetRecvData16(&CnetSys_w.room[id - 1].mb, GetRecvData16(&CnetSys_w.room[id - 1].ma, GetRecvData16(&id, recv_work), id));
        CnetSys_w.room[id - 1].flags |= 0x40;
        CnetSys_w.last_id = id;
    }
    _cnet_Return_CallBack(0x21);
}


// src: MH1 0x005A9A00
void _cnet_RecvFromLbs_NoticeMatchEntryUser(void) {
    int id;
    u8 *s0;

    if (CnetSys_w.rres == 0) {
        id = CNW(u8, 0x4060);
        s0 = (u8 *)&CnetSys_w + ((id - 1) * 0x164);
        GetRecvData16(s0 + CNO(0x61DE), GetRecvData16(s0 + CNO(0x61DC), recv_work));
        CnetSys_w.last_id = id;
    }
    _cnet_Return_CallBack(0x21);
}

int __cnet_SendReq_MatchEntryUser(int arg0);

void _cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList(void);


// src: MH1 0x005A9C00
void _cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList(void) {
    u16 id;
    int p;
    u8 *s0;

    if (CnetSys_w.rres == 0) {
        memset(CnetSys_w.extra_member, 0, CNET_MEMBER_SIZE);
        p = GetRecvData16(&id, recv_work);
        if (id == CNW(u8, 0x4060)) {
            s0 = CnetSys_w.room_member;
            CnetSys_w.n_room_member = 1;
            GetRecvData8(s0 + CNET_USER_SIZE, GetRecvDataOption3(s0, 8, p));
            goto cb;
        }
    } else {
cb:
        _cnet_Return_CallBack(MH2V(GV(0x28, 0x27), 0x27));
    }
}

int __cnet_SendReq_RoomSetExplain(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerRoomSetExplain(void);

int cnLBS_Read_RoomExplainPermission(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerRoomExplainPermission(void);

int __cnet_SendReq_RoomExplainPermission(int arg0);

int cnLBS_Read_TimingValue(int arg0);

int cnLBS_Get_TimingValue(int *arg0);

void _cnet_RecvFromLbs_BothTimingValue(void);


int __cnet_SendReq_TimingValue(void);


int cnLBS_Read_CurrentPlace(int arg0);

int cnLBS_Get_CurrentPlace(s16 *d);

void _cnet_RecvFromLbs_AnswerCurrentPlace(void);

int __cnet_SendReq_CurrentPlace(void);


/* Outbreak's value: 0x84 (source: 0x28) */
// src: MH1 0x005AA0F0
void cnLBS_Init_LoginLobbyServer(void) {
    *(int *)((u8 *)CNWP(8)) = 0;
    *(int *)((u8 *)CNWP(0)) = 0;
    memset(CNWP(0x18), 0, 0xE00);
    memset(CNWP(0xE18), 0, MH2V(GV(0x1B0, 0x258), 0x280));
    memset(CNWP(0x4058), 0, 0xA);
    memset(CNWP(0x1436), 0, 0x84);
}


/* Outbreak's value: 0x10C (source: 0x5C), 0x430 (source: 0x170) */
// src: MH1 0x005AA170
int cnLBS_LoginLobbyServer(CNET_LOGIN cfg, int cb) {
    if (CnetSys_w.burst[0].state == 0) {
        CnetSys_w.login = cfg;
        CnetSys_w.x14 = 0;
        CnetSys_w.active = 1;
        CnetSys_w.echo_n = 0;
        CnetSys_w.echo_sum = 0;
        memset(&CnetSys_w.acct, 0, 0x10C);
        memset(CnetSys_w.login_users, 0, 0x430);
        CnetSys_w.xff0 = 0;
        CnetSys_w.xff4 = 0x1000;
        CnetSys_w.xff8 = CnetSys_w.loginbuf.b;
        memset(&CnetSys_w.warnmsg, 0, 0x1004);
        memset(&CnetSys_w.loginbuf, 0, 0x2000);
        CnetSys_w.burst[0].cb = (void *)cb;
        CnetSys_w.burst[0].state = 1;
        CnetSys_w.burst[0].x21 = 0;
        CnetSys_w.burst[0].run = 0;
        return 0;
    }
    return -1;
}


// src: MH1 0x005AA2D0
int cnLBS_Set_LoginFirstData(CNET_FIRSTDATA *src) {
    CnetSys_w.firstdata = *src;
    return 0;
}


extern char D_005F2E18[];
/* Outbreak's value: 0xF0 (source: 0x40), 0x10C (source: 0x5C) */
// src: MH1 0x005AA310
int cnLBS_Send_LoginUserAccount(id, handle, mini)
char *id;
char *handle;
void *mini; {
    int n;

    memset(&CnetSys_w.acct, 0, 0x10C);
    strncpy(&CnetSys_w.acct.b[8], handle, strlen(handle));
    memcpy(&CnetSys_w.acct.b[0x1C], mini, 0xF0);
    if (id == 0) {
        strncpy(CnetSys_w.login_users[3].id, D_005F2E18 /* "******" */, 6);
        memset(&CnetSys_w.acct, 0, 8);
    } else {
        strncpy(CnetSys_w.login_users[3].id, id, 6);
        strncpy(&CnetSys_w.acct, id, 6);
    }
    n = strlen(handle);
    strncpy(CnetSys_w.login_users[3].handle, handle, n);
    CnetSys_w.login_users[3].handle[n] = 0;
    __cnet_SendReq_UserID();
    return 0;
}


// src: MH1 0x005AA430
u8 cnetGet_Login_NoOfUserAccount(void) {
    return CNW(u8, 0x145E);
}

int cnetGet_Login_UserID();

int cnetGet_Login_UserHandle();

int cnetGet_Login_UserMiniData();


// src: MH1 0x005AA530
int cnetGet_Login_DecideUserID(char *d) {
    strcpy(d, CNWP(0x1576));
    return 0;
}


// src: MH1 0x005AA560
int cnetGet_Login_DecideUserHandle(char *d) {
    strcpy(d, CNWP(0x157E));
    return 0;
}


void _cnet_RecvFromLbs_RequestConnectionPair(void);



void _cnet_RecvFromLbs_RequestFirstData(void);



// src: MH1 0x005AA600
void _cnet_RecvFromLbs_AnswerEchoPacket(void) {
    int t = (CnetSys_w.rcnt * 0x10) & 0xFFFF;

    CnetSys_w.echo_sum += t;
    CnetSys_w.echo_n++;
    if (CnetSys_w.echo_n < 4) {
        __cnet_SendReq_EchoPacket(t);
        return;
    }
    CnetSys_w.firstdata.h[14] = (u32)CnetSys_w.echo_sum >> 2;
    __cnet_SendSet_FirstData(t);
}


void _cnet_RecvFromLbs_NoticeUserId(void);



// src: MH1 0x005AA6E0
void _cnet_RecvFromLbs_AnswerUserId(void) {
    CNET_RES res;

    if (CnetSys_w.burst[0].state != 0) {
        if (CnetSys_w.rres == 0) {
            __cnet_Recv_UserID();
            cnetGet_Login_DecideUserID(CnetSys_w.decide_id);
            cnetGet_Login_DecideUserHandle(CnetSys_w.decide_handle);
            res.val = 0;
            res.id = 2;
            CnetSys_w.burst[0].cb(res, &res);
            return;
        }
        __cnet_Recv_ServerMessage();
        res.val = -1;
        res.id = 7;
        CnetSys_w.burst[0].cb(res, &res);
    }
}

int cnLBS_Send_UserMiniData(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerMiniDataRegist(void);

int cnLBS_Get_NoticeUserMiniData(CNET_B5C *d);

void _cnet_RecvFromLbs_NoticeMiniData(void);


// src: MH1 0x005AA8D0
void _cnet_RecvFromLbs_NoticeLoginOk(void) {
    if (CNW(u8, 0xE38) != 0) {
        __cnet_Login_Return();
    }
}
