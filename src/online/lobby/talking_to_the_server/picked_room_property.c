// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > picked_room_property.c */
/* NETWK.BIN: the scenario of the room picked.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_dialog_box.c. The names are
 * MH2's, where they belong to its dialog box. */
#include "capcom/common_9.h"
#include "picked_room_property_decls.h"

/* Gives the scenario of the lobby room the player picked (kept from the lowest byte of the room's settings). The code
   that goes back from the lobby to the offline game reads it. The name is Monster Hunter 2's, where the same code
   belongs to a dialog box; here the value is a scenario's number.
   Name: from Monster Hunter 2's decomp. */
// src: MH2 0x007B18A0
s16 LobbyDialog_GetGrow(void) {
    return gPickedRoomScenario[0];
}
