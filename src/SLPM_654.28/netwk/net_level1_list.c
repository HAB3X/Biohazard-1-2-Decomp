/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_list.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyPkt_ListCount __cnet_SendReq_PieceExit
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/libc.h"

void __cnet_KeepEntryFloorInfo(s32 levelArg, u16 id);

void NetList_Leave(u8 level);

void NetList_Enter(u8 level);

s32 LobbyNet_GetListReplies(u16 *nReplies);

s32 NetLevel1ListTask_Start(s32 unused, s32 flags, void (*onDone)(NetMsg, NetMsg *));

void NetLevel1ListTask_Run(s32 task);

void NetLevel1ListTask_Steps(NetTask *task);

void NetLevel1ListTask_Done(NetTask *task);

void NetLevel1ListTask_Failed(NetTask *task);

void NetLevel1ListTask_Step0(NetTask *task);

void NetLevel1ListTask_Step1(NetTask *task);

void NetLevel1ListTask_Step2(NetTask *task);

void NetLevel1ListTask_Step3(NetTask *task);

void NetLevel1ListTask_Step4(NetTask *task);

void NetLevel1ListTask_Step5(NetTask *task);

void NetLevel1ListTask_Step1Reply(NetMsg msg, NetMsg *msgRef);

void NetLevel1ListTask_Step4Reply(NetMsg msg, NetMsg *msgRef);


/*
 * Sends 6301 as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x00703410
s32 LobbyReq_Level1Count(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_ListCount(1);
        return i;
    }
    return -1;
}

s32 NetList1_GetCount(u16 *count1);

void LobbyReply_Level1Count(void);

s32 LobbyReq_Level1Name(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetName(u16 id, char *dst);

void LobbyReply_Level1Name(void);

s32 LobbyReq_Level1Values(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetUsers(u16 id, u16 *users, u16 *questUsers);

s32 NetList1_GetMaxUsers(u16 id, u16 *out);

void LobbyReply_Level1Values(void);

s32 LobbyReq_Level1State(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetByte(u16 id, u8 *out);

void LobbyReply_Level1State(void);

s32 LobbyReq_Level1Text(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetText(u16 id, char *dst);

void LobbyReply_Level1Text(void);

s32 LobbyReq_Level1Color(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList1_GetColor(u16 id, s32 *out);

s32 LobbyPkt_Level1Color(u16 id);

void LobbyReply_Level1Color(void);

s32 LobbyReq_630B(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_630B(u16 id);

void LobbyReply_630B(void);

s32 LobbyReq_Level1GroupInfo(u16 id, void (*onReply)(NetMsg, NetMsg *));

extern u8 D_008530C8[];

s32 NetList1_GetGroupInfo(u16 id, u8 *out);

s32 LobbyPkt_Level1GroupInfo(u16 id);

void LobbyReply_Level1GroupInfo(void);
