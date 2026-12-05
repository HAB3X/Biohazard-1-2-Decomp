/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define SetSendData32 SetSendData8
#define __cnet_SetEntryFloorInfo __cnet_ClearEntryFloorInfo
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;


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

// src: MH1 0x005A2A20
void _cnet_RecvFromLbs_NoticeMailMessage(void) {
    __cnet_Recv_MailMessage();
    _cnetEvent_JumpCallBack(3, 0);
}

int cnLBS_SendMessage(int arg0, int arg1);

void cnLBS_Get_RecvMessage(char *a, char *b, char *c);

void _cnet_RecvFromLbs_AnswerSendMail(void);

int __cnet_SendReq_SendMail(int arg0, int arg1);

void __cnet_Recv_MailMessage(void);

int cnLBS_SerchUserPlace(int arg0, int arg1);

void cnLBS_Get_SerchUserPlace(u16 *arg0, u16 *arg1, u16 *arg2, u8 *arg3);

void cnLBS_Get_SerchUserPlaceMessage(char *d);

void _cnet_RecvFromLbs_AnswerSearchUser(void);

int __cnet_SendReq_SearchUser(int arg0);

void __cnet_Recv_SearchUser(void);

void _cnet_RecvFromLbs_RequestAdminMessage(void);

void cnLBS_AnswerAdminMessage(void);

int cnLBS_ConditionSearchUser();

int cnLBS_Get_ConditionSearchUser(void **arg0);

int __cnet_SendReq_ConditionSearchUser(CNET_COND c);

int __cnet_Send_ConditionSearchUserCertify(int arg0);

void _cnet_RecvFromLbs_AnswerConditionSearchUser(void);

int cnLBS_RegistPersonalData();

int cnLBS_RequestPersonalDataChange(int arg0);

int __cnet_SendReq_PersonalDataChange(void);

void _cnet_RecvFromLbs_AnswerPersonalDataChange(void);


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

void _cnet_RecvFromLbs_AnswerPersonalDataRegisted(void);

void _cnet_CallBack_Result_PersonalDataChange(CNET_RES res);

void __cnet_bgProg_RegistPersonalData(void);

void __cnet_KeepEntryFloorInfo();

void __cnet_ClearEntryFloorInfo(int kind);

void __cnet_SetEntryFloorInfo(int kind);

int cnLBS_Read_PlazaAllocation(int unused, int val, int cb);

int cnLBS_Read_PlazaCount(int arg0);

int cnLBS_Get_PlazaCount(u16 *arg0);

void _cnet_RecvFromLbs_AnswerPlazaNumOfPlaza(void);

int cnLBS_Read_PlazaName(int arg0, int arg1);

int cnLBS_Get_PlazaName();

void _cnet_RecvFromLbs_AnswerPlazaName(void);

// src: MH1 0x005A3DB0
int cnLBS_Read_PlazaJoinUser(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceJoinUser(GV(0, 1), arg0);
        return slot;
    }
    return -1;
}

int cnLBS_Get_mhPlazaJoinUser();

void _cnet_RecvFromLbs_BothPlazaJoinUser(void);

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

void _cnet_RecvFromLbs_BothPlazaStatus(void);


// src: MH1 0x005A3FF0
int cnLBS_Read_PlazaExplain(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(GV(0, 1), arg0);
        return slot;
    }
    return -1;
}

void _cnet_RecvFromLbs_BothPlazaExplain(void);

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

void _cnet_RecvFromLbs_AnswerLobbyName(void);

// src: MH1 0x005A4540
int cnLBS_Read_LobbyJoinUser(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceJoinUser(1, arg0);
        return slot;
    }
    return -1;
}

int cnLBS_Get_mhLobbyJoinUser();

void _cnet_RecvFromLbs_BothLobbyJoinUser(void);

// src: MH1 0x005A4640
int cnLBS_Read_LobbyStatus(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceStatus(GV(1, 2), arg0);
        return slot;
    }
    return -1;
}

int cnLBS_Get_LobbyStatus(int idx, u8 *d);

void _cnet_RecvFromLbs_BothLobbyStatus(void);

int cnLBS_Read_LobbyExplain(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerLobbyExplain(void);

int cnLBS_LobbyEntry();


// src: MH1 0x005A4930
void _cnet_RecvFromLbs_AnswerLobbyEntry(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(1);
    }
    _cnet_Return_CallBack(0);
}

int cnLBS_LobbyExit(int arg0);

void _cnet_RecvFromLbs_AnswerLobbyExit(void);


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

int cnLBS_Read_RoomCount(int arg0);

int cnLBS_Get_RoomCount(u16 *arg0);

void _cnet_RecvFromLbs_AnswerRoomNumOfRoom(void);

int cnLBS_Read_RoomJoinUser(int arg0, int arg1);

int cnLBS_Get_mhRoomJoinUser();

void _cnet_RecvFromLbs_BothRoomJoinUser(void);

int cnLBS_Read_RoomStatus(int arg0, int arg1);

int cnLBS_Get_RoomStatus(int idx, u8 *d);

void _cnet_RecvFromLbs_BothRoomStatus(void);

// src: MH1 0x005A4D90
int cnLBS_Read_RoomName(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceName(2, arg0);
        return slot;
    }
    return -1;
}

int cnLBS_Get_RoomName();

void _cnet_RecvFromLbs_BothRoomName(void);

// src: MH1 0x005A4F10
int cnLBS_Read_RoomExplain(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg1);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_PieceExplain(2, arg0);
        return slot;
    }
    return -1;
}

int cnLBS_Get_RoomExplain();

void _cnet_RecvFromLbs_BothRoomExplain(void);

int cnLBS_Read_RoomJoinInfo(int arg0, int arg1);

int cnLBS_Get_RoomJoinInfo();

int __cnet_SendReq_RoomJoinInfo(int arg0);

void _cnet_RecvFromLbs_BothRoomJoinInfo(void);

int cnLBS_RoomCreate();


// src: MH1 0x005A5320
void _cnet_RecvFromLbs_AnswerRoomCreate(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_SetEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

int cnLBS_Set_RoomRule();

int cnLBS_Set_RoomRuleFinish(int arg0);

int cnLBS_RoomEntry();

void _cnet_RecvFromLbs_AnswerRoomEntry(void);

int cnLBS_RoomExit(int arg0);

int cnLBS_Read_RoomProperty(int arg0, int arg1);

int cnLBS_Get_RoomProperty(int idx, int *d);

int __cnet_SendReq_RoomProperty(int arg0);

void _cnet_RecvFromLbs_BothRoomProperty(void);

int cnLBS_Set_RoomProperty(int arg0, int arg1);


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

int cnLBS_Get_RoomLeaveUser(CNET_B5C *d);


// src: MH1 0x005A5880
void _cnet_RecvFromLbs_NoticeRoomCommer(void) {
    _sub_InOutRoomMember(2);
}


// src: MH1 0x005A5890
void _cnet_RecvFromLbs_NoticeRoomLeaver(void) {
    _sub_InOutRoomMember(3);
}

void _sub_InOutRoomMember();

void _sub_ReceiveJoinUser();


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

int cnLBS_Read_RoomRuleCount(int arg0, int arg1);

int cnLBS_Read_RoomNamePermission(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerRoomNamePermission(void);

int __cnet_SendReq_RoomNamePermission(int arg0);

int cnLBS_Read_RoomPasswordPermission(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerRoomPasswordPermission(void);

int __cnet_SendReq_RoomPasswordPermission(int arg0);

int cnLBS_Read_RoomPasswordInfo(int arg0, int arg1);

int cnLBS_Get_RoomPasswordInfo(int idx, u8 *d);


// src: MH1 0x005A5EE0
int __cnet_SendReq_RoomPasswordInfo(int arg0) {
    int cmd = SetSendCommand(&send_work, GV(0x86, 0x87)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

void _cnet_RecvFromLbs_BothRoomPasswordInfo(void);

int cnLBS_Read_RoomMemberList();

int cnLBS_Get_RoomMemberList();

int __cnet_SendReq_RoomMember(int arg0);


// src: MH1 0x005A6150
void _cnet_RecvFromLbs_AnswerRoomMember(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_SearchUser();
    }
    _cnet_Return_CallBack(0);
}

void __cnet_Recv_SearchUser(void);

void _cnet_RecvFromLbs_AnswerAppointJump(void);

int cnLBS_TopPageJump(int arg0);


// src: MH1 0x005A6290
void _cnet_RecvFromLbs_AnswerTopPageJump(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_ClearEntryFloorInfo(0);
        __cnet_ClearEntryFloorInfo(1);
        __cnet_ClearEntryFloorInfo(2);
    }
    _cnet_Return_CallBack(0);
}

int __cnet_SendReq_TopPageJump(void);

int cnLBS_Read_RoomRuleCaption(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoiceCount(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleNow(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoicePermission(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoiceName(int arg0, int arg1, int arg2, int arg3);

int cnLBS_Read_RoomRuleChoiceControl(int arg0, int arg1, int arg2, int arg3);

int cnetGet_Room_LastRecvNumber(u16 *arg0);

int cnLBS_Get_RoomRuleAllocation();


// src: MH1 0x005A66D0
void _cnet_RecvFromLbs_BothGameJoin(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_GameJoin();
    }
    _cnet_Return_CallBack(MH2V(GV(0xD, 0xF), 0x9));
}

void _cnet_RecvFromLbs_AnswerRoomNumOfRule(void);

void _cnet_RecvFromLbs_AnswerRuleListHeadWord(void);

void _cnet_RecvFromLbs_AnswerRuleListPermission(void);

void _cnet_RecvFromLbs_AnswerRuleListNow(void);

void _cnet_RecvFromLbs_AnswerRuleListNumOf(void);

void _cnet_RecvFromLbs_AnswerRuleListName(void);

void _cnet_RecvFromLbs_AnswerRuleControl(void);

void _cnet_RecvFromLbs_AnswerRoomSetName(void);

void _cnet_RecvFromLbs_AnswerRoomSetRule(void);

void _cnet_RecvFromLbs_AnswerRoomSetFinish(void);

void _cnet_RecvFromLbs_BothRoomExit(void);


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

void _cnet_RecvFromLbs_AnswerRoomRestTime(void);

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
// src: MH1 0x005F2AC0 (the code of MH1's BsPosterQuit; calls func_0056CAD0)
void func_00561990(void) {
    func_0056CAD0(1);
}

void func_0056CAD0();
// src: MH1 0x005F2AC0 (the code of MH1's BsPosterQuit; calls func_0056CAD0)
void func_00561BF0(void) {
    func_0056CAD0(1);
}

