/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level1_settings.c */
/* NETWK.BIN: the permission of a room's rule.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_settings.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "capcom/lbnet_proto.h"

int RoomRule_AskEditable(u16 room, int rule); /* the definition takes int */

/* Asks the lobby server whether one of a room's rules may be changed (command 0x6605). In: room, the room's number;
   rule, which rule; done, the function to call when the server answers. Gives back the number of the waiting request,
   or -1 when all 128 are in use and nothing was sent. Runs while a room's rules are read for the room settings screen
   (__cnet_bgProg_ReadRoomRule).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007067F0
int RoomRule_RequestEditable(u16 room, int rule, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = RoomRule_AskEditable(room, rule);
        return slot;
    }
    return -1;
}
