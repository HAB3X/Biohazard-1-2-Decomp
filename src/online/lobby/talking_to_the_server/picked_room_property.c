// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > talking to the server > picked_room_property.c */
/* NETWK.BIN: the first property byte of the room picked.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_dialog_box.c. The names are
 * MH2's, where they belong to its dialog box.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "picked_room_property_decls.h"

/* LobbyDialog_GetGrow: gives the first setting of the lobby room the player picked (gLobbyDialogGrow; which
   setting it is has not been read yet). The code that goes back from the
   lobby to the offline game reads it. The name is Monster Hunter 2's, where the same code belongs to a dialog box;
   here the value is a room setting.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x007B18A0
s16 LobbyDialog_GetGrow(void) {
    return gLobbyDialogGrow;
}
