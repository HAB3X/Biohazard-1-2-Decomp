/* NETWK.BIN: the lobby server client's requests, replies and getters for users, plazas, lobbies and rooms.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define SetSendData32 SetSendData8
#define __cnet_SetEntryFloorInfo __cnet_ClearEntryFloorInfo
#include "common.h"
#include "mh1/lbnet_proto.h"

/* Copies a login user's id. */
int func_005562A0(int i, char *d) {
    strcpy(d, CnetSys_w.login_users[(u8)i].id);
    return 0;
}

/* Copies a login user's handle name. */
int func_005562F0(int i, char *d) {
    strcpy(d, CnetSys_w.login_users[(u8)i].handle);
    return 0;
}

/* Copies a login user's mini data. */
int func_00556340(int i, char *d) {
    memcpy(d, CnetSys_w.login_users[(u8)i].mini, 0xF0);
    return 0;
}

/* Copies the fourth login user's mini data. */
int func_005563F0(void *d) {
    memcpy(d, CnetSys_w.login_users[3].mini, 0xF0);
    return 0;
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
    CNET_BURST *b = &CnetSys_w.burst[GV(9, 11)];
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
/* The server tells how many users a plaza has. */
void func_005599D0(void) {
    u16 id;
    u16 ja;

    if (CnetSys_w.rres == 0) {
        func_0055E6A0(&id, &ja);
        CnetSys_w.plaza[id - 1].id = id;
        CnetSys_w.plaza[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
        CnetSys_w.plaza[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0xf);
}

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

/* The server tells how many users a lobby has. */
void func_0055A0C0(void) {
    u16 id;
    u16 ja;

    if (CnetSys_w.rres == 0) {
        func_0055E6A0(&id, &ja);
        CnetSys_w.lobby[id - 1].id = id;
        CnetSys_w.lobby[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
        CnetSys_w.lobby[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0x14);
}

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

/* The server tells how many users a room has. */
void func_0055A730(void) {
    u16 id;
    u16 ja;

    if (CnetSys_w.rres == 0) {
        func_0055E6A0(&id, &ja);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].ja = ja;
        CnetSys_w.last_id = id;
        CnetSys_w.last_ja = ja;
        CnetSys_w.room[id - 1].flags |= 1;
    }
    _cnet_Return_CallBack(0x19);
}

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

/* A burst request's result: 1 done, 2 failed. */
void func_0055C7E0(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[2].res = 1;
        return;
    }
    CnetSys_w.burst[2].res = 2;
}

void func_0055EFB0();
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
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceJoinUser(GV(0, 1), arg0);
        return slot;
    }
    return -1;
}

// src: MH1 0x005A3EB0
int cnLBS_Read_PlazaStatus(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceStatus(GV(0, 1), arg0);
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
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(GV(0, 1), arg0);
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
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceStatus(GV(1, 2), arg0);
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
    int cmd = SetSendCommand(&send_work, GV(0x96, 0xB7)) & 0xFFFF;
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
    int cmd = SetSendCommand(&send_work, GV(0x86, 0x87)) & 0xFFFF;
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
    _cnet_Return_CallBack(MH2V(GV(0xD, 0xF), 0x9));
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

// src: MH1 0x005F2AC0 (the code of MH1's BsPosterQuit; calls func_0056CAD0)
void func_00561BF0(void) {
    func_0056CAD0(1);
}

void func_1B6F00();

/* The same code as _cnet_RecvFromLbs_NoticeRoomCommer, other symbols. */
void func_0058D450(void) {
    func_1B6F00(2);
}

/* A burst request's result: 1 done, 2 failed. */
void func_005D1300(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[11].res = 1;
        return;
    }
    CnetSys_w.burst[11].res = 2;
}
