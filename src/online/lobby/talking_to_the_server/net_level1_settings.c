/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level1_settings.c */
/* NETWK.BIN: the permission of a room's rule.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_settings.c. */
#include "capcom/lbnet_proto.h"

int RoomRule_AskEditable(u16 room, int rule); /* the definition takes int */

/* Asks whether one of a room's rules may be changed; onReply gets the answer. Returns the request's slot, -1 if none
   is free.
   File 1 JP/US + File 2 only. */
// src: MH2 0x007067F0
int LobbyReq_Level1SetGroupInfo(u16 room, int rule, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = RoomRule_AskEditable(room, rule);
        return slot;
    }
    return -1;
}
