/* NETWK.BIN: the lobby server's third level list (rooms).
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_list.c.
 * MH2's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
 * Everything else of MH2's file is
 * a declaration here. */
#define LobbyPkt_ListCount __cnet_SendReq_PieceExit
#define LobbyPkt_Level2Color __cnet_SendReq_RoomProperty
#define LobbyPkt_BeginCmd SetSendCommand
#define LobbyPkt_End SetSendCommandLen
#define LobbyPkt_PutU16 SetSendData16
#define LobbyPkt_Send Write_Socket
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w
#define gLobbyPkt send_work

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/em.h"
#include "mh2/libc.h"

// src: MH2 0x00703410 (the code of LobbyReq_Level1Count)
s32 func_0055A4B0(void (*onReply)(NetMsg, NetMsg *))
{
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceCount(1);
        return i;
    }
    return -1;
}

/* 6401 (the count) */
// src: MH2 0x00713970
s32 LobbyReq_Level2Count(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_ListCount(2);
        return i;
    }
    return -1;
}

s32 LobbyReq_Level2Values(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level2State(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level2Name(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level2Text(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level2Limits(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_Level2Color(u16 id, void (*onReply)(NetMsg, NetMsg *));

/* 650A (entry id) */
// src: MH2 0x007142F0
// src: MH1-SYM lobby 0x005A5640
s32 LobbyPkt_Level2Color(u16 id) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_LEVEL2_COLOR);
    LobbyPkt_PutU16(&gLobbyPkt, id);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

s32 LobbyReq_Level2PostedQuest(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_QuestAccept(u32 value, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyReq_QuestPost(void *data, u16 n, void (*onReply)(NetMsg, NetMsg *));
