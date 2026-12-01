/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z73.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x005FF0E0
s32 tagAct_163(int arg0, s8 *arg1) {
    Option_tag_close_check(arg1);
    F(s8, bsw, 0x7F0) = 1;
    memset(bsw + 0x7F1, 0, 0x101);
    F(s32, bsw, 4) = 0;
    *arg1 = 0;
    return 0;
}


// src: MH1 0x005FF140
s32 tagAct_162(int arg0, int arg1) {
    Option_tag_close_check(arg1);
    F(s8, bsw, 0x7F0) = 1;
    memset(bsw + 0x7F1, 0, 0x101);
    return 0;
}
