/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbse.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define SetSendData8 SetSendData16
#define __cnet_Recv_MemberSub func_0055EFB0
#define __cnet_SendReq_RuleControl LobbyPkt_EnterLevels
#define __cnet_SendReq_RoomSetName func_0055E820
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

void _cnet_CallBack_Result_RoomSetFinish(CNET_RES res);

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


/* Outbreak's value: 0x2D (source: CNRR(0x65, 0xA5)) */
// src: MH1 0x005A8F20 (the code of MH1's __cnet_SendReq_RuleControl; sends 0x6209 EXITAREA (query))
int LobbyPkt_EnterLevels(int arg0, int arg1, int arg2) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x2D, 0x31)) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendData8(&send_work, arg1);
    SetSendData8(&send_work, arg2);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

void __cnet_Recv_GameJoin(void);

void __cnet_Recv_NumOfPiece(u16 *d);

void __cnet_Recv_PieceName(void *a, void *b);

void __cnet_Recv_PieceJoinUser(void *a, void *b);

void __cnet_Recv_PieceJoinUserMH(void *a, void *b, void *c);

void __cnet_Recv_PieceStatus(void *a, void *b);

void __cnet_Recv_PieceExplain(void *a, void *b);

void __cnet_Recv_RuleControl(void *a, void *b, void *c);

int __cnet_SendReq_RoomCreate(int arg0);


/* Outbreak's value: 0x66 (source: CNRR(0x67, 0xA9)) */
// src: MH1 0x005A91F0 (the code of MH1's __cnet_SendReq_RoomSetName)
int func_0055E820(int arg0) {
    int cmd = SetSendCommand(&send_work, BY_GAME(0x66, 0x6A)) & 0xFFFF;
    SetSendStringData2(&send_work, arg0, strlen(arg0) & 0xFFFF);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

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

int cnLBS_Read_TimingValue(int arg0);

int cnLBS_Get_TimingValue(int *arg0);

void _cnet_RecvFromLbs_BothTimingValue(void);

int __cnet_SendReq_TimingValue(void);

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

void _cnet_RecvFromLbs_RequestConnectionPair(void);

void _cnet_RecvFromLbs_RequestFirstData(void);

void _cnet_RecvFromLbs_AnswerEchoPacket(void);

void _cnet_RecvFromLbs_NoticeUserId(void);

void _cnet_RecvFromLbs_AnswerUserId(void);

int cnLBS_Send_UserMiniData(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerMiniDataRegist(void);

int cnLBS_Get_NoticeUserMiniData(CNET_B5C *d);

void _cnet_RecvFromLbs_NoticeMiniData(void);

void _cnet_RecvFromLbs_NoticeLoginOk(void);
