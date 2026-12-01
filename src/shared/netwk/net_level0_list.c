/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level0_list.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define LobbyPkt_ListCount __cnet_SendReq_PieceExit
#define LobbyMsg_ReadU16Str __cnet_Recv_ByteByte
#define LobbyMsg_GetString GetRecvData8
#define LobbyMsg_GetU16 GetRecvData8
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w
#define gLobbyRecvData recv_work

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/libc.h"

s32 LobbyReq_Level0Name(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetLevel0ListTask_Start(s32 unused, s32 flags, void (*onDone)(NetMsg, NetMsg *));

void NetLevel0ListTask_Run(s32 task);

void NetLevel0ListTask_Steps(NetTask *task);

void NetLevel0ListTask_Done(NetTask *task);

void NetLevel0ListTask_Failed(NetTask *task);

void NetLevel0ListTask_Step0(NetTask *task);

void NetLevel0ListTask_Step1(NetTask *task);

void NetLevel0ListTask_Step2(NetTask *task);

void NetLevel0ListTask_Step3(NetTask *task);

void NetLevel0ListTask_Step4(NetTask *task);

void NetLevel0ListTask_Step5(NetTask *task);

void NetLevel0ListTask_Step1Reply(NetMsg msg, NetMsg *msgRef);

void NetLevel0ListTask_Step4Reply(NetMsg msg, NetMsg *msgRef);


/* 6203 (the count) */
// src: MH2 0x0070B7C0
s32 LobbyReq_Level0Count(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_ListCount(0);
        return i;
    }
    return -1;
}

s32 NetList0_GetCount(u16 *out);

void LobbyReply_Level0Count(void);

s32 LobbyReq_Level0Name(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList0_GetName(u16 id, char *dst);

void LobbyReply_Level0Name(void);

s32 LobbyReq_Level0Values(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList0_GetUsers(u16 id, u16 *users, u16 *questUsers);

s32 NetList0_GetMaxUsers(u16 id, u16 *out);

s32 NetList0_GetValue10(u16 id, u16 *out);

void LobbyReply_Level0Values(void);

s32 LobbyReq_Level0State(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList0_GetByte(u16 id, u8 *out);

void LobbyReply_Level0State(void);

s32 LobbyReq_Level0Text(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 NetList0_GetText(u16 id, char *dst);

void LobbyReply_Level0Text(void);

void LobbyReply_Level0Enter(void);

s32 LobbyReq_Level0Leave(void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_Level0Leave(void);

void LobbyNotify_Level0Kick(void);

void LobbyMsg_ReadU16(void *dst);


/* Reads a reply's u16 and the string after it. */
// src: MH2 0x0070BFF0
// src: MH1-SYM lobby 0x005ADD50
void LobbyMsg_ReadU16Str(void *num, void *str) {
    LobbyMsg_GetString(str, LobbyMsg_GetU16(num, gLobbyRecvData));
}

void LobbyMsg_ReadU16U8b(void *num, void *byte);

void LobbyMsg_ReadU16Str2(void *num, void *str);

void LobbyMsg_ReadU16U8b2(void *num, void *byte);


/*
 * Sends 620B as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x0070C0F0
s32 LobbyReq_Level0Kind(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 req;

    req = NetReq_Alloc(1, 0, onReply);
    if (req != -1) {
        gLobbyNet.req[req].seq = __cnet_SendReq_PieceName(0, id);
        return req;
    }
    return -1;
}

s32 NetList0_GetKind(u16 id, u8 *out);

void LobbyReply_Level0Kind(void);
