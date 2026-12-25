/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level1_list.c */
/* NETWK.BIN: the lobby server's list of lobbies: asking for the number of lobbies and for each lobby's name.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_list.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */

/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

/* cnLBS_Read_LobbyCount: asks the lobby server how many lobbies there are (server request 0x6301) (cnLBS: lobby server
   request). The answer comes later, so the request takes one of the "waiting for the server" slots. In: onReply, the
   function to call when the server answers. Out: the slot's number, or -1 when every slot is taken and nothing was
   sent.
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

/* cnLBS_Read_LobbyName: asks the lobby server for the name of one lobby (server request 0x6302) (cnLBS: lobby server
   request). In: id, the lobby's number; onReply, the function to call when the server answers. Out: the slot's number,
   or -1 when every slot is taken and nothing was sent.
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
