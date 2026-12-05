/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_levels_enter.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define NetReq_Alloc __cnetSub_Set_BgProcess
#define gLobbyNet CnetSys_w

#include "mh2/common.h"
#include "mh2/lobby_net.h"

s32 LobbyReq_Level1Enter(u16 id, char *pass, void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_Level1Enter(void);

s32 LobbyReq_Level1Leave(void (*onReply)(NetMsg, NetMsg *));

void LobbyReply_Level1Leave(void);

void LobbyNotify_UserInOut(u8 kind);

void NetList_ReadValues(NetListEntry *list);

/* The entry chosen at levels 0, 1 and 2 while its enter request is out (MH2's LobbyNet.sel). */
extern s8 D_0064FF42[], D_0064FF43[], D_0064FF44[];

/* As these callers see them: the room or entry id is passed as it came. The definitions take int. */
int __cnet_SendReq_PieceEntry(int kind, u16 id);
int __cnet_SendReq_RoomCreate(u16 id);
int __cnet_SendReq_RoomEntry(u16 id, int password);

// src: MH1 0x005A39D0
/* match: static, so that its callers keep values in a2 across the call, as the original does. */
static void __cnet_KeepEntryFloorInfo(s32 levelArg, u16 id) {
    switch (levelArg & 0xFF) {
    case 0:
        D_0064FF42[0] = id;
        break;
    case 1:
        D_0064FF43[0] = id;
        break;
    case 2:
        D_0064FF44[0] = id;
        break;
    }
}

int cnLBS_PlazaEntry(u16 id, int onReply) {
    int slot = NetReq_Alloc(1, 0, (void (*)(NetMsg, NetMsg *))onReply);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceEntry(0, id);
        __cnet_KeepEntryFloorInfo(0, id);
        gLobbyNet.req[slot].seq = seq;
        return slot;
    }
    return -1;
}

int cnLBS_LobbyEntry(u16 id, int onReply) {
    int slot = NetReq_Alloc(1, 0, (void (*)(NetMsg, NetMsg *))onReply);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceEntry(1, id);
        __cnet_KeepEntryFloorInfo(1, id);
        gLobbyNet.req[slot].seq = seq;
        return slot;
    }
    return -1;
}

int cnLBS_RoomCreate(u16 id, int onReply) {
    int slot = NetReq_Alloc(1, 0, (void (*)(NetMsg, NetMsg *))onReply);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_RoomCreate(id);
        __cnet_KeepEntryFloorInfo(2, id);
        gLobbyNet.req[slot].seq = seq;
        return slot;
    }
    return -1;
}

int cnLBS_RoomEntry(u16 id, int password, int onReply) {
    int slot = NetReq_Alloc(1, 0, (void (*)(NetMsg, NetMsg *))onReply);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_RoomEntry(id, password);
        __cnet_KeepEntryFloorInfo(2, id);
        gLobbyNet.req[slot].seq = seq;
        return slot;
    }
    return -1;
}

/* 6209: enters one entry of each level (0 for none); selects them first */
// src: MH2 0x00704430
s32 LobbyReq_EnterLevels(u16 level0Id, u16 level1Id, u16 level2Id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = NetReq_Alloc(1, NULL, onReply);
    if (i != -1) {
        __cnet_KeepEntryFloorInfo(0, level0Id);
        __cnet_KeepEntryFloorInfo(1, level1Id);
        __cnet_KeepEntryFloorInfo(2, level2Id);
        gLobbyNet.req[i].seq = LobbyPkt_EnterLevels(level0Id, level1Id, level2Id);
        return i;
    }
    return -1;
}

s32 LobbyPkt_EnterLevels(u16 level0Id, u16 level1Id, u16 level2Id);

void LobbyReply_EnterLevels(void);

void LobbyReply_LeaveAll(void);

s32 LobbyNet_GetLastId(u16 *id);

void LobbyReply_6202(void);

void LobbyNotify_Level1Kick(void);
