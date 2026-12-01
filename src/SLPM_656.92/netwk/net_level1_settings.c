/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/net_level1_settings.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_settings.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w
#include "mh2/common.h"
#include "mh2/item.h"
#include "mh2/scene.h"
#include "mh2/em.h"
#include "mh2/player.h"
#include "mh2/save.h"
#include "mh2/pad.h"
#include "mh2/lobby_net.h"
s32 LobbyPkt_Level1SetGroupInfo(u16 value, u8 *bytes);
s32 __cnet_SendReq_SendMail(u16 value, u8 *bytes);
s32 __cnet_SendSet_MiniDataRegist(u16 value, u8 *bytes);

s32 func_00555FB0(u16 value, u8 *bytes, void (*onReply)(NetMsg, NetMsg *));
s32 func_0055F230(u16 value, u8 *bytes, void (*onReply)(NetMsg, NetMsg *));

/*
 * Sends 6318 as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x007067F0
s32 func_00555FB0(u16 value, u8 *bytes, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendSet_MiniDataRegist(value, bytes);
        return i;
    }
    return -1;
}

/*
 * Sends 6318 as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x007067F0
s32 func_0055F230(u16 value, u8 *bytes, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_SendMail(value, bytes);
        return i;
    }
    return -1;
}
