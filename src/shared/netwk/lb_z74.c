/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z74.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x005FF1D0
s32 tagAct_202(int arg0, int arg1) {
    Disp_Send_PullDown(arg1);
    F(s8, bsw, 0x7F0) = 0;
    return 0;
}


// src: MH1 0x005FF200
s32 tagAct_031(int arg0, int arg1) {
    F(s8, bsw, 0x17F) = 0;
    tagoutprintf3(arg1);
    return 0;
}
