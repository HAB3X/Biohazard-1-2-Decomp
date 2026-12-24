/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > net_level1_settings.c */
/* NETWK.BIN: the permission of a room's rule.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_settings.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/lbnet_proto.h"

int RoomRule_AskEditable(u16 room, int rule); /* the definition takes int */

/* RoomRule_RequestEditable: asks the lobby server whether one of a room's rules may be changed. The answer comes
   later, so the request takes one of the "waiting for the server" slots. In: room, the room's number; rule, which
   rule; done, the function to call when the server answers. Out: the slot's number, or -1 when every slot is taken
   and nothing was sent.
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
