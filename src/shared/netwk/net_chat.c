/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_chat.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"

void LobbyNet_SendChatSay(s32 text, u16 len, u8 option, u8 kind);

void LobbyNet_GetChatMessage(NetChatMessage *dst);

void LobbyPkt_ChatSay(s32 text, u16 len, u8 option, u8 kind);

void LobbyNotify_ChatMessage(void);

void LobbyNet_SendTownMsg(s32 src, u16 n);

void LobbyNet_GetTownMsg(NetTownMsg *dst);

void LobbyPkt_TownMsg(s32 src, u16 n);

void LobbyNotify_TownMsg(void);

s32 LobbyReq_ChatTell(u8 value, void *src, s32 text, u16 n, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_ChatTell(u8 value, void *src, s32 text, u16 n);

void LobbyReply_ChatTell(void);

void LobbyNotify_ChatTellMessage(void);


/*
 * Sends 670D as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x00700FE0
s32 LobbyReq_TownMsgTo(void *src, void *data, u16 n, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_TownMsgTo(src, (s32) data, n);
        return i;
    }
    return -1;
}

s32 LobbyPkt_TownMsgTo(void *src, s32 data, u16 n);

void LobbyReply_TownMsgTo(void);

void LobbyNotify_TownMsgToRecv(void);

void LobbyReply_6181(void);

void LobbyReply_6188(void);
