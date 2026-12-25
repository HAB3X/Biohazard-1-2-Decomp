/* FILE 1 JP/US ONLY | online > lobby > talking to the server > net_patch_f1.c */
/* NETWK.BIN, File 1: the end of a patch download (the same code is in Monster Hunter 2's decomp, mh2-decomp, CC0,
   src/lobby/net_patch.c; the names are Capcom's, from Monster Hunter's symbol table).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "capcom/common_9.h"
#include "capcom/lobby_net.h"


/* cnLBS_Answer_PatchFinish: tells the lobby server that an update to the game (a "patch") has finished downloading
   (cnLBS: lobby server request). It sends command 0x6125. Out: always 0. Runs on the patch screen (LobbyPatch_RunStep).
   Name: from Monster Hunter 1's symbols.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
// src: MH2 0x0070AFB0
// src: MH1-SYM lobby 0x005ACF50
s32 cnLBS_Answer_PatchFinish(void) {
    __cnet_Send_PatchFinish();
    return 0;
}
