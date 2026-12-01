/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define __cnet_Recv_MemberSub func_0055EFB0
#define cnLBS_Get_LobbyName func_0055A310
#define cnLBS_AnswerAdminMessage func_005604C0
#define __cnet_SendReq_PersonalDataChange func_0055E9B0
#define __cnet_SendReq_RoomJoinInfo func_0055AC80
#define __cnet_Recv_RoomMember func_0055BB50
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

void _cnet_RecvFromLbs_NoticeMailMessage(void);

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


/* Outbreak's value: 0xA2 (source: GV(0xF5, 0x11E)) */
// src: MH1 0x005A2EA0 (the code of MH1's cnLBS_AnswerAdminMessage; sends 0x6914 GAMEDIFF (query))
void func_005604C0(void) {
    SetSendCommand(&send_work, 0xA2);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

int cnLBS_ConditionSearchUser();

int cnLBS_Get_ConditionSearchUser(void **arg0);

int __cnet_SendReq_ConditionSearchUser(CNET_COND c);

int __cnet_Send_ConditionSearchUserCertify(int arg0);

void _cnet_RecvFromLbs_AnswerConditionSearchUser(void);

int cnLBS_RegistPersonalData();

int cnLBS_RequestPersonalDataChange(int arg0);


/* Outbreak's value: 0x6C (source: GV(0xB2, 0xD0)) */
// src: MH1 0x005A3470 (the code of MH1's __cnet_SendReq_PersonalDataChange; sends 0x660C UNKN660C (query))
int func_0055E9B0(void) {
    int cmd = SetSendCommand(&send_work, 0x6C) & 0xFFFF;
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

void _cnet_RecvFromLbs_AnswerPersonalDataChange(void);

int cnLBS_Send_PersonalData();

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

int cnLBS_Read_PlazaJoinUser(int arg0, int arg1);

int cnLBS_Get_mhPlazaJoinUser();

void _cnet_RecvFromLbs_BothPlazaJoinUser(void);

int cnLBS_Read_PlazaStatus(int arg0, int arg1);

int cnLBS_Get_PlazaStatus(int idx, u8 *d);

void _cnet_RecvFromLbs_BothPlazaStatus(void);

int cnLBS_Read_PlazaExplain(int arg0, int arg1);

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

int cnLBS_Read_LobbyJoinUser(int arg0, int arg1);

int cnLBS_Get_mhLobbyJoinUser();

void _cnet_RecvFromLbs_BothLobbyJoinUser(void);

int cnLBS_Read_LobbyStatus(int arg0, int arg1);

int cnLBS_Get_LobbyStatus(int idx, u8 *d);

void _cnet_RecvFromLbs_BothLobbyStatus(void);

int cnLBS_Read_LobbyExplain(int arg0, int arg1);

void _cnet_RecvFromLbs_AnswerLobbyExplain(void);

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

void _cnet_RecvFromLbs_BothRoomStatus(void);

int cnLBS_Read_RoomName(int arg0, int arg1);

int cnLBS_Get_RoomName();

void _cnet_RecvFromLbs_BothRoomName(void);

int cnLBS_Read_RoomExplain(int arg0, int arg1);

int cnLBS_Get_RoomExplain();

void _cnet_RecvFromLbs_BothRoomExplain(void);

int cnLBS_Read_RoomJoinInfo(int arg0, int arg1);

int cnLBS_Get_RoomJoinInfo();


/* Outbreak's value: 0x88 (source: GV(0x8D, 0x8C)) */
// src: MH1 0x005A5170 (the code of MH1's __cnet_SendReq_RoomJoinInfo)
int func_0055AC80(int arg0) {
    int cmd = SetSendCommand(&send_work, 0x88) & 0xFFFF;
    SetSendData16(&send_work, arg0);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

void _cnet_RecvFromLbs_BothRoomJoinInfo(void);

int cnLBS_RoomCreate();

void _cnet_RecvFromLbs_AnswerRoomCreate(void);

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

int __cnet_SendReq_SetRoomProperty(int arg0);

void _cnet_RecvFromLbs_AnswerSetRoomProperty(void);

int cnLBS_Get_RoomLeaveUser(CNET_B5C *d);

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

int __cnet_SendReq_RoomPasswordPermission(int arg0);

int cnLBS_Read_RoomPasswordInfo(int arg0, int arg1);

int cnLBS_Get_RoomPasswordInfo(int idx, u8 *d);

int __cnet_SendReq_RoomPasswordInfo(int arg0);

void _cnet_RecvFromLbs_BothRoomPasswordInfo(void);

int cnLBS_Read_RoomMemberList();

int cnLBS_Get_RoomMemberList();

int __cnet_SendReq_RoomMember(int arg0);

void _cnet_RecvFromLbs_AnswerRoomMember(void);


/* Outbreak's value: 0x440 (source: GV(0x300, 0x3C0)) */
// src: MH1 0x005A6190 (the code of MH1's __cnet_Recv_RoomMember)
void func_0055BB50(void) {
    memset(CnetSys_w.room_member, 0, 0x440);
    __cnet_Recv_MemberSub(&CnetSys_w.n_room_member, CnetSys_w.room_member);
}

void _cnet_RecvFromLbs_AnswerAppointJump(void);

int cnLBS_TopPageJump(int arg0);

void _cnet_RecvFromLbs_AnswerTopPageJump(void);

int __cnet_SendReq_TopPageJump(void);

int cnLBS_Read_RoomRuleCaption(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoiceCount(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleNow(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoicePermission(int arg0, int arg1, int arg2);

int cnLBS_Read_RoomRuleChoiceName(int arg0, int arg1, int arg2, int arg3);

int cnLBS_Read_RoomRuleChoiceControl(int arg0, int arg1, int arg2, int arg3);

int cnetGet_Room_LastRecvNumber(u16 *arg0);

int cnLBS_Get_RoomRuleAllocation();

void _cnet_RecvFromLbs_BothGameJoin(void);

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

void _cnet_RecvFromLbs_NoticePlazaRemove(void);

void _cnet_RecvFromLbs_NoticeLobbyRemove(void);

void _cnet_RecvFromLbs_NoticeRoomRemove(void);

void _cnet_RecvFromLbs_AnswerRoomRestTime(void);

void __cnet_CallBack_Result_Plaza_NumOfPlaza_005A6E20(CNET_RES res);

void _cnet_CallBack_Result_Plaza_PlazaStatus_005A6E60(CNET_RES res);
