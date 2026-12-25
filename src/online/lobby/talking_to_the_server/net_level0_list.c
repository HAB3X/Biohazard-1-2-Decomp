/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level0_list.c */
/* NETWK.BIN: the lobby server's list of plazas: asking for the number of plazas and for each plaza's name.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level0_list.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#define LobbyMsg_GetU8 GetRecvData8
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyRecvData recv_work
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

/* __cnet_Recv_ByteByte: reads two one-byte numbers from the message just received from the lobby server. In: first
   and second, where to put them. Out: the place in the message after them.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0070BFF0
// src: MH1-SYM lobby 0x005ADD90
u8 *__cnet_Recv_ByteByte(void *first, void *second) {
    return LobbyMsg_GetU8(second, LobbyMsg_GetU8(first, gLobbyRecvData));
}

/* cnLBS_Read_PlazaCount: asks the lobby server how many "plazas" (the lobby's top-level areas) there are (server
   request 0x6203) (cnLBS: lobby server request). The answer comes later, so the request takes one of the "waiting for
   the server" slots. In: onReply, the function to call when the server answers. Out: the slot's number, or -1 when
   every slot is taken and nothing was sent.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0070B7C0 (same shape as LobbyReq_Level0Count)
s32 cnLBS_Read_PlazaCount(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceCount(0);
        return i;
    }
    return -1;
}

/* LobbyReq_PlazaName: asks the lobby server for the name of one plaza (the top level of the lobby: Req, request). In:
   id, the plaza's number; onReply, the function to call when the server answers. Out: the slot's number, or -1 when
   every slot is taken and nothing was sent.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x0070C0F0
s32 LobbyReq_PlazaName(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceName(0, id);
        return i;
    }
    return -1;
}
