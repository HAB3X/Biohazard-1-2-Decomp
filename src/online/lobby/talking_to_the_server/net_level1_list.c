/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level1_list.c */
/* NETWK.BIN: the lobby server's list of lobbies: asking for the number of lobbies and for each lobby's name.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_list.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

/* Asks the lobby server how many lobbies there are (command 0x6301). In: onReply, the function to call when the server
   answers. Gives back the number of the waiting request, or -1 when all 128 are in use and nothing was sent. Runs when
   the lobby list is read (__cnet_bgProg_ReadLobbyAllocation).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00703410
s32 cnLBS_Read_LobbyCount(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceCount(1);
        return i;
    }
    return -1;
}

/* Asks the lobby server for the name of one lobby (command 0x6302). In: id, the lobby's number; onReply, the function
   to call when the server answers. Gives back the number of the waiting request, or -1 when all 128 are in use and
   nothing was sent. Runs while the lobby list is read (__cnet_bgProg_ReadLobbyAllocation).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007034E0
s32 cnLBS_Read_LobbyName(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceName(1, id);
        return i;
    }
    return -1;
}
