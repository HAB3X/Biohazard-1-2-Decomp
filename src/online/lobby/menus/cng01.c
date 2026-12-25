/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > cng01.c */
/* NETWK.BIN: the modal box's closing mark.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng01.c.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cng01_decls.h"

/* request_modal_close_by_id_or_all_marker: asks for a message box to be closed. The online lobby shows its messages
   and questions in boxes (modal boxes: the player must answer or close them before going on), each known by a
   number; the box code closes the named one on its next frame (Widget_ChannelMatches). In: id, the box's number, or
   0x4C to close every box. -1, which the code that opens a box writes here, is no request. Called by every lobby
   screen that closes a message box.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
// src: MH1 0x0022E010
void request_modal_close_by_id_or_all_marker(s8 id) {
    gModalCloseId[0] = id;
}
