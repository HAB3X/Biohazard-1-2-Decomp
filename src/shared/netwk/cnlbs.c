/* NETWK.BIN: the lobby server client's requests, replies and getters for users, plazas, lobbies and rooms.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define SetSendData32 SetSendData8
#define __cnet_SetEntryFloorInfo __cnet_ClearEntryFloorInfo
#include "common.h"
#include "mh1/lbnet_proto.h"
#include "netwk_browser.h"
#include "netwk_front.h"
#include "netwk_ver.h"

/* Copies a login user's id. */
int copy_indexed_room_first_identity_string(int i, char *d) {
    strcpy(d, CnetSys_w.login_users[(u8)i].id);
    return 0;
}

/* Copies a login user's handle name. */
int copy_indexed_room_second_identity_string(int i, char *d) {
    strcpy(d, CnetSys_w.login_users[(u8)i].handle);
    return 0;
}

/* Copies a login user's mini data. */
int copy_indexed_room_f0_byte_payload(int i, char *d) {
    memcpy(d, CnetSys_w.login_users[(u8)i].mini, 0xF0);
    return 0;
}

/* Copies the fourth login user's mini data. */
int copy_current_transport_f0_byte_payload(void *d) {
    memcpy(d, CnetSys_w.login_users[3].mini, 0xF0);
    return 0;
}

s32 func_005BB620(s32 sock, u8 *header, u8 *data, s32 size);
void Lobby_HandleMessage(void);
void __cnetSub_Run_BgProcess(void);
/* One frame of the lobby connection: takes up to four packets from the socket and runs the requests; 1 when
 * a packet came in. */
s32 func_00558210(s32 sock) {
    s32 i;
    s32 got;

    if (CnetSys_w.active == 0) {
        return 0;
    }
    CnetSys_w.sock = sock;
    got = 0;
    i = 0;
    CnetSys_w.rcnt++;
    for (i = 0; i < 4; i++) {
        CnetSys_w.rlen = func_005BB620(CnetSys_w.sock, recv_header, recv_work, 0x600);
        switch (CnetSys_w.rlen) {
        default:
            got = 1;
            Lobby_HandleMessage();
            break;
        case 0:
        case -1:
            break;
        }
    }
    __cnetSub_Run_BgProcess();
    return got;
}

/* Copies the server's last message. */
int cnLBS_Get_ServerMessage(char *d) {
    strcpy(d, CnetSys_w.srvmsg);
    return 0;
}

// src: MH1 0x005A3400 (the code of MH1's cnLBS_RequestPersonalDataChange; calls __cnet_SendReq_MatchRejection)
int func_00559000(int arg0) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_MatchRejection();
        return slot;
    }
    return -1;
}

void func_0055C880();
/* A burst request's result: 1 done, 2 failed. */
void __cnet_CallBack_Result_Plaza_NumOfPlaza_005A6E20(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[9].res = 1;
        return;
    }
    CnetSys_w.burst[9].res = 2;
}

int func_00559000();

// src: MH1 0x005E7210 (the code of __cnet_bgProg_RegistPersonalData; calls func_00559000)
void __cnet_bgProg_RegistPersonalData(void) {
    CNET_BURST *b = &CnetSys_w.burst[9];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            b->res = 0;
            func_00559000((int)__cnet_CallBack_Result_Plaza_NumOfPlaza_005A6E20);
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
            } else if (b->res == 2) {
                b->x21 = 5;
            }
            break;
        case 2:
            b->x21++;
            b->res = 0;
            cnLBS_Send_PersonalData((int)__cnet_CallBack_Result_Plaza_NumOfPlaza_005A6E20);
            break;
        case 3:
            if (b->res == 1) {
                b->x21++;
            } else if (b->res == 2) {
                b->x21 = 5;
            }
            break;
        case 4:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 5:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}

// src: MH1 0x005A3B00 (the code of MH1's cnLBS_Read_PlazaAllocation; calls func_0055C880)
int func_005596D0(int unused, int val, int cb) {
    if (CnetSys_w.burst[2].state == 0) {
        CnetSys_w.burst[2].cb = (void *)cb;
        CnetSys_w.burst[2].val = val & 0xF;
        CnetSys_w.burst[2].state = 1;
        CnetSys_w.burst[2].run = func_0055C880;
        CnetSys_w.burst[2].x21 = 0;
        return 0;
    }
    return -1;
}

void func_0055BB50();
int func_0055AC80();
void func_0055CC60();
/* The server answers with the number of plazas. */
void func_005597C0(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_NumOfPiece(&CNET_F1(u16, 0x488c));
    }
    _cnet_Return_CallBack(0);
}

/* Joined users of a plaza from its table entry (n - 1). */
int func_005599A0(int idx, u16 *d) {
    *d = CnetSys_w.plaza[(u16)idx - 1].ja;
    return 0;
}

void func_0055E6A0();
#ifdef VERSION_F2
void f2_func_0055E350(s32 n, u16 *id, u16 *vals);
#endif
#pragma push
#pragma optimization_level 4 /* match: File 2 reloads nothing it already holds */
/* The server tells how many users a plaza has. */
void func_005599D0(void) {
    u16 id;
#ifdef VERSION_F2
    struct { u16 ja, jb; } ja;
#else
    u16 ja;
#endif

    if (CnetSys_w.rres == 0) {
#ifdef VERSION_F2
        f2_func_0055E350(2, &id, &ja.ja);
        CnetSys_w.plaza[id - 1].id = id;
        CnetSys_w.plaza[id - 1].ja = ja.ja;
        CnetSys_w.plaza[id - 1].jb = ja.jb;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja.ja;
        CnetSys_w.last_jb = ja.jb;
#else
        func_0055E6A0(&id, &ja);
        CnetSys_w.plaza[id - 1].id = id;
        CnetSys_w.plaza[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
#endif
        CnetSys_w.plaza[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0xf);
}
#pragma pop

/* Starts burst request 3 with a 4-bit value and a callback; -1 while it is busy. */
int func_00559DC0(int unused, int val, int cb) {
    if (CnetSys_w.burst[3].state == 0) {
        CnetSys_w.burst[3].cb = (void *)cb;
        CnetSys_w.burst[3].val = val & 0xF;
        CnetSys_w.burst[3].state = 1;
        CnetSys_w.burst[3].run = func_0055CC60;
        CnetSys_w.burst[3].x21 = 0;
        return 0;
    }
    return -1;
}

/* The server answers with the number of lobbies. */
void func_00559EB0(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_NumOfPiece(&CNET_F1(u16, 0x488e));
    }
    _cnet_Return_CallBack(0);
}

/* Joined users of a lobby from its table entry (n - 1). */
int func_0055A090(int idx, u16 *d) {
    *d = CnetSys_w.lobby[(u16)idx - 1].ja;
    return 0;
}

#pragma push
#pragma optimization_level 4 /* match: File 2 reloads nothing it already holds */
/* The server tells how many users a lobby has. */
void func_0055A0C0(void) {
    u16 id;
#ifdef VERSION_F2
    struct { u16 ja, jb; } ja;
#else
    u16 ja;
#endif

    if (CnetSys_w.rres == 0) {
#ifdef VERSION_F2
        f2_func_0055E350(2, &id, &ja.ja);
        CnetSys_w.lobby[id - 1].id = id;
        CnetSys_w.lobby[id - 1].ja = ja.ja;
        CnetSys_w.lobby[id - 1].jb = ja.jb;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja.ja;
        CnetSys_w.last_jb = ja.jb;
#else
        func_0055E6A0(&id, &ja);
        CnetSys_w.lobby[id - 1].id = id;
        CnetSys_w.lobby[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
#endif
        CnetSys_w.lobby[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0x14);
}
#pragma pop

/* A lobby's status from its table entry (n - 1). */
int func_0055A1D0(int idx, u8 *d) {
    *d = CnetSys_w.lobby[(u16)idx - 1].status;
    return 0;
}

/* Copies a lobby's explain from its table entry (n - 1). */
int func_0055A310(int idx, char *d) {
    strcpy(d, CnetSys_w.lobby[(u16)idx - 1].explain);
    return 0;
}

/* The server answers with the number of rooms. */
void func_0055A650(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_NumOfPiece(&CNET_F1(u16, 0x4890));
    }
    _cnet_Return_CallBack(0);
}

/* Joined users of a room from its table entry (n - 1). */
int func_0055A700(int idx, u16 *d) {
    *d = CnetSys_w.room[(u16)idx - 1].ja;
    return 0;
}

#pragma push
#pragma optimization_level 4 /* match: File 2 reloads nothing it already holds */
/* The server tells how many users a room has. */
void func_0055A730(void) {
    u16 id;
#ifdef VERSION_F2
    struct { u16 ja, jb; } ja;
#else
    u16 ja;
#endif

    if (CnetSys_w.rres == 0) {
#ifdef VERSION_F2
        f2_func_0055E350(2, &id, &ja.ja);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].ja = ja.ja;
        CnetSys_w.room[id - 1].jb = ja.jb;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja.ja;
        CnetSys_w.last_jb = ja.jb;
#else
        func_0055E6A0(&id, &ja);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
#endif
        CnetSys_w.room[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0x19);
}
#pragma pop

/* A room's status from its table entry (n - 1). */
int cnLBS_Read_PlazaName(int idx, u8 *d) {
    *d = CnetSys_w.room[(u16)idx - 1].status;
    return 0;
}

/* Copies a room's name from its table entry (n - 1). */
int func_0055A980(int idx, char *d) {
    strcpy(d, CnetSys_w.room[(u16)idx - 1].name);
    return 0;
}

// src: MH1 0x005A5070 (the code of MH1's cnLBS_Read_RoomJoinInfo; calls func_0055AC80)
int func_0055AB90(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055AC80(arg0);
        return slot;
    }
    return -1;
}

int func_0055B2A0();
// src: MH1 0x005A5740 (the code of MH1's cnLBS_Set_RoomProperty; calls func_0055B2A0)
int func_0055B230(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055B2A0(arg0);
        return slot;
    }
    return -1;
}

int func_0055E250();
/* A user came into or left the lobby, room or annex: reads the user's record and reports the event by kind. */
// src: MH1 0x005AC9A0 (the code of _sub_InOutRoomMember)
void _sub_InOutRoomMember(kind)
int kind;
{
    int r;

    if (CnetSys_w.rres == 0) {
        memset(&CnetSys_w.leave_user, 0, 0x10C);
        r = GetRecvDataOption3(&CnetSys_w.leave_user, 8, recv_work);
        switch (kind & 0xFF) {
        case 0:
        case 2:
        case 4:
            r = GetRecvDataOption3(&CnetSys_w.leave_user.b[8], 0x10, r);
            GetRecvDataOption3(&CnetSys_w.leave_user.b[0x1C], 0xF0, r);
            break;
        }
    }
    if (CnetSys_w.rcat == 0x10) {
        switch (kind & 0xFF) {
        case 0:
            _cnet_Return_CallBack(0x26);
            break;
        case 1:
            _cnet_Return_CallBack(0x27);
            break;
        case 2:
            _cnet_Return_CallBack(0x1F);
            break;
        case 3:
            _cnet_Return_CallBack(0x20);
            break;
        case 4:
            _cnet_Return_CallBack(0x24);
            break;
        case 5:
            _cnet_Return_CallBack(0x25);
            break;
        }
    }
}

// src: MH1 0x005A5B30 (the code of MH1's cnLBS_Read_RoomRuleCount; calls func_0055E250)
int func_0055B520(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055E250(arg0);
        return slot;
    }
    return -1;
}

int func_0055B650();
// src: MH1 0x005A5B30 (the code of MH1's cnLBS_Read_RoomRuleCount; calls func_0055B650)
int func_0055B590(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055B650(arg0);
        return slot;
    }
    return -1;
}

/* A room's password information from its table entry (n - 1). */
int cnLBS_Get_LobbyStatus(int idx, u8 *d) {
    *d = CnetSys_w.room[(u16)idx - 1].pwinfo;
    return 0;
}

void func_00558A00(u16 *, u8 *);
extern s8 D_0064C69C[];
extern u8 D_00651C9F[], D_00651C84[], D_006547BB[];
extern u16 D_006547A8[];

/* A room's password information from the lobby server, kept in its entry (0x164 bytes, from 1) and as the last
 * one received. */
// src: MH1 _cnet_RecvFromLbs_BothRoomPasswordInfo
void func_0055B900(void) {
    u8 pw;
    u16 id;

    if (D_0064C69C[0] == 0) {
        func_00558A00(&id, &pw);
        {
            u32 room = id;
            u32 info = pw;

            D_00651C9F[room * 0x164] = info;
            *(u32 *)&D_00651C84[room * 0x164] |= 0x10;
            D_006547A8[0] = room;
            D_006547BB[0] = info;
        }
    }
    _cnet_Return_CallBack(0x1E);
}

/* Copies member idx of the room's list: id, handle name and mini data. */
// src: MH1 0x005BE290 (the code of cnLBS_Get_RoomMemberList)
int func_0055BA20(int idx, char *id, char *name, void *mini) {
    u8 *t = (u8 *)&CnetSys_w + (u16)idx * CNET_MEMBER_SIZE;

    strcpy(id, t + 0x3efc);
    strcpy(name, t + 0x3f04);
    memcpy(mini, t + 0x3f18, 0xF0);
    return 0;
}

// src: MH1 0x005A6150 (the code of MH1's _cnet_RecvFromLbs_AnswerRoomMember; calls func_0055BB50)
void func_0055BB10(void) {
    if (CNW(s8, 0xFEC) == 0) {
        func_0055BB50();
    }
    _cnet_Return_CallBack(0);
}

void func_00558980();
int func_0055E2C0();
// src: MH1 0x005A6330 (the code of MH1's cnLBS_Read_RoomRuleCaption; calls func_0055E2C0)
int func_0055BD80(int arg0, int arg1, int arg2) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg2);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055E2C0(arg0, arg1);
        return slot;
    }
    return -1;
}

int func_0055E350();
// src: MH1 0x005A63B0 (the code of MH1's cnLBS_Read_RoomRuleChoiceCount; calls func_0055E350)
int func_0055BE00(int arg0, int arg1, int arg2) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg2);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055E350(arg0, arg1);
        return slot;
    }
    return -1;
}

int func_0055E3E0();
// src: MH1 0x005A6430 (the code of MH1's cnLBS_Read_RoomRuleNow; calls func_0055E3E0)
int func_0055BE80(int arg0, int arg1, int arg2) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg2);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055E3E0(arg0, arg1);
        return slot;
    }
    return -1;
}

/* The server answers with a byte of the room rule table. */
void func_0055C140(void) {
    if (CnetSys_w.rres == 0) {
        __cnet_Recv_Byte(&CNET_F1(u8, 0x9256));
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A6750 (the code of MH1's _cnet_RecvFromLbs_AnswerRuleListHeadWord; calls func_00558980)
void func_0055C180(void) {
    u8 n;
    char buf[0x4E];

    if (CnetSys_w.rres == 0) {
        func_00558980(&n, buf);
        strcpy(CnetSys_w.ruletbl.e[n].head, buf);
        CnetSys_w.ruletbl.e[n].flags |= 1;
    }
    _cnet_Return_CallBack(0);
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0055C590(void) {
    _cnet_Return_CallBack(0);
}

int func_0055C710();

// src: MH1 0x005A5070 (the same code as func_0055AB90, other symbols)
int func_0055C6A0(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = func_0055C710(arg0);
        return slot;
    }
    return -1;
}

/* Sends command 0x84 with a room id; returns the packet's sequence number. */
int func_0055C710(int id) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0x84, 0x88));

    SetSendData16(&send_work, id);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* A burst request's result: 1 done, 2 failed. */
void func_0055C7E0(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[2].res = 1;
        return;
    }
    CnetSys_w.burst[2].res = 2;
}

int func_0055EFB0();
/* Copies member idx of the annex's list: id, handle name and mini data. */
// src: MH1 0x005BE290 (the code of cnLBS_Get_RoomMemberList)
int func_0055EDC0(int idx, char *id, char *name, void *mini) {
    u8 *t = (u8 *)&CnetSys_w + (u16)idx * CNET_MEMBER_SIZE;

    strcpy(id, t + 0x433c);
    strcpy(name, t + 0x4344);
    memcpy(mini, t + 0x4358, 0xF0);
    return 0;
}

/* Receives the annex's member list. */
void func_0055EED0(void) {
    memset(CnetSys_w.annex_member, 0, 0x440);
    func_0055EFB0(&CnetSys_w.n_annex_member, CnetSys_w.annex_member);
}

/* Receives the lobby's member list. */
void func_0055EF70(void) {
    memset(CnetSys_w.lobby_member, 0, 0x440);
    func_0055EFB0(&CnetSys_w.n_lobby_member, CnetSys_w.lobby_member);
}

/* Reads a member list: up to 4 members of 0x110 bytes (id, handle name, mini data), skipping fields past the third. */
int func_0055EFB0(u8 *count, u8 *out) {
    u16 len;
    u8 fields;
    u8 n;
    u8 *cur;
    s32 i;
    s32 j;

    cur = (u8 *)GetRecvData16(&len, recv_work);
    cur = (u8 *)GetRecvData8(&fields, cur);
    cur = (u8 *)GetRecvData8(&n, cur);
    if (n > 4) {
        n = 4;
    }
    *count = n;
    for (i = 0; i < n; i++) {
        cur = (u8 *)GetRecvDataOption3(out, 8, cur);
        cur = (u8 *)GetRecvDataOption3(out + 8, 0x10, cur);
        cur = (u8 *)GetRecvDataOption3(out + 0x1C, 0xF0, cur);
        out += 0x110;
        if (fields > 3) {
            for (j = 0; j < fields - 3; j++) {
                cur = (u8 *)GetRecvData16(&len, cur) + len;
            }
        }
    }
}

// src: MH1 0x005A2A20
void _cnet_RecvFromLbs_NoticeMailMessage(void) {
    __cnet_Recv_MailMessage();
    _cnetEvent_JumpCallBack(3, 0);
}

int __cnet_SendReq_SendMail(int arg0, int arg1);

void __cnet_Recv_MailMessage(void);

void __cnet_Recv_SearchUser(void);

// src: MH1 0x005A34D0
int cnLBS_Send_PersonalData(cb)
int cb; {
    int slot = __cnetSub_Set_BgProcess(1, 0, cb);

    if (slot != -1) {
        __cnet_SendSet_PersonalDataName();
        __cnet_SendSet_PersonalDataZip();
        __cnet_SendSet_PersonalDataAddress();
        __cnet_SendSet_PersonalDataTelephone();
        __cnet_SendSet_PersonalDataAge();
        __cnet_SendSet_PersonalDataMailAddress();
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PersonalDataRegisted();
        return slot;
    }
    return -1;
}

void __cnet_SendSet_PersonalDataName(void);

void __cnet_SendSet_PersonalDataZip(void);

void __cnet_SendSet_PersonalDataAddress(void);

void __cnet_SendSet_PersonalDataTelephone(void);

void __cnet_SendSet_PersonalDataAge(void);

void __cnet_SendSet_PersonalDataMailAddress(void);

int __cnet_SendReq_PersonalDataRegisted(void);

void __cnet_ClearEntryFloorInfo(int kind);

void __cnet_SetEntryFloorInfo(int kind);

// src: MH1 0x005A3DB0
int cnLBS_Read_PlazaJoinUser(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceJoinUser(0, arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A3EB0
int cnLBS_Read_PlazaStatus(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceStatus(0, arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A3F30
int cnLBS_Get_PlazaStatus(int idx, u8 *d) {
    *d = CnetSys_w.plaza[(u16)idx - 1].status;
    return 0;
}

// src: MH1 0x005A3FF0
int cnLBS_Read_PlazaExplain(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(0, arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A4540
int cnLBS_Read_LobbyJoinUser(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceJoinUser(1, arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A4640
int cnLBS_Read_LobbyStatus(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceStatus(1, arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A4930
void _cnet_RecvFromLbs_AnswerLobbyEntry(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(1);
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A4A20
int cnLBS_Read_RoomAllocation(int unused, int val, int cb) {
    if (CnetSys_w.burst[4].state == 0) {
        CnetSys_w.burst[4].cb = (void *)cb;
        CnetSys_w.burst[4].val = val & 0xFF;
        CnetSys_w.burst[4].state = 1;
        CnetSys_w.burst[4].run = __cnet_bgProg_ReadRoomAllocation;
        CnetSys_w.burst[4].x21 = 0;
        return 0;
    }
    return -1;
}

// src: MH1 0x005A4D90
int cnLBS_Read_RoomName(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceName(2, arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A4F10
int cnLBS_Read_RoomExplain(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(2, arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A5320
void _cnet_RecvFromLbs_AnswerRoomCreate(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005AA790 (the same code as cnLBS_Send_UserMiniData, other symbols)
int func_0055F540(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_SendMail(arg0, arg1);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A57C0
int __cnet_SendReq_SetRoomProperty(int arg0) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x96, 0x9A)) & 0xFFFF;
    SetSendData32(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005A5830
void _cnet_RecvFromLbs_AnswerSetRoomProperty(void) {
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A5880
void _cnet_RecvFromLbs_NoticeRoomCommer(void) {
    _sub_InOutRoomMember(2);
}

// src: MH1 0x005A5890
void _cnet_RecvFromLbs_NoticeRoomLeaver(void) {
    _sub_InOutRoomMember(3);
}

void _sub_InOutRoomMember();

// src: MH1 0x005A5AD0
int cnLBS_Read_RoomRuleAllocation(int val, int cb) {
    if (CnetSys_w.burst[5].state == 0) {
        CnetSys_w.burst[5].cb = (void *)cb;
#if LBNET_G
        CnetSys_w.burst[5].x14 = val & 0xFFFF;      /* the room (MH1's raw 0xEE0 is this field only with MH1's 0x24-byte slots) */
#else
        CNW(s32, 0xEE0) = val & 0xFFFF;
#endif
        CnetSys_w.burst[5].state = 1;
        CnetSys_w.burst[5].run = __cnet_bgProg_ReadRoomRule;
        CnetSys_w.burst[5].x21 = 0;
        return 0;
    }
    return -1;
}

// src: MH1 0x005A5EE0
int __cnet_SendReq_RoomPasswordInfo(int arg0) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x86, 0x8A)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

// src: MH1 0x005A6150
void _cnet_RecvFromLbs_AnswerRoomMember(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_SearchUser();
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A6290
void _cnet_RecvFromLbs_AnswerTopPageJump(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_ClearEntryFloorInfo(0);
        __cnet_ClearEntryFloorInfo(1);
        __cnet_ClearEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A66D0
void _cnet_RecvFromLbs_BothGameJoin(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_GameJoin();
    }
    _cnet_Return_CallBack(0xD);
}

// src: MH1 0x005A6D20
void _cnet_RecvFromLbs_NoticePlazaRemove(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(9, 0);
}

// src: MH1 0x005A6D60
void _cnet_RecvFromLbs_NoticeLobbyRemove(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(0xA, 0);
}

// src: MH1 0x005A6DA0
void _cnet_RecvFromLbs_NoticeRoomRemove(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(0xB, 0);
}

void __cnet_CallBack_Result_Plaza_NumOfPlaza_005A6E20(CNET_RES res);

// src: MH1 0x005A6E60
void _cnet_CallBack_Result_Plaza_PlazaStatus_005A6E60(CNET_RES res) {
    CNET_RES r;

    if (res.val == 0) {
        r.val = 2;
        r.id = 0xB;
        CnetSys_w.burst[2].cb(r, &r);
        CnetSys_w.burst[2].res = 1;
        return;
    }
    CnetSys_w.burst[2].res = 2;
}

// src: MH1 0x005A7240
void _cnet_CallBack_Result_LobbyCount(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[3].res = 1;
        return;
    }
    CnetSys_w.burst[3].res = 2;
}

// src: MH1 0x005A7280
void _cnet_CallBack_Result_LobbyAllocation(CNET_RES res) {
    CNET_RES r;

    if (res.val == 0) {
        r.val = 2;
        r.id = 0xB;
        CnetSys_w.burst[3].cb(r, &r);
        CnetSys_w.burst[3].res = 1;
        return;
    }
    CnetSys_w.burst[3].res = 2;
}

// src: MH1 0x005A7660
void _cnet_CallBack_Result_Room_NumOfRoom(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[4].res = 1;
        return;
    }
    CnetSys_w.burst[4].res = 2;
}

// src: MH1 0x005A76A0
void _cnet_CallBack_Result_RoomJoinJoinUser(CNET_RES res) {
    CNET_RES r;

    if (res.val == 0) {
        r.val = 2;
        r.id = 0xB;
        CnetSys_w.burst[4].cb(r, &r);
        CnetSys_w.burst[4].res = 1;
        return;
    }
    CnetSys_w.burst[4].res = 2;
}

void func_0056CAD0();
/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void func_0055FB60(void) {
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005F2AC0 (the code of MH1's BsPosterQuit; calls func_0056CAD0)
void func_00561990(void) {
    func_0056CAD0(1);
}

s32 func_0056ED60(void *);
void func_0056CAD0(s32);

u16 *func_00574890(s32);
extern u8 *D_0023C090;

void BsParseInitialize(void);
void BsParseStart(char *);

typedef struct { char *url; s8 unk4; s8 unk5; } NetBsResult;

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

void func_00561A70(void) {
    NetBsResult *r = (NetBsResult *)func_0056ED60(D_0023C08C->unk4F97C);

    if (r != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        switch (r->unk4) {
        case 0:
            if (r->unk5 == 9) {
                func_0056CAD0(-1);
            } else {
                D_0023C08C->unk68DD0 = r->url;
                D_0023C090[2]++;
            }
            break;
        default:
            func_0056CAD0(-1);
            break;
        }
    }
}

void func_00561B10(void) {
    BsParseInitialize();
    BsParseStart(D_0023C08C->unk68DD0);
    D_0023C090[2]++;
}

void func_00561B50(void) {
    u16 *p = func_00574890(1);

    if (p != NULL) {
        switch (*p) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            D_0023C090[1] = 2;
            D_0023C090[2] = 0;
            break;
        }
    }
}

void func_00561BB0(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        func_0056CAD0(-1);
    }
}

// src: MH1 0x005F2AC0 (the code of MH1's BsPosterQuit; calls func_0056CAD0)
void func_00561BF0(void) {
    func_0056CAD0(1);
}

/* The page poster's steps: bsSys[1] is the stage, bsSys[2] the step within it. Each dispatcher calls through its
 * own table, which holds the step that follows it in the code. */
extern char D_005F2F68[], D_005F2F70[];     /* the post's two field names */
typedef struct NetPostForm {
    u8 first[0x11];
    u8 second[0x10C];
    u8 url[1];          /* 0x11D */
} NetPostForm;
extern NetPostForm *D_0023C098;             /* the post's form values */
extern s32 D_0023C05C;
extern void (*jtbl_005E1940[])(void);
extern void (*jtbl_005E1950[])(void);
extern void (*jtbl_005E1970[])(void);
extern void (*jtbl_005E1980[])(void);
s32 func_0056E070(char *name, char *value);
void func_0056E280(void);
void func_0056DFE0(void *url);

void func_005616A0(void) {
    jtbl_005E1940[D_0023C090[1]]();
}

void func_005616D0(void) {
    func_0056E280();
    D_0023C090[1]++;
    D_0023C090[2] = 0;
    D_0023C05C = 0;
}

void func_00561710(void) {
    jtbl_005E1950[D_0023C090[2]]();
}

void func_00561740(void) {
    if (D_0023C098->first[0] != 0 && func_0056E070(D_005F2F68, (char *)D_0023C098->first) >= 0
        && D_0023C098->second[0] != 0 && func_0056E070(D_005F2F70, (char *)D_0023C098->second) >= 0
        && D_0023C098->url[0] != 0) {
        BsUrlSet(D_0023C08C->unk4F97C, D_0023C098->url);
        func_0056DFE0(D_0023C08C->unk4F97C);
        D_0023C05C = 0;
#ifdef VERSION_F2
        f2_D_0024B328 = 1;
#endif
        D_0023C090[2] = 5;
    } else {
        D_0023C090[1] = 2;
    }
}

void func_005619A0(void) {
    jtbl_005E1970[D_0023C090[1]]();
}

void func_005619D0(void) {
    D_0023C05C = 0;
    D_0023C090[1]++;
    D_0023C090[2] = 0;
}

void func_005619F0(void) {
    jtbl_005E1980[D_0023C090[2]]();
}

void func_00561A20(void) {
    BsUrlSet(D_0023C08C->unk4F97C, (u8 *)D_0023C08C + 0x4F7A0);
    D_0023C090[2]++;
}

void request_bank_twelve_sound_by_event_second_entry_candidate();

/* The same code as _cnet_RecvFromLbs_NoticeRoomCommer, other symbols. */
void func_0058D450(void) {
    request_bank_twelve_sound_by_event_second_entry_candidate(2);
}

/* A burst request's result: 1 done, 2 failed. */
void func_005D1300(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[11].res = 1;
        return;
    }
    CnetSys_w.burst[11].res = 2;
}

void request_second_level_directory_then_join_selected_option();
void dispatch_automatic_room_search_join_create_or_timeout_notice();
void func_005D2210();
s32 func_00542890(void *);
void dispatch_automatic_room_flow_three_main_phases(u8 *);

extern u8 D_0064C676[];

void func_005D1340(NetResult res) {
    if (res.val == 0) {
        D_0064C676[0]++;
    } else {
        D_0064C676[0] = 0x64;
    }
}

void service_automatic_room_flow_when_frontend_modal_and_secondary_mode_allow(u8 *w) {
    if (func_00542890(w) == 0) {
        switch (((s8 *)w)[1]) {
        case 0:
            dispatch_automatic_room_flow_three_main_phases(w);
            break;
        }
    }
}

/* Runs the step byte 0xe of o selects. */
#ifdef VERSION_F2
void lobby_state0_area_select(u8 *);
void softkbd_try_open(void);
s32 func_005A7CE0(void);
void f2_func_005D1AE0(u8 *);
void lobby_state2_dispatch(u8 *);
void func_005D2680(u8 *, s32);
void func_005D2B80();
void dispatch_automatic_room_flow_three_main_phases(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        lobby_state0_area_select(o);
        break;
    case 1:
        softkbd_try_open();
        func_005A7CE0();
        f2_func_005D1AE0(o);
        break;
    case 2:
        softkbd_try_open();
        func_005A7CE0();
        lobby_state2_dispatch(o);
        break;
    case 3: {
        s32 r;

        softkbd_try_open();
        r = func_005A7CE0();
        if (r == 0) {
            o[0x98A] = 1;
        }
        func_005D2680(o, r);
        break;
    }
    case 4:
        func_005D2B80();
        break;
    }
}
#else
void dispatch_automatic_room_flow_three_main_phases(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        request_second_level_directory_then_join_selected_option(o);
        break;
    case 1:
        dispatch_automatic_room_search_join_create_or_timeout_notice(o);
        break;
    case 2:
        func_005D2210(o);
        break;
    }
}
#endif

void draw_status_sprite_with_current_render_context_candidate(void);
void initialize_thirty_room_candidates_and_start_browse(u8 *);
void select_first_eligible_open_room_or_fallback_empty_slot(u8 *);
void func_005D1AE0(u8 *);
void func_005D1CC0(u8 *);
void func_005D20C0(u8 *);

void dispatch_automatic_room_search_join_create_or_timeout_notice(u8 *w) {
    draw_status_sprite_with_current_render_context_candidate();
    w[0x44A] = 1;
    switch (*(s8 *)(w + 0xF)) {
    case 0:
        initialize_thirty_room_candidates_and_start_browse(w);
        break;
    case 1:
        select_first_eligible_open_room_or_fallback_empty_slot(w);
        break;
    case 2:
        func_005D1AE0(w);
        break;
    case 3:
        func_005D1CC0(w);
        break;
    case 4:
        func_005D20C0(w);
        break;
    }
}

void func_005D22C0();
void func_005D2570();
void return_without_joined_room_phase_two_work();
void leave_joined_room_and_reset_automatic_flow_after_fade();
void update_active_lobby_avatars_animation_collision_and_pose(void);

void func_005D2210(u8 *w) {
    if (func_00542890(w) == 0) {
        switch (*(s8 *)(w + 0xF)) {
        case 0:
            func_005D22C0(w);
            break;
        case 1:
            func_005D2570(w);
            break;
        case 2:
            return_without_joined_room_phase_two_work(w);
            break;
        case 3:
            leave_joined_room_and_reset_automatic_flow_after_fade(w);
            break;
        }
        update_active_lobby_avatars_animation_collision_and_pose();
    }
}

s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_MatchStart();

void func_005D2570(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
    case 1:
        w[0x962] = 1;
        cnLbc_CheckInFloorOrder(2);
        break;
    case 2:
        cnLBS_MatchStart();
        w[0x10]++;
        *(s16 *)(w + 0x16) = 0;
        break;
    case 3:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10] = 0;
        }
        break;
    }
}

void func_0055C440(void) {
    u8 rule;
    u8 ch;
    u8 *src;
    int i;
    int n;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_RuleControl(&rule, &ch, &src);
        n = *src;
        src++;
        for (i = 0; i < n; i++) {
            CnetSys_w.ruletbl.e[rule].tri[ch][i].a = src[0];
            CnetSys_w.ruletbl.e[rule].tri[ch][i].b = src[1];
            CnetSys_w.ruletbl.e[rule].tri[ch][i].c = src[2];
            src += 3;
        }
        CnetSys_w.ruletbl.e[rule].tcnt[ch] = n;
        CnetSys_w.ruletbl.e[rule].cflag[ch] |= 2;
    }
    _cnet_Return_CallBack(0);
}

void timeout_counter_reset(void);
void func_005D29E0();
void func_0034AAE0(void);
void clear_sixty_four_slot_overlay_callback_pool_and_ui_flags(void);
void clear_eight_lobby_avatar_slots_and_restore_slot_ids(void);
void ui_sound_play_a(s32, s32);
void timeout_counter_tick();
s32 read_profile_record_byte_two_when_valid(s32);
extern u8 D_0062DCBC[];
int cnLBS_LobbyEntry();
void func_005D2AF0();

/* The reply with the opponent's profile (3 strings, 2 bytes): fills the slot idx of the match's player table (File 1 and 2 stride 0x148, MH1's 0x98), then asks for the next one. From MH1's cnlbs_nm.c. */
typedef struct { s8 val; u8 pad[6]; } R7;
/* MH1's names for the data and the two requests these two replies end on; the game's lists name them so. */
#define pl_infoget_ctr D_0023C058
extern u8 D_0023C058;
#define __cnet_SendReq_MatchOpponentStatus __cnet_SendAns_WarningMessage
#define __cnet_SendReq_MatchBattleCode func_00560500
#define _cnet_RecvFromLbs_MatchOpponentInfo func_0055FD50
// src: MH1 cnlbs_nm.c _cnet_RecvFromLbs_MatchOpponentInfo
void _cnet_RecvFromLbs_MatchOpponentInfo(void) {
    u8 idx;
    R7 r;
    u8 *p;

    if (CNW(u8, 0xF34) != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                p = CNWP(0x30310);
                GetRecvData8(p + (idx - 1) * 0x148 + 0x259, GetRecvDataString(p + (idx - 1) * 0x148 + 0x220, GetRecvDataString(p + (idx - 1) * 0x148 + 0x130, GetRecvDataString(p + (idx - 1) * 0x148 + 0x11C, GetRecvDataString(p + (idx - 1) * 0x148 + 0x114, GetRecvData8(p + (idx - 1) * 0x148 + 0x25A, GetRecvData8(&idx, recv_work)))))));
                (p + idx * 0x148)[0x110] = idx;
            } else {
                r.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(r);
                return;
            }
        }
        pl_infoget_ctr++;
        if (pl_infoget_ctr <= CNW(u8, 0x30310)) {
            __cnet_SendReq_MatchOpponentInfo(pl_infoget_ctr);
            return;
        }
        pl_infoget_ctr = 1;
        __cnet_SendReq_MatchOpponentStatus(1);
    }
}

/* The same for the opponent's status (a short, five words). From MH1's cnlbs_nm.c. */
#define _cnet_RecvFromLbs_MatchOpponentStatus func_0055FF40
// src: MH1 cnlbs_nm.c _cnet_RecvFromLbs_MatchOpponentStatus
void _cnet_RecvFromLbs_MatchOpponentStatus(void) {
    u8 idx;
    R7 res;
    u8 *p;

    if (CNW(u8, 0xF34) != 0 && CnetSys_w.rcat != 0x10) {
        if (CnetSys_w.rcat == 2) {
            if (CnetSys_w.rres == 0) {
                p = CNWP(0x30310);
                GetRecvData32(p + (idx - 1) * 0x148 + 0x254, GetRecvData32(p + (idx - 1) * 0x148 + 0x250, GetRecvData32(p + (idx - 1) * 0x148 + 0x24C, GetRecvData32(p + (idx - 1) * 0x148 + 0x248, GetRecvData32(p + (idx - 1) * 0x148 + 0x244, GetRecvData16(p + (idx - 1) * 0x148 + 0x240, GetRecvData8(&idx, recv_work)))))));
                (p + idx * 0x148)[0x110] = idx;
            } else {
                res.val = -1;
                __cnet_Recv_ServerMessage();
                __cnet_Return_MatchInformation(res);
                return;
            }
        }
        pl_infoget_ctr++;
        if (pl_infoget_ctr <= CNW(u8, 0x30310)) {
            __cnet_SendReq_MatchOpponentStatus(pl_infoget_ctr);
            return;
        }
        __cnet_SendReq_MatchBattleCode();
    }
}

/* match: the burst count is read through this function; with a plain read the compiler puts the count first in the
   room and plaza count products, the original has the room count there. */
static inline u32 U8Val(u8 v) { return v; }

/* MH1's names for the room reads, mapped onto the names the asm calls them by (the same in both games). */
#define cnLBS_Read_RoomCount LobbyReq_Level2Count
#define cnLBS_Read_RoomJoinUser LobbyReq_Level2Name
#define cnLBS_Read_RoomStatus func_0055A7D0
#define cnLBS_Read_RoomJoinInfo func_0055AB90
#define cnLBS_Read_RoomPasswordInfo func_0055B7F0
#define cnLBS_Read_MatchEntryJoinUser func_0055F0E0
#define cnLBS_Read_RoomProperty func_0055B090
#define cnLBS_Read_PlazaCount cnLBS_PlazaExit
int LobbyReq_Level2Count();
int LobbyReq_Level2Name();
int func_0055A7D0();
int func_0055B7F0();
int func_0055F0E0();
int func_0055B090();
int cnLBS_PlazaExit();

/* From MH1's cnlbs_nm.c: reads the room count, then the properties of each room of the chosen lobbies one request
   at a time, and checks that every room has the wanted flags. */
void __cnet_bgProg_ReadRoomAllocation(void) {
    CNET_BURST *b = &CnetSys_w.burst[4];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            int i;
            int m;
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            m = b->val;
            b->cnt = 0;
            for (i = 0; i < 0x20; i++) {
                if (m & 1) {
                    b->cnt++;
                }
                m >>= 1;
            }
            CNW(u16, 0x1032) = 0;
            CNW(u16, CN_ROOM_COUNT) = 0;
            memset(CnetSys_w.room, 0, 10680);
            cnLBS_Read_RoomCount((int)_cnet_CallBack_Result_Room_NumOfRoom);
            break;
        }
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                CNW(u16, 0x1032) = U8Val(b->cnt) * CNW(u16, CN_ROOM_COUNT);
                res.val = 2;
                res.id = 0xA;
                b->cb(res, &res);
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 2:
            b->x21++;
            b->res = 0;
            if (CNW(u16, CN_ROOM_COUNT) == 0) {
                b->x21 = 5;
            }
            break;
        case 3: {
            int k;
            int n;
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
                break;
            }
            k = b->a0C;
            if (__cnetSub_Get_RestBgWork() < b->cnt) {
                break;
            }
#if LBNET_G
            /* G (0x5BB0F0): a room's join users and property are read with the room-level sends themselves; the G online
             * build's cnLBS_Read_RoomJoinUser / cnLBS_Read_RoomProperty are G's town-level reads (6313 / 630D) */
            if (b->val & 1) {
                int slot = __cnetSub_Set_BgProcess(1, 0, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
                if (slot != -1) {
                    CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceJoinUser(2, (u16)k);     /* 6403 */
                }
            }
#else
            if (b->val & 1) {
                cnLBS_Read_RoomJoinUser((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
#endif
            if (b->val & 2) {
                cnLBS_Read_RoomStatus((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 4) {
                cnLBS_Read_RoomName((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 0x20) {
                cnLBS_Read_RoomJoinInfo((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 8) {
                cnLBS_Read_RoomExplain((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 0x10) {
                cnLBS_Read_RoomPasswordInfo((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
            if (b->val & 0x40) {
                cnLBS_Read_MatchEntryJoinUser((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
#if LBNET_G
            if (b->val & 0x80) {
                int slot = __cnetSub_Set_BgProcess(1, 0, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
                if (slot != -1) {
                    CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomProperty((u16)k);         /* 650A */
                }
            }
#else
            if (b->val & 0x80) {
                cnLBS_Read_RoomProperty((u16)k, (int)_cnet_CallBack_Result_RoomJoinJoinUser);
            }
#endif
            n = k + 1;
            b->a0C++;
            if (n > CNW(u16, CN_ROOM_COUNT) || n > 30) {
                b->x21++;
            }
            break;
        }
        case 4: {
            int i;
            int n;
            int mask;
            int k;
            int ok;
            n = CNW(u16, CN_ROOM_COUNT);
            ok = 1;
            for (k = 0, i = 0; i < 30; i++) {
                k++;
                if (k > n) {
                    break;
                }
                mask = b->val;
                if (mask != (mask & CnetSys_w.room[k - 1].flags)) {
                    ok = 0;
                    break;
                }
            }
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
            } else if (ok != 0) {
                b->x21++;
            }
            break;
        }
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}

/* From MH1's cnlbs_nm.c __cnet_bgProg_ReadPlazaAllocation: the same steps as the room allocation reader for the plazas. */
#define cnLBS_Read_PlazaName LobbyReq_Level0Kind
#define __cnet_bgProg_ReadPlazaAllocation func_0055C880
void func_0055C880(void) {
    CNET_BURST *b = &CnetSys_w.burst[2];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0: {
            int i;
            int m;
            b->x21++;
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            m = b->val;
            b->cnt = 0;
            for (i = 0; i < 0x20; i++) {
                if (m & 1) {
                    b->cnt++;
                }
                m >>= 1;
            }
            CNW(u16, 0x1032) = 0;
            CNW(u16, 0x404E) = 0;
            memset(CnetSys_w.plaza, 0, BY_GAME(712, 0xDE8));
            cnLBS_Read_PlazaCount((int)func_0055C7E0);
            break;
        }
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                CNW(u16, 0x1032) = U8Val(b->cnt) * CNW(u16, 0x404E);
                res.val = 2;
                res.id = 0xA;
                b->cb(res, &res);
            } else if (b->res == 2) {
                b->x21 = 6;
            }
            break;
        case 2:
            b->x21++;
            b->res = 0;
            if (CNW(u16, 0x404E) == 0) {
                b->x21 = 5;
            }
            break;
        case 3: {
            int k;
            int n;
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
                break;
            }
            k = b->a0C;
            if (__cnetSub_Get_RestBgWork() < b->cnt) {
                break;
            }
            if (b->val & 1) {
                cnLBS_Read_PlazaJoinUser((u16)k, (int)_cnet_CallBack_Result_Plaza_PlazaStatus_005A6E60);
            }
            if (b->val & 2) {
                cnLBS_Read_PlazaStatus((u16)k, (int)_cnet_CallBack_Result_Plaza_PlazaStatus_005A6E60);
            }
            if (b->val & 4) {
                cnLBS_Read_PlazaName((u16)k, (int)_cnet_CallBack_Result_Plaza_PlazaStatus_005A6E60);
            }
            if (b->val & 8) {
                cnLBS_Read_PlazaExplain((u16)k, (int)_cnet_CallBack_Result_Plaza_PlazaStatus_005A6E60);
            }
            n = k + 1;
            b->a0C++;
            if (n > CNW(u16, 0x404E) || n > BY_GAME(2, 10)) {
                b->x21++;
            }
            break;
        }
        case 4: {
            int i;
            int n;
            int mask;
            int k;
            int ok;
            n = CNW(u16, 0x404E);
            ok = 1;
            for (k = 0, i = 0; i < BY_GAME(2, 10); i++) {
                k++;
                if (k > n) {
                    break;
                }
                mask = b->val;
                if (mask != (mask & CnetSys_w.plaza[k - 1].flags)) {
                    ok = 0;
                    break;
                }
            }
            if (b->res == 2) {
                b->x21 = 6;
                cnLBS_Init_LobbyBgProcess();
            } else if (ok != 0) {
                b->x21++;
            }
            break;
        }
        case 5:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 6:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}
