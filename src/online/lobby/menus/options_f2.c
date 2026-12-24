/* FILE 2 ONLY | online > lobby > menus > options_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/engine/starting_up/options.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's.
   Games: File 2 only.
   Versions: Japanese. */
#include "cri.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "capcom/html.h"
#include "online_lobby_menus_f2_decls.h"

s32 cnLBS_Answer_PatchFinish(s32 unused);

/* cnLBS_Answer_PatchFinish: lobby server request, answer patch finish.
   Tells the lobby server that an update to the game (a "patch") has finished downloading.
   In: one value, not used. Out: always 0.
   Games: File 2 only.
   Versions: Japanese. */
s32 cnLBS_Answer_PatchFinish(s32 unused) {
    __cnet_Send_PatchFinish();
    return 0;
}

/* tagAct_140: web page, handle HTML tag 140.
   Handles the closing ">" of an <INPUT ...> tag in a lobby web page: the input box is complete, so it is
   added to the page's layout. Out: always 0. (140 is the tag's number in the reader's table.)
   Games: File 2 only.
   Versions: Japanese. */
s32 tagAct_140(u8 **cur, u8 *text) {
    Layout_InputEnd();
    return 0;
}
