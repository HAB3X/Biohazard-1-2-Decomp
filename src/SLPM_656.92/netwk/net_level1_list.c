/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/net_level1_list.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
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

s32 func_00559A50(void (*onReply)(NetMsg, NetMsg *));

/*
 * Sends 6301 as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x00703410
s32 func_00559A50(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_ListCount(1);
        return i;
    }
    return -1;
}
