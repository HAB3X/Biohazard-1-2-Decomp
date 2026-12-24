/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level2_list.c */
/* NETWK.BIN: leaving a lobby, the number of rooms, and who has entered a room's match.
 * Each function stands alone; read them in any order.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_list.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define LobbyPkt_BeginCmd SetSendCommand
#define LobbyPkt_End SetSendCommandLen
#define LobbyPkt_PutU16 SetSendData16
#define LobbyPkt_Send Write_Socket
#define gLobbyPkt send_work
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

/* cnLBS_LobbyExit: lobby server request, lobby exit.
   Tells the lobby server the player is leaving the lobby they are in (server request 0x6408). The
   answer comes later, so the request takes one of the "waiting for the server" slots. In: onReply, the function to
   call when the server answers. Out: the slot's number, or -1 when every slot is taken and nothing was sent.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH2 0x00703410 (same shape as cnLBS_Read_LobbyCount)
s32 cnLBS_LobbyExit(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceExit(1);
        return i;
    }
    return -1;
}

/* cnLBS_Read_RoomCount: lobby server request, read room count.
   Asks the lobby server how many rooms the lobby has (server request 0x6401). In and out as
   cnLBS_LobbyExit.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH2 0x00713970
s32 cnLBS_Read_RoomCount(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceCount(2);
        return i;
    }
    return -1;
}

/* __cnet_SendReq_MatchEntryUser: request to the lobby server, match entry user.
   Asks the lobby server who has joined the game being set up in a room. In: id, the
   room's number. Out: the request's running number, which pairs the answer with it.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH2 0x007142F0
// src: MH1-SYM lobby 0x005A9A80
s32 __cnet_SendReq_MatchEntryUser(u16 id) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_MATCH_ENTRY_USER);
    LobbyPkt_PutU16(&gLobbyPkt, id);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"
#include "net_level2_list_decls.h"

/* LobbyReq_Level2Name: lobby request, level 2 name.
   Asks the lobby server how many players are in a room. In: id, the room's number; onReply, the
   function to call when the server answers. Out: the slot's number, or -1 when every slot is taken and nothing was
   sent. (The name says "name"; by what it sends, it asks for the players in the room.)
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH2 0x00713CB0
s32 LobbyReq_Level2Name(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceJoinUser(2, id);
        return i;
    }
    return -1;
}
