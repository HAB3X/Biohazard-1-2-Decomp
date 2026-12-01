/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z104.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsSys D_0023C090
#include "mh1/lobby_a.h"
extern s32 bsSys;


// src: MH1 0x005E10B0
void stockBaseURL(s32 arg0) {
    memset(bsSys + 0x13B, 0, 0x100);
    strcpy(bsSys + 0x13B, arg0);
    BsUrlBaseSet(bsSys + 0x13B);
}
