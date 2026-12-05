/* NETWK.BIN: the lobby connection's command dispatcher and leaving the lobby.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_net.c.
 * MH2's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
 * Everything else of MH2's file is
 * a declaration here. */
#define gLobbyRecvHdr recv_header
#define gNetHandlers pFunc
#define LobbyMsg_RecvU16 __cnet_Recv_Word
#define LobbyPkt_LobbyLeave __cnet_SendSet_ShutDown
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w
#define gLobbyCmdHi lbs_command_tbl_h
#define gLobbyCmdLo lbs_command_tbl_l
#define gLobbyCmdKind D_005E1340
#define gLobbyCmdFlag lbs_category_tbl
#define gLobbyCmdHandler D_005E1540

#include "mh2/lobby_net.h"
#include "mh2/nethttp.h"
#include "mh2/lobby_connect.h"
#include "netwk_ver.h"

extern void (*gLobbyCmdHandler[])(void);
extern void (*gNetHandlers[])(NetMsg m, NetMsg *pm);

extern LobbyNet gLobbyNet;
extern u8 gLobbyCmdHi[];
extern u8 gLobbyCmdLo[];
extern u8 gLobbyCmdKind[];
extern u8 gLobbyCmdFlag[];
extern LobbyHdr gLobbyRecvHdr;

s32 NetReq_Alloc(u8 state, void (*onTick)(s32), void (*onReply)(NetMsg, NetMsg *));

s32 NetReq_TakeFixed(s32 i, void (*onTick)(s32), void (*onReply)(NetMsg, NetMsg *));

/*
 * Leaves the lobby but keeps the session (6002): before a server switch, a
 * web page or a quest. Returns the request's slot, -1 if none is free.
 */
// src: MH2 0x007188F0 (the code of Lobby_DispatchCommand)
s32 Lobby_DispatchCommand(u16 cmd, s32 kind, u8 flag)
{
    s32 i;
    u16 code;

    for (i = 0; i < BY_GAME(0xF7, 0xFE); i++) {
        code = gLobbyCmdHi[i] << 8;
        code |= gLobbyCmdLo[i];
        if (gLobbyCmdKind[i] != LOBBY_KIND_SEND && cmd == code && gLobbyCmdFlag[i] == flag && gLobbyCmdHandler[i] != NULL) {
            gLobbyCmdHandler[i]();
            return 1;
        }
    }
    return 0;
}

// src: MH2 0x00718B90
s32 LobbyReq_LobbyLeave(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_LobbyLeave();
        return i;
    }
    return -1;
}

s32 LobbyPkt_LobbyLeave(void);

s32 LobbyReq_Logout(void (*onReply)(NetMsg, NetMsg *));

u8 *LobbyMsg_RecvU16(void *dst);

extern u8 gLobbyCmdHi[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdLo[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdKind[LOBBY_CMD_COUNT];
extern u8 gLobbyCmdFlag[LOBBY_CMD_COUNT];
extern void (*gLobbyCmdHandler[LOBBY_CMD_COUNT])(void);
