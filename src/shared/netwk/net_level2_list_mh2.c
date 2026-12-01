/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_list.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyPkt_Level2Color __cnet_SendReq_RoomProperty
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/em.h"
#include "mh2/libc.h"

s32 NetLevel2ListTask_Start(s32 unused, s32 flags, void (*onDone)(NetMsg, NetMsg *));

void NetLevel2ListTask_Run(s32 task);

void NetLevel2ListTask_Steps(NetTask *task);

void NetLevel2ListTask_Done(NetTask *task);

void NetLevel2ListTask_Failed(NetTask *task);

void NetLevel2ListTask_Step0(NetTask *task);

void NetLevel2ListTask_Step1(NetTask *task);

void NetLevel2ListTask_Step2(NetTask *task);

void NetLevel2ListTask_Step3(NetTask *task);

void NetLevel2ListTask_Step4(NetTask *task);

void NetLevel2ListTask_Step5(NetTask *task);

void NetLevel2ListTask_Step1Reply(NetMsg msg, NetMsg *msgRef);

void NetLevel2ListTask_Step4Reply(NetMsg msg, NetMsg *msgRef);

s32 LobbyReq_Level2Count(void (*onReply)(NetMsg, NetMsg *));

s32 NetList2_GetCount(u16 *out);

void LobbyReply_Level2Count(void);

s32 LobbyReq_Level2Values(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList2_GetUsers(u16 id, u16 *userCount, u16 *questUserCount);

void LobbyReply_Level2Values(void);

s32 LobbyReq_Level2State(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList2_GetByte(u16 id, u8 *out);

void LobbyReply_Level2State(void);


/* 6402 for entry id */
// src: MH2 0x00713CB0
s32 LobbyReq_Level2Name(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceJoinUser(2, id);
        return i;
    }
    return -1;
}

s32 NetList2_GetName(u16 id, char *dst);

void LobbyReply_Level2Name(void);

s32 LobbyReq_Level2Text(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList2_GetText(u16 id, char *dst);

void LobbyReply_Level2Text(void);

s32 LobbyReq_Level2Limits(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList2_GetLimits(u16 id, u16 *maxUserCount, u16 *value1, u16 *value2, u16 *value3, u16 *value4);

s32 LobbyPkt_Level2Limits(u16 id);

void LobbyReply_Level2Limits(void);

s32 LobbyReq_Level2Color(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 Net_GetLevel2Color(u16 id, s32 *out);

s32 LobbyPkt_Level2Color(u16 id);

void LobbyReply_Level2Color(void);

s32 LobbyReq_Level2PostedQuest(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 Net_GetLevel2PostedQuest(u16 id, u8 *dst);

s32 LobbyPkt_Level2PostedQuest(u16 id);

void LobbyReply_Level2PostedQuest(void);

s32 LobbyReq_QuestAccept(u32 value, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_QuestAccept(u32 value);

void LobbyReply_QuestAccept(void);

s32 LobbyReq_QuestPost(void *data, u16 n, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_QuestPost(void *data, u16 n);

void LobbyReply_QuestPost(void);
