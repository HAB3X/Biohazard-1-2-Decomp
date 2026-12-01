/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define SetSendData32 SetSendData8
#define __cnet_Recv_MemberSub func_0055EFB0
#define __cnet_Recv_RoomMember func_0055EF70
#define __cnet_SendReq_RoomMember __cnet_SendReq_RoomPasswordInfo
#define __cnet_SendReq_RuleControl __cnet_SendSet_ChatBinaryTU
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;


void _cnet_RecvFromLbs_NoticeMailMessage(void);


int cnLBS_SendMessage(int arg0, int arg1);


void cnLBS_Get_RecvMessage(char *a, char *b, char *c);


void _cnet_RecvFromLbs_AnswerSendMail(void);


/* Outbreak's value: 0xE6 (source: MH2V(GV(0xF1, 0x11A), 0x148)) */
// src: MH1 0x005A2B50
int __cnet_SendReq_SendMail(int arg0, int arg1) {
    int cmd = SetSendCommand(&send_work, 0xE6) & 0xFFFF;
    SetSendStringData2(&send_work, arg0, 6);
    SetSendStringData2(&send_work, arg1, strlen(arg1) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}


void __cnet_Recv_MailMessage(void);


int cnLBS_SerchUserPlace(int arg0, int arg1);


void cnLBS_Get_SerchUserPlace(u16 *arg0, u16 *arg1, u16 *arg2, u8 *arg3);


void cnLBS_Get_SerchUserPlaceMessage(char *d);

void _cnet_RecvFromLbs_AnswerSearchUser(void);


/* Outbreak's value: 0xE0 (source: MH2V(GV(0xEA, 0x109), 0x151)) */
// src: MH1 0x005A2D50
int __cnet_SendReq_SearchUser(int arg0) {
    int cmd = SetSendCommand(&send_work, 0xE0) & 0xFFFF;
    SetSendStringData2(&send_work, arg0, MH2V(6, 0xC));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}


void __cnet_Recv_RoomMember(void);



void _cnet_RecvFromLbs_RequestAdminMessage(void);


void cnLBS_AnswerAdminMessage(void);

int cnLBS_ConditionSearchUser();

int cnLBS_Get_ConditionSearchUser(void **arg0);

int __cnet_SendReq_ConditionSearchUser(CNET_COND c);

int __cnet_Send_ConditionSearchUserCertify(int arg0);

void _cnet_RecvFromLbs_AnswerConditionSearchUser(void);


// src: MH1 0x005A3340
int cnLBS_RegistPersonalData(pd, cb)
CNET_PDATA *pd;
int cb; {
    CNET_PDATA tmp;

    tmp = *pd;
    if (CnetSys_w.burst[GV(9, 11)].state == 0) {
        CnetSys_w.pdata = tmp;
        CnetSys_w.burst[GV(9, 11)].cb = (void *)cb;
        CnetSys_w.burst[GV(9, 11)].state = 1;
        CnetSys_w.burst[GV(9, 11)].run = __cnet_bgProg_RegistPersonalData;
        CnetSys_w.burst[GV(9, 11)].x21 = 0;
        return 0;
    }
    return -1;
}

int cnLBS_RequestPersonalDataChange(int arg0);

int __cnet_SendReq_PersonalDataChange(void);

void _cnet_RecvFromLbs_AnswerPersonalDataChange(void);


int cnLBS_Send_PersonalData();



/* Outbreak's value: 0xAF (source: GV(0xB4, 0xD2)) */
// src: MH1 0x005A3570
void __cnet_SendSet_PersonalDataName(void) {
    char *s0 = CnetSys_w.pdata.name;

    SetSendCommand(&send_work, 0xAF);
    SetSendEncodeStringData(&send_work, s0, strlen(s0) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


/* Outbreak's value: 0xB0 (source: GV(0xB5, 0xD3)) */
// src: MH1 0x005A35E0
void __cnet_SendSet_PersonalDataZip(void) {
    char *s0 = CnetSys_w.pdata.name;

    SetSendCommand(&send_work, 0xB0);
    SetSendEncodeStringData(&send_work, s0 + 0x41, strlen(s0 + 0x41) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


/* Outbreak's value: 0xB1 (source: GV(0xB6, 0xD4)) */
// src: MH1 0x005A3650
void __cnet_SendSet_PersonalDataAddress(void) {
    char *s0 = CnetSys_w.pdata.name;

    SetSendCommand(&send_work, 0xB1);
    SetSendEncodeStringData(&send_work, s0 + 0x4C, strlen(s0 + 0x4C) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


/* Outbreak's value: 0xB2 (source: GV(0xB7, 0xD5)) */
// src: MH1 0x005A36C0
void __cnet_SendSet_PersonalDataTelephone(void) {
    char *s0 = CnetSys_w.pdata.name;

    SetSendCommand(&send_work, 0xB2);
    SetSendEncodeStringData(&send_work, s0 + 0xCD, strlen(s0 + 0xCD) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


/* Outbreak's value: 0xB3 (source: GV(0xB8, 0xD6)) */
// src: MH1 0x005A3730
void __cnet_SendSet_PersonalDataAge(void) {
    SetSendCommand(&send_work, 0xB3);
    SetSendData8(&send_work, CnetSys_w.pdata.age);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


/* Outbreak's value: 0xB4 (source: GV(0xB9, 0xD7)) */
// src: MH1 0x005A3780
void __cnet_SendSet_PersonalDataMailAddress(void) {
    char *s0 = CnetSys_w.pdata.name;

    SetSendCommand(&send_work, 0xB4);
    SetSendEncodeStringData(&send_work, s0 + 0x14F, strlen(s0 + 0x14F) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}


/* Outbreak's value: 0xB5 (source: GV(0xBA, 0xD8)) */
// src: MH1 0x005A37F0
int __cnet_SendReq_PersonalDataRegisted(void) {
    int cmd = SetSendCommand(&send_work, 0xB5) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

void _cnet_RecvFromLbs_AnswerPersonalDataRegisted(void);

void _cnet_CallBack_Result_PersonalDataChange(CNET_RES res);

void __cnet_bgProg_RegistPersonalData(void);


// src: MH1 0x005A39D0
void __cnet_KeepEntryFloorInfo(kind, val)
int kind;
s8 val; {
    switch (kind & 0xFF) {
    case 0:
        CNW(s8, 0x4054) = val;
        break;
    case 1:
        CNW(s8, 0x4055) = val;
        break;
    case 2:
        CNW(s8, 0x4056) = val;
        break;
    }
}


// src: MH1 0x005A3A30
void __cnet_ClearEntryFloorInfo(int kind) {
    switch (kind & 0xFF) {
    case 0:
        CNW(s8, 0x405E) = 0;
        break;
    case 1:
        CNW(s8, 0x405F) = 0;
        break;
    case 2:
        CNW(s8, 0x4060) = 0;
        break;
    }
}


// src: MH1 0x005A3A90
void __cnet_SetEntryFloorInfo(int kind) {
    switch (kind & 0xFF) {
    case 0:
        CNW(u8, 0x405E) = CNW(u8, 0x4054);
        break;
    case 1:
        CNW(u8, 0x405F) = CNW(u8, 0x4055);
        break;
    case 2:
        CNW(u8, 0x4060) = CNW(u8, 0x4056);
        break;
    }
}

int cnLBS_Read_PlazaAllocation(int unused, int val, int cb);

int cnLBS_Read_PlazaCount(int arg0);

int cnLBS_Get_PlazaCount(u16 *arg0);

void _cnet_RecvFromLbs_AnswerPlazaNumOfPlaza(void);

int cnLBS_Read_PlazaName(int arg0, int arg1);

int cnLBS_Get_PlazaName();


// src: MH1 0x005A3CF0
void _cnet_RecvFromLbs_AnswerPlazaName(void) {
    char buf[0x4E];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceName(&id, buf);
        CnetSys_w.plaza[id - 1].id = id;
        strcpy((u8 *)&CnetSys_w + ((id - 1) * 0x164) + CNOE(0x4082), buf);
        CnetSys_w.last_id = id;
        strcpy(CnetSys_w.last_name, buf);
        CnetSys_w.plaza[id - 1].flags |= 4;
    }
    _cnet_Return_CallBack(0xE);
}

int cnLBS_Read_PlazaJoinUser(int arg0, int arg1);

int cnLBS_Get_mhPlazaJoinUser();

void _cnet_RecvFromLbs_BothPlazaJoinUser(void);

int cnLBS_Read_PlazaStatus(int arg0, int arg1);

int cnLBS_Get_PlazaStatus(int idx, u8 *d);


// src: MH1 0x005A3F60
void _cnet_RecvFromLbs_BothPlazaStatus(void) {
    u8 st;
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceStatus(&id, &st);
        CnetSys_w.plaza[id - 1].id = id;
        CnetSys_w.plaza[id - 1].status = st;
        CnetSys_w.last_id = id;
        CnetSys_w.last_status = st;
        CnetSys_w.plaza[id - 1].flags |= 2;
    }
    _cnet_Return_CallBack(0x10);
}


int cnLBS_Read_PlazaExplain(int arg0, int arg1);



// src: MH1 0x005A4070
void _cnet_RecvFromLbs_BothPlazaExplain(void) {
    char buf[0x108];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceExplain(&id, buf);
        CnetSys_w.plaza[id - 1].id = id;
        strcpy((u8 *)&CnetSys_w + ((id - 1) * 0x164) + CNOE(0x40C4), buf);
        CnetSys_w.plaza[id - 1].flags |= 8;
    }
    _cnet_Return_CallBack(GV(0x11, 0x17));
}


int cnLBS_PlazaEntry();


void _cnet_RecvFromLbs_AnswerPlazaEntry(void);


int cnLBS_PlazaExit(int arg0);


void _cnet_RecvFromLbs_AnswerPlazaExit(void);

int cnLBS_Read_LobbyAllocation(int unused, int val, int cb);

int cnLBS_Read_LobbyCount(int arg0);

int cnLBS_Get_LobbyCount(u16 *arg0);

void _cnet_RecvFromLbs_AnswerLobbyNumOfLobby(void);

int cnLBS_Read_LobbyName(int arg0, int arg1);

int cnLBS_Get_LobbyName();


// src: MH1 0x005A4480
void _cnet_RecvFromLbs_AnswerLobbyName(void) {
    char buf[0x4E];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceName(&id, buf);
        CnetSys_w.lobby[id - 1].id = id;
        strcpy((u8 *)&CnetSys_w + ((id - 1) * 0x164) + CNOE(0x4E6A), buf);
        CnetSys_w.last_id = id;
        strcpy(CnetSys_w.last_name, buf);
        CnetSys_w.lobby[id - 1].flags |= 4;
    }
    _cnet_Return_CallBack(0x13);
}

int cnLBS_Read_LobbyJoinUser(int arg0, int arg1);

int cnLBS_Get_mhLobbyJoinUser();

void _cnet_RecvFromLbs_BothLobbyJoinUser(void);

int cnLBS_Read_LobbyStatus(int arg0, int arg1);


int cnLBS_Get_LobbyStatus(int idx, u8 *d);



// src: MH1 0x005A46F0
void _cnet_RecvFromLbs_BothLobbyStatus(void) {
    u8 st;
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceStatus(&id, &st);
        CnetSys_w.lobby[id - 1].id = id;
        CnetSys_w.lobby[id - 1].status = st;
        CnetSys_w.last_id = id;
        CnetSys_w.last_status = st;
        CnetSys_w.lobby[id - 1].flags |= 2;
    }
    _cnet_Return_CallBack(0x15);
}


// src: MH1 0x005A4780
int cnLBS_Read_LobbyExplain(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(1, arg0);
        return slot;
    }
    return -1;
}


// src: MH1 0x005A4800
void _cnet_RecvFromLbs_AnswerLobbyExplain(void) {
    char buf[0x108];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceExplain(&id, buf);
        CnetSys_w.lobby[id - 1].id = id;
        strcpy((u8 *)&CnetSys_w + ((id - 1) * 0x164) + CNOE(0x4EAC), buf);
        CnetSys_w.lobby[id - 1].flags |= 8;
    }
    _cnet_Return_CallBack(0x16);
}


int cnLBS_LobbyEntry();


void _cnet_RecvFromLbs_AnswerLobbyEntry(void);

int cnLBS_LobbyExit(int arg0);

void _cnet_RecvFromLbs_AnswerLobbyExit(void);


int cnLBS_Read_RoomAllocation(int unused, int val, int cb);


int cnLBS_Read_RoomCount(int arg0);

int cnLBS_Get_RoomCount(u16 *arg0);

void _cnet_RecvFromLbs_AnswerRoomNumOfRoom(void);

int cnLBS_Read_RoomJoinUser(int arg0, int arg1);

int cnLBS_Get_mhRoomJoinUser();

void _cnet_RecvFromLbs_BothRoomJoinUser(void);

int cnLBS_Read_RoomStatus(int arg0, int arg1);

int cnLBS_Get_RoomStatus(int idx, u8 *d);


// src: MH1 0x005A4D00
void _cnet_RecvFromLbs_BothRoomStatus(void) {
    u8 st;
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceStatus(&id, &st);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].status = st;
        CnetSys_w.last_id = id;
        CnetSys_w.last_status = st;
        CnetSys_w.room[id - 1].flags |= 2;
    }
    _cnet_Return_CallBack(0x1A);
}

int cnLBS_Read_RoomName(int arg0, int arg1);

int cnLBS_Get_RoomName();


// src: MH1 0x005A4E50
void _cnet_RecvFromLbs_BothRoomName(void) {
    char buf[0x108];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceName(&id, buf);
        CnetSys_w.room[id - 1].id = id;
        strcpy((u8 *)&CnetSys_w + ((id - 1) * 0x164) + CNOE(0x61E2), buf);
        CnetSys_w.last_id = id;
        strcpy(CnetSys_w.last_name, buf);
        CnetSys_w.room[id - 1].flags |= 4;
    }
    _cnet_Return_CallBack(0x18);
}

int cnLBS_Read_RoomExplain(int arg0, int arg1);

int cnLBS_Get_RoomExplain();


// src: MH1 0x005A4FD0
void _cnet_RecvFromLbs_BothRoomExplain(void) {
    char buf[0x108];
    u16 id;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_PieceExplain(&id, buf);
        CnetSys_w.room[id - 1].id = id;
        strcpy((u8 *)&CnetSys_w + ((id - 1) * 0x164) + CNOE(0x6224), buf);
        CnetSys_w.room[id - 1].flags |= 8;
    }
    _cnet_Return_CallBack(0x1B);
}

int cnLBS_Read_RoomJoinInfo(int arg0, int arg1);


// src: MH1 0x005A50F0
int cnLBS_Get_RoomJoinInfo(idx, a, b, c, d, e)
int idx;
u16 *a;
u16 *b;
u16 *c;
u16 *d;
u16 *e; {
    *a = CnetSys_w.room[(u16)idx - 1].ri[0];
    *b = CnetSys_w.room[(u16)idx - 1].ri[1];
    *c = CnetSys_w.room[(u16)idx - 1].ri[2];
    *d = CnetSys_w.room[(u16)idx - 1].ri[3];
    *e = CnetSys_w.room[(u16)idx - 1].ri[4];
    return 0;
}

int __cnet_SendReq_RoomJoinInfo(int arg0);

void _cnet_RecvFromLbs_BothRoomJoinInfo(void);


int cnLBS_RoomCreate();


void _cnet_RecvFromLbs_AnswerRoomCreate(void);

int cnLBS_Set_RoomRule();

int cnLBS_Set_RoomRuleFinish(int arg0);


int cnLBS_RoomEntry();


void _cnet_RecvFromLbs_AnswerRoomEntry(void);

int cnLBS_RoomExit(int arg0);

int cnLBS_Read_RoomProperty(int arg0, int arg1);


// src: MH1 0x005A5610
int cnLBS_Get_RoomProperty(int idx, int *d) {
    *d = CnetSys_w.room[(u16)idx - 1].prop;
    return 0;
}


int __cnet_SendReq_RoomProperty(int arg0);



// src: MH1 0x005A56B0
void _cnet_RecvFromLbs_BothRoomProperty(void) {
    u16 id;
    s32 prop;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_WordLong(&id, &prop);
        CnetSys_w.room[id - 1].id = id;
        CnetSys_w.room[id - 1].prop = prop;
        CnetSys_w.last_id = id;
        CnetSys_w.room[id - 1].flags |= 0x80;
    }
    _cnet_Return_CallBack(GV(0x29, 0x23));
}

int cnLBS_Set_RoomProperty(int arg0, int arg1);


int __cnet_SendReq_SetRoomProperty(int arg0);


void _cnet_RecvFromLbs_AnswerSetRoomProperty(void);


// src: MH1 0x005A5840
int cnLBS_Get_RoomLeaveUser(CNET_B5C *d) {
    *d = CnetSys_w.leave_user;
    return 0;
}


void _cnet_RecvFromLbs_NoticeRoomCommer(void);



void _cnet_RecvFromLbs_NoticeRoomLeaver(void);


void _sub_InOutRoomMember();

void _sub_ReceiveJoinUser();


int cnLBS_Read_RoomRuleAllocation(int val, int cb);


int cnLBS_Read_RoomRuleCount(int arg0, int arg1);

int cnLBS_Read_RoomNamePermission(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerRoomNamePermission(void);

int __cnet_SendReq_RoomNamePermission(int arg0);


int cnLBS_Read_RoomPasswordPermission(int arg0, int arg1);


void _cnet_RecvFromLbs_AnswerRoomPasswordPermission(void);


/* Outbreak's value: 0x56 (source: CNRR(0x57, 0x95)) */
// src: MH1 0x005A5DC0
int __cnet_SendReq_RoomPasswordPermission(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x56) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

int cnLBS_Read_RoomPasswordInfo(int arg0, int arg1);

int cnLBS_Get_RoomPasswordInfo(int idx, u8 *d);


int __cnet_SendReq_RoomPasswordInfo(int arg0);


void _cnet_RecvFromLbs_BothRoomPasswordInfo(void);


/* Outbreak's value: 0x440 (source: MH2V(GV(0x300, 0x3C0), 0x3CC)) */
// src: MH1 0x005A5FD0
int cnLBS_Read_RoomMemberList(arg, cb)
int arg;
int cb; {
    int slot;

    memset(CnetSys_w.room_member, 0, 0x440);
    slot = __cnetSub_Set_BgProcess(1, 0, cb);
    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RoomMember(arg);
        return slot;
    }
    return -1;
}

int cnLBS_Get_RoomMemberList();

int __cnet_SendReq_RoomMember(int arg0);

void _cnet_RecvFromLbs_AnswerRoomMember(void);


/* Outbreak's value: 0x440 (source: GV(0x300, 0x3C0)) */
void __cnet_Recv_RoomMember(void);



// src: MH1 0x005A61D0
void _cnet_RecvFromLbs_AnswerAppointJump(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(0);
        __cnet_SetEntryFloorInfo(1);
        __cnet_SetEntryFloorInfo(2);
        __cnet_Recv_ServerMessage();
    }
    _cnet_Return_CallBack(0);
}

int cnLBS_TopPageJump(int arg0);


void _cnet_RecvFromLbs_AnswerTopPageJump(void);


int __cnet_SendReq_TopPageJump(void);

int cnLBS_Read_RoomRuleCaption(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoiceCount(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleNow(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoicePermission(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoiceName(int arg0, int arg1, int arg2, int arg3);


// src: MH1 0x005A65D0
int cnLBS_Read_RoomRuleChoiceControl(int arg0, int arg1, int arg2, int arg3) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg3);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RuleControl(arg0, arg1, arg2);
        return slot;
    }
    return -1;
}

int cnetGet_Room_LastRecvNumber(u16 *arg0);

int cnLBS_Get_RoomRuleAllocation();


void _cnet_RecvFromLbs_BothGameJoin(void);


void _cnet_RecvFromLbs_AnswerRoomNumOfRule(void);

void _cnet_RecvFromLbs_AnswerRuleListHeadWord(void);


// src: MH1 0x005A67D0
void _cnet_RecvFromLbs_AnswerRuleListPermission(void) {
    u8 n;
    u8 v;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ByteByte(&n, &v);
        CnetSys_w.ruletbl.e[n].perm = v;
        CnetSys_w.ruletbl.e[n].flags |= 8;
    }
    _cnet_Return_CallBack(0);
}


// src: MH1 0x005A6840
void _cnet_RecvFromLbs_AnswerRuleListNow(void) {
    u8 n;
    u8 v;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ByteByte(&n, &v);
        CnetSys_w.ruletbl.e[n].now = v;
        CnetSys_w.ruletbl.e[n].flags |= 2;
    }
    _cnet_Return_CallBack(0);
}


// src: MH1 0x005A68B0
void _cnet_RecvFromLbs_AnswerRuleListNumOf(void) {
    u8 n;
    u8 v;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_ByteByte(&n, &v);
        CnetSys_w.ruletbl.e[n].numof = v;
        CnetSys_w.ruletbl.e[n].flags |= 4;
    }
    _cnet_Return_CallBack(0);
}

void _cnet_RecvFromLbs_AnswerRuleListName(void);

void _cnet_RecvFromLbs_AnswerRuleControl(void);

void _cnet_RecvFromLbs_AnswerRoomSetName(void);

void _cnet_RecvFromLbs_AnswerRoomSetRule(void);

void _cnet_RecvFromLbs_AnswerRoomSetFinish(void);

void _cnet_RecvFromLbs_BothRoomExit(void);


void _cnet_RecvFromLbs_NoticePlazaRemove(void);



void _cnet_RecvFromLbs_NoticeLobbyRemove(void);



void _cnet_RecvFromLbs_NoticeRoomRemove(void);



// src: MH1 0x005A6DE0
void _cnet_RecvFromLbs_AnswerRoomRestTime(void) {
    u16 t;

    if (CnetSys_w.rres == 0) {
        __cnet_Recv_WordWord(&t, CNWP(0x302FE));
    }
    _cnet_Return_CallBack(0);
}


void __cnet_CallBack_Result_Plaza_NumOfPlaza_005A6E20(CNET_RES res);


void _cnet_CallBack_Result_Plaza_PlazaStatus_005A6E60(CNET_RES res);
