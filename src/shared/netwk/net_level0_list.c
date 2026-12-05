/* NETWK.BIN: the lobby server's top level list (plazas).
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level0_list.c.
 * MH2's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
 * Everything else of MH2's file is
 * a declaration here. */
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

s32 LobbyReq_Level0Name(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level0Values(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level0State(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level0Text(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level0Leave(void (*onReply)(NetMsg, NetMsg *));

/* Reads a reply's u16 and the string after it. */
// src: MH2 0x0070BFF0
// src: MH1-SYM lobby 0x005ADD50
void LobbyMsg_ReadU16Str(void *num, void *str) {
    LobbyMsg_GetString(str, LobbyMsg_GetU16(num, gLobbyRecvData));
}

/*
 * Sends 620B as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x0070B7C0 (the code of LobbyReq_Level0Count)
s32 cnLBS_PlazaExit(void (*onReply)(NetMsg, NetMsg *))
{
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_ListCount(0);
        return i;
    }
    return -1;
}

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
