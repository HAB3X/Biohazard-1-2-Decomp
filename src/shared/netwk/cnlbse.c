/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbse.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

// src: MH1 0x005A83A0
void _cnet_CallBack_Result_RoomSetFinish(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[6].res = 1;
        return;
    }
    CnetSys_w.burst[6].res = 2;
}

void __cnet_bgProg_RoomSetRule(void);

int __cnet_SendReq_PieceCount();

int __cnet_SendReq_PieceName();

int __cnet_SendReq_PieceJoinUser();

int __cnet_SendReq_PieceStatus();

int __cnet_SendReq_PieceExplain();

int __cnet_SendReq_PieceEntry();

int __cnet_SendReq_RoomEntry(int arg0, int arg1);

int __cnet_SendReq_PieceExit();

int __cnet_SendReq_NumOfRule(int arg0);

int __cnet_SendReq_RuleListHeadWord(int arg0, int arg1);

int __cnet_SendReq_RuleNumOfChoice(int arg0, int arg1);

int __cnet_SendReq_RuleListNow(int arg0, int arg1);

int __cnet_SendReq_RuleListPermission(int arg0, int arg1);

int __cnet_SendReq_RuleListName(int arg0, int arg1, int arg2);

int __cnet_SendReq_RuleControl(int arg0, int arg1, int arg2);


// src: MH1 0x005A8FC0
void __cnet_Recv_GameJoin(void) {

}

// src: MH1 0x005A8FD0
void __cnet_Recv_NumOfPiece(u16 *d) {
    GetRecvData16(d, recv_work);
}

void __cnet_Recv_PieceName(void *a, void *b);

void __cnet_Recv_PieceJoinUser(void *a, void *b);

void __cnet_Recv_PieceJoinUserMH(void *a, void *b, void *c);

void __cnet_Recv_PieceStatus(void *a, void *b);

void __cnet_Recv_PieceExplain(void *a, void *b);

void __cnet_Recv_RuleControl(void *a, void *b, void *c);

int __cnet_SendReq_RoomCreate(int arg0);

int __cnet_SendReq_RoomSetName(int arg0);

int __cnet_SendReq_RoomSetPassword(int arg0);

int __cnet_SendReq_RoomSetRule(int arg0, int arg1);

int __cnet_SendReq_RoomSetFinish(void);

void _cnet_RecvFromLbs_AnswerLobbyMatchEntry(void);

void _cnet_RecvFromLbs_AnswerLobbyMatchEntryUser(void);

void _cnet_RecvFromLbs_AnswerAnnexEntry(void);

void _cnet_RecvFromLbs_AnswerAnnexExit(void);

void _cnet_RecvFromLbs_BothAnnexJoinUser(void);

void _cnet_RecvFromLbs_AnswerAnnexMember(void);

void __cnet_Recv_AnnexMember(void);

void _cnet_RecvFromLbs_NoticeAnnexLeaver(void);


void func_0055EED0();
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

int cnLBS_Read_LobbyMemberList();

int cnLBS_Get_LobbyMemberList();

int __cnet_SendReq_LobbyMemberList(int arg0);

void _cnet_RecvFromLbs_AnswerLobbyMember(void);

void __cnet_Recv_LobbyMember(void);

void __cnet_Recv_MemberSub();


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

int cnLBS_Read_MatchEntryJoinUser(int arg0, int arg1);

int cnLBS_Get_MatchEntryJoinUser();

void _cnet_RecvFromLbs_AnswerMatchEntryUser(void);

void _cnet_RecvFromLbs_NoticeMatchEntryUser(void);

int __cnet_SendReq_MatchEntryUser(int arg0);

void _cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList(void);

void _cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList(void);

int __cnet_SendReq_RoomSetExplain(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerRoomSetExplain(void);

int cnLBS_Read_RoomExplainPermission(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerRoomExplainPermission(void);

int __cnet_SendReq_RoomExplainPermission(int arg0);

// src: MH1 0x005A9E70
int cnLBS_Read_TimingValue(int arg0) {
    int slot = __cnetSub_Set_BgProcess(1, 0, arg0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_TimingValue();
        return slot;
    }
    return -1;
}

int cnLBS_Get_TimingValue(int *arg0);

void _cnet_RecvFromLbs_BothTimingValue(void);


// src: MH1 0x005A9F50
int __cnet_SendReq_TimingValue(void) {
    int cmd = SetSendCommand(&send_work, GV(0xD3, 0xF1)) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

int cnLBS_Read_CurrentPlace(int arg0);

int cnLBS_Get_CurrentPlace(s16 *d);

void _cnet_RecvFromLbs_AnswerCurrentPlace(void);

int __cnet_SendReq_CurrentPlace(void);

void cnLBS_Init_LoginLobbyServer(void);

int cnLBS_LoginLobbyServer(CNET_LOGIN cfg, int cb);

int cnLBS_Set_LoginFirstData(CNET_FIRSTDATA *src);

int cnLBS_Send_LoginUserAccount();

u8 cnetGet_Login_NoOfUserAccount(void);

int cnetGet_Login_UserID();

int cnetGet_Login_UserHandle();

int cnetGet_Login_UserMiniData();

int cnetGet_Login_DecideUserID(char *d);

int cnetGet_Login_DecideUserHandle(char *d);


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

void _cnet_RecvFromLbs_AnswerEchoPacket(void);

void _cnet_RecvFromLbs_NoticeUserId(void);

void _cnet_RecvFromLbs_AnswerUserId(void);

// src: MH1 0x005AA790
int cnLBS_Send_UserMiniData(int arg0, int arg1) {
    int slot = __cnetSub_Set_BgProcess(1, 0);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_MiniDataRegist(arg0, arg1);
        return slot;
    }
    return -1;
}

void _cnet_RecvFromLbs_AnswerMiniDataRegist(void);

int cnLBS_Get_NoticeUserMiniData(CNET_B5C *d);

void _cnet_RecvFromLbs_NoticeMiniData(void);

void _cnet_RecvFromLbs_NoticeLoginOk(void);
