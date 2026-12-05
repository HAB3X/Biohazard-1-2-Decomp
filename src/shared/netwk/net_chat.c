/* NETWK.BIN: lobby chat and downloaded data requests.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_chat.c.
 * MH2's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
 * Everything else of MH2's file is
 * a declaration here. */
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"

s32 LobbyReq_ChatTell(u8 value, void *src, s32 text, u16 n, void (*onReply)(NetMsg, NetMsg *));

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

s32 __cnet_SendReq_RuleControl(void *src, s32 data, u16 n);

// src: MH2 0x00700FE0 (the same code as LobbyReq_TownMsgTo, other symbols)
s32 func_0055C010(void *src, void *data, u16 n, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_RuleControl(src, (s32) data, n);
        return i;
    }
    return -1;
}
