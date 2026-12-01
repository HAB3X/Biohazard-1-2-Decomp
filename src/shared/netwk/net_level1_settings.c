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

s32 LobbyReq_Level1SetName(char *name, u16 len, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level1SetName(char *src, u16 n);

void LobbyReply_Level1SetName(void);

s32 LobbyReq_Level1SetPass(s8 *src, u16 n, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level1SetPass(s8 *src, u16 n);

void LobbyReply_Level1SetPass(void);

s32 LobbyReq_Level1SetText(s8 *src, u16 n, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level1SetText(s8 *src, u16 n);

void LobbyReply_Level1SetText(void);

s32 LobbyReq_Level1SetColor(s32 value, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level1SetColor(s32 value);

void LobbyReply_Level1SetColor(void);


/*
 * Sends 6318 as a request; onReply gets its reply. Returns the request's
 * slot, -1 if none is free.
 */
// src: MH2 0x007067F0
s32 LobbyReq_Level1SetGroupInfo(u16 value, u8 *bytes, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_Level1SetGroupInfo(value, bytes);
        return i;
    }
    return -1;
}

s32 LobbyPkt_Level1SetGroupInfo(u16 value, u8 *bytes);

void LobbyReply_Level1SetGroupInfo(void);

s32 LobbyReq_Level1SettingsEnd(void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level1SettingsEnd(void);

void LobbyReply_Level1SettingsEnd(void);

s32 LobbyReq_TownClock(void (*onReply)(NetMsg, NetMsg *));

s32 LobbyNet_GetTownClock(NetTownClock *dst);

void LobbyReply_TownClock(void);

s32 LobbyPkt_TownClock(void);

s32 LobbyReq_Level1Kind(u16 value, void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_Level1Kind(void);
