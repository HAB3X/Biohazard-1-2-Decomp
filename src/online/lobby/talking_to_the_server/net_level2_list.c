/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level2_list.c */
/* NETWK.BIN: leaving a lobby, the number of rooms, and who has entered a room's match.
 * Each function stands alone; read them in any order.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_list.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define LobbyPkt_BeginCmd SetSendCommand
#define LobbyPkt_End SetSendCommandLen
#define LobbyPkt_PutU16 SetSendData16
#define LobbyPkt_Send Write_Socket
#define gLobbyPkt send_work
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

/* Tells the lobby server the player is leaving the lobby they are in (command 0x6408). In: onReply, the function to
   call when the server answers. Gives back the number of the waiting request, or -1 when all 128 are in use and nothing
   was sent. Runs when the player backs out of a lobby after an error (schedule_leave_after_error).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* Asks the lobby server how many rooms the lobby has (command 0x6401). In: onReply, the function to call when the
   server answers. Gives back the number of the waiting request, or -1 when all 128 are in use and nothing was sent.
   Runs when the room list is read (__cnet_bgProg_ReadRoomAllocation).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* __cnet_SendReq_MatchEntryUser: asks the lobby server who has signed up for the game being set up in a room
   (command 0x6412). In: id, the room's number. Out: the message's order number, which pairs the answer with it. Runs
   when the room list or room screen asks (cnLBS_Read_MatchEntryJoinUser).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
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

/* LobbyReq_RoomPlayers: Req stands for request.
   Asks the lobby server how many players are in a room (command 0x6403, through __cnet_SendReq_PieceJoinUser). In: id,
   the room's number; onReply, the function to call when the server answers. Gives back the number of the waiting
   request, or -1 when all 128 are in use and nothing was sent. Runs when the room list or room screen is read or
   refreshed.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00713CB0
s32 LobbyReq_RoomPlayers(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceJoinUser(2, id);
        return i;
    }
    return -1;
}
