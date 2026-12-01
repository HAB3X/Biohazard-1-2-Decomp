/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_users_reply.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"
#include "mh2/libc.h"

s32 LobbyReq_Level1Users(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyNet_GetUser(u16 i, char *id, char *name, u8 *text);

s32 LobbyPkt_Level1Users(u16 id);

void LobbyReply_Level1Users(void);

void LobbyReply_Level1UsersRead(void);

void LobbyMsg_ReadUsers(u8 *count, NetUserRec *out);

void LobbyNotify_Level1UserOut(void);

void LobbyNotify_Level1UserIn(void);

void LobbyReply_6890(void);


/* 6891 */
// src: MH2 0x00705130
s32 LobbyReq_CurrentPlace(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = LobbyPkt_CurrentPlace();
        return i;
    }
    return -1;
}

s32 LobbyNet_GetCurrentPlace(NetCurrentPlace *dst);

void LobbyReply_CurrentPlace(void);

s32 LobbyPkt_CurrentPlace(void);

s32 LobbyReq_Level1Open(u16 id, void (*onReply)(NetMsg, NetMsg *));

s32 LobbyPkt_Level1Open(u16 id);

void LobbyReply_Level1Open(void);
