/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsg.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define __cnet_SendReq_MatchRejection func_00560580
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;

void __cnet_Login_Return(void);

void _cnet_RecvFromLbs_RequestTelephoneNumber(void);

void _cnet_RecvFromLbs_RequestPersonalDataRegist(void);

void _cnet_RecvFromLbs_RequestBattleResult(void);

void __cnet_SendAns_BattleResult(void);

void _cnet_RecvFromLbs_AnswerPersonalRecordHeader(void);

void _cnet_RecvFromLbs_AnswerPersonalRecordData(void);

void _cnet_RecvFromLbs_AnswerPersonalRecordVide(void);

void __cnet_SendSet_ConnectionPair(void);

void __cnet_SendSet_FirstData(void);

void __cnet_SendReq_UserID(void);

void __cnet_SendSet_LoginFinish(void);

void __cnet_SendSet_TelephoneNumber(void);

int __cnet_SendSet_MiniDataRegist(int arg0, int arg1);

void __cnet_SendReq_EchoPacket(void);

int __cnet_Recv_UserIDandHandle(void);

int __cnet_Recv_UserID(void);

void cnLBS_Send_ChatMessage(int a, int b);

void cnLBS_Get_ChatMessage(CNET_CHAT *d);

void __cnet_SendSet_ChatMessage(int arg0, int arg1, int arg2);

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

int __cnet_SendSet_ChatBinaryTU(int arg0, int arg1, int arg2);

void _cnet_RecvFromLbs_AnswerChatBinaryTU(void);

void _cnet_RecvFromLbs_NoticeChatBinaryTU(void);

void _cnet_RecvFromLbs_MatchStart(void);

int cnLBS_MatchEntry(int arg0, int arg1);

int __cnet_SendReq_MatchEntry(int arg0);

void _cnet_RecvFromLbs_MatchEntry(void);

int cnLBS_MatchStart(void);

int cnLBS_Read_MatchInfomation(int cb);

void _cnet_RecvFromLbs_MatchJoin(void);

void _cnet_RecvFromLbs_MatchPlSide(void);

#if LBNET_G
#define CN_MATCH_BUSY CnetSys_w.burst[9].state
#else
#define CN_MATCH_BUSY CNW(u8, 0xF34)
#endif

void _cnet_RecvFromLbs_MatchOpponentInfo(void);

void _cnet_RecvFromLbs_MatchOpponentStatus(void);

void _cnet_RecvFromLbs_MatchBattleCode(void);

void _cnet_RecvFromLbs_MatchGameRule(void);

void _cnet_RecvFromLbs_MatchGameServerAddr(void);


// src: MH1 0x005AC860
void __cnet_Return_MatchInformation(CNET_RES res) {
    if (res.val == -1) {
        __cnet_SendReq_MatchRejection(res.val);
    }
    if (CnetSys_w.burst[GV(7, 9)].cb != 0) {
        CnetSys_w.burst[GV(7, 9)].state = 0;
        CnetSys_w.burst[GV(7, 9)].x21 = 0;
        CnetSys_w.burst[GV(7, 9)].cb(res, &res);
    }
}

int __cnet_SendReq_MatchJoin(void);

void __cnet_SendReq_MatchPlSide(int arg0);

void __cnet_SendReq_MatchOpponentInfo(int arg0);

void __cnet_SendReq_MatchOpponentStatus(int arg0);

void __cnet_SendReq_MatchGameRule(void);

void __cnet_SendReq_MatchBattleCode(void);

void __cnet_SendReq_MatchMcsIpAddr(void);

int __cnet_SendReq_MatchRejection(void);

int cnLBS_Get_MatchInfomation(CNET_W5D4 *d);

void cnLBS_Get_GameServerAddress(u32 *addr, u16 *port);

void _cnet_RecvFromLbs_NoticePatchStart(void);

void __cnet_Recv_PatchStart(void);

void _cnet_RecvFromLbs_NoticePatchData(void);

void __cnet_Recv_PatchData(void);

void _cnet_RecvFromLbs_ReqestPatchLineCheck(void);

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
