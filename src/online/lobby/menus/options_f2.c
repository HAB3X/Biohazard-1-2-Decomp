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

/* cnLBS_Answer_PatchFinish: tells the lobby server that an update to the game (a "patch") has finished downloading
   (cnLBS: lobby server request).
   In: one value, not used. Out: always 0. Runs once a patch is in (step 4 of the patch screen, LobbyPatch_RunStep).
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 cnLBS_Answer_PatchFinish(s32 unused) {
    __cnet_Send_PatchFinish();
    return 0;
}

/* tagAct_140: handles the closing ">" of an <INPUT ...> tag in a lobby web page: the input box is complete, so it is
   added to the page's layout (tagAct: web page, handle HTML tag). Out: always 0. (140 is the tag's number in the
   web page reader's table of tag handlers, which lists this function: the reader runs it when it meets that tag.)
   Name: from Monster Hunter 1's symbols.
   Games: File 2 only.
   Versions: Japanese. */
s32 tagAct_140(u8 **cur, u8 *text) {
    Layout_InputEnd();
    return 0;
}
