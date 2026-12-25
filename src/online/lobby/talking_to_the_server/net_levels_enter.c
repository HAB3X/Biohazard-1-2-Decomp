/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_levels_enter.c */
/* NETWK.BIN: asking the lobby server to let the player into a plaza, a lobby or a room. The lobby has three levels: a
   plaza holds lobbies, a lobby holds rooms, and a room holds the players who will play together. Each request takes a
   background job slot (a place the network code keeps one request while it waits for the server's reply), sends the
   request, notes the id being entered, and returns the slot (-1 when none is free). The done function is called when
   the reply comes. Start at cnLBS_PlazaEntry; the others follow the same pattern.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_levels_enter.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/lbnet.h"
#include "net_levels_enter_decls.h"

/* As these callers see them: the ids are passed as they came. The definitions take int. */
int __cnet_SendReq_AppointJump(u16 plaza, u16 lobby, u16 room);
int __cnet_SendReq_RoomCreate(u16 id);
int __cnet_SendReq_RoomEntry(u16 id, int password);

/* Notes id as the plaza (level 0), lobby (level 1) or room (level 2) the player asked to enter; when the server says
   yes, __cnet_SetEntryFloorInfo makes it the place the player is in. Runs each time the player asks to enter a plaza,
   lobby or room (the requests below).
   Name: from Monster Hunter 1's symbols.
   Code note: kept private to this file (static), so its callers keep a value in the same processor register (a2) across
   the call, as the original does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH1 0x005A39D0
static void __cnet_KeepEntryFloorInfo(s32 level, u16 id) {
    switch (level & 0xFF) {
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

/* Asks the server to let the player into plaza id (request 0x6207) when they pick a plaza from the plaza list. Returns
   the job slot, or -1 when none is free; done gets the reply.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int cnLBS_PlazaEntry(u16 id, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceEntry(0, id);
        __cnet_KeepEntryFloorInfo(0, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* Asks the server to let the player into lobby id (request 0x6305) when they pick a lobby. Returns the job slot, or -1
   when none is free; done gets the reply.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int cnLBS_LobbyEntry(u16 id, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_PieceEntry(1, id);
        __cnet_KeepEntryFloorInfo(1, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* Asks the server to make room id, with the player as its host (request 0x6407), when they choose to make a room.
   Returns the job slot, or -1 when none is free; done gets the reply.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int cnLBS_RoomCreate(u16 id, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_RoomCreate(id);
        __cnet_KeepEntryFloorInfo(2, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* Asks the server to let the player into room id, with the room's password (request 0x6406), when they pick a room.
   Returns the job slot, or -1 when none is free; done gets the reply.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int cnLBS_RoomEntry(u16 id, int password, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);
    u16 seq;

    if (slot != -1) {
        seq = __cnet_SendReq_RoomEntry(id, password);
        __cnet_KeepEntryFloorInfo(2, id);
        CnetSys_w.bg[slot].cmd = seq;
        return slot;
    }
    return -1;
}

/* Asks the server to move the player to a plaza, a lobby and a room in one go (request 0x6209), as when they find a
   friend and go to them, or go back to the plaza. Returns the job slot, or -1 when none is free; done gets the reply.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00704430
int LobbyReq_EnterLevels(u16 plaza, u16 lobby, u16 room, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        __cnet_KeepEntryFloorInfo(0, plaza);
        __cnet_KeepEntryFloorInfo(1, lobby);
        __cnet_KeepEntryFloorInfo(2, room);
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_AppointJump(plaza, lobby, room);
        return slot;
    }
    return -1;
}
