/* NETWK.BIN: lobby server request senders, receive helpers and replies.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbse.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define __cnet_Login_Return __cnet_Recv_PatchData
#define __cnet_Recv_MemberSub func_0055EFB0
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"

/* Outbreak's value: 0x3E (source: 0x32), 0x43 (source: 0x46), 0x70 (source: GV(0x7B, 0x76)) */
// src: MH1 0x005A85D0
int __cnet_SendReq_PieceCount(kind)
int kind; {
    int cmd;

    switch (kind & 0xFFFF) {
    case 0:
        cmd = SetSendCommand(&send_work, BY_GAME(0x3E, 0x42)) & 0xFFFF;
        break;
    case 1:
        cmd = SetSendCommand(&send_work, BY_GAME(0x43, 0x47)) & 0xFFFF;
        break;
    case 2:
        cmd = SetSendCommand(&send_work, BY_GAME(0x70, 0x74)) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

/* Outbreak's value: 0x3B (source: 0x3C), 0x4F (source: GV(0x50, 0x51)), 0x8B (source: GV(0x90, 0x81)) */
// src: MH1 0x005A88F0
int __cnet_SendReq_PieceExplain(kind, arg1)
int kind;
int arg1; {
    int cmd;

    switch (kind & 0xFFFF) {
    case 0:
        cmd = SetSendCommand(&send_work, BY_GAME(0x3B, 0x3F)) & 0xFFFF;
        break;
    case 1:
        cmd = SetSendCommand(&send_work, BY_GAME(0x4F, 0x53)) & 0xFFFF;
        break;
    case 2:
        cmd = SetSendCommand(&send_work, BY_GAME(0x8B, 0x8F)) & 0xFFFF;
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
        cmd = SetSendCommand(&send_work, BY_GAME(0x2F, 0x33)) & 0xFFFF;
        break;
    case 1:
        cmd = SetSendCommand(&send_work, BY_GAME(0x41, 0x45)) & 0xFFFF;
        break;
    case 2:
        cmd = SetSendCommand(&send_work, BY_GAME(0x6E, 0x72)) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005A8FE0 (the same code as __cnet_Recv_PieceName, other symbols)
void func_00558980(void *a, void *b) {
    GetRecvDataString(b, GetRecvData8(a, recv_work));
}

/* Outbreak's value: 0x6E (source: 0x73) */
// src: MH1 0x005A8A90
int __cnet_SendReq_RoomEntry(int arg0, int arg1) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x6E, 0x72)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendStringData2(&send_work, arg1, strlen(arg1) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005A8FE0
void __cnet_Recv_PieceName(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

// src: MH1 0x005ADE10 (the same code as __cnet_Recv_WordWord, other symbols)
void func_0055E6A0(a0, a1)
void *a0;
void *a1; {
    GetRecvData16(a1, GetRecvData16(a0, recv_work));
}

// src: MH1 0x005A90B0
void __cnet_Recv_PieceStatus(void *a, void *b) {
    GetRecvData8(b, GetRecvData16(a, recv_work));
}

// src: MH1 0x005A90F0
void __cnet_Recv_PieceExplain(void *a, void *b) {
    GetRecvDataString(b, GetRecvData16(a, recv_work));
}

/* Outbreak's value: 0x52 (source: GV(0x53, 0x6A)) */
// src: MH1 0x005A9180
int __cnet_SendReq_RoomCreate(int arg0) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x52, 0x56)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005A93E0
void _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser(void) {
    if (CNW(s8, 0xFEC) == 0) {
        GetRecvData16(CNWP(0x302F4), GetRecvData16(CNWP(0x302F2), GetRecvData16(CNWP(0x302F0), &recv_work)));
    }
    _cnet_Return_CallBack(0x22);
}

// src: MH1 0x005A9460
void _cnet_RecvFromLbs_BothAnnexJoinUser(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_Word(CNWP(0x302FC));
    }
    _cnet_Return_CallBack(0x23);
}

void __cnet_Recv_MemberSub();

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

s32 __cnetSub_Set_BgProcess(s32, s32, s32);
s32 menu_build_entry_0xda_ret(void);
extern u8 D_0064F9EC[];
typedef struct { s16 unk0; u8 unk2[0x1A]; } NetBg1C;
extern NetBg1C D_0064B6DE[];

s32 func_0055ED40(s32 arg) {
    s32 slot = __cnetSub_Set_BgProcess(1, 0, arg);

    if (slot != -1) {
        memset(D_0064F9EC, 0, 0x440);
        D_0064B6DE[slot].unk0 = menu_build_entry_0xda_ret();
        return slot;
    }
    return -1;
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
        _cnet_Return_CallBack(0x28);
    }
}

/* Outbreak's value: 0x84 (source: 0x28) */
// src: MH1 0x005AA0F0
void cnLBS_Init_LoginLobbyServer(void) {
    *(int *)((u8 *)CNWP(8)) = 0;
    *(int *)((u8 *)CNWP(0)) = 0;
    memset(CNWP(0x18), 0, 0xE00);
    memset(CNWP(0xE18), 0, 0x1B0);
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

// src: MH1 0x005AA8D0
void _cnet_RecvFromLbs_NoticeLoginOk(void) {
    if (CNW(u8, 0xE38) != 0) {
        __cnet_Login_Return();
    }
}

extern s8 D_0064C69C[];
int GetRecvDataOption3();
int memcmp(const void *, const void *, int);
void _cnet_Return_CallBack();
/* A match's list of entry types: sets each of the four slots' type by the entry's name. */
void func_0055F360(void) {
    u8 name[8];
    u16 length;
    u8 count;
    u8 type;
    u8 *next;
    s32 i;
    s32 j;
    u8 *slot;

    if (D_0064C69C[0] == 0) {
        next = (u8 *)GetRecvData16(&length, recv_work);
        next = (u8 *)GetRecvData8(&count, next);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                memset(name, 0, 8);
                next = (u8 *)GetRecvDataOption3(name, 8, next);
                next = (u8 *)GetRecvData8(&type, next);
                for (j = 0; j < 4; j++) {
                    slot = (u8 *)&CnetSys_w + j * 0x110;
                    if (memcmp(name, slot + 0x3EFC, 8) == 0) {
                        slot[0x4008] = type;
                    }
                }
            }
        }
    }
    _cnet_Return_CallBack(0);
}
