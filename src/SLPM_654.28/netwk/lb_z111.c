/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z111.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern s32 bsw;


// src: MH1 0x005FECC0
s32 tagAct_133(int arg0, int arg1) {
    tagoutprintf6(arg1);
    memset(bsw + 0x101C, 0, 0x101);
    return 0;
}
