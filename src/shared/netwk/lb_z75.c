/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z75.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x005FF380
s32 tagAct_183(int arg0, int arg1) {
    tagoutprintf6(arg1);
    F(s16, bsw, 0x8F2) = 4;
    F(s16, bsw, 0x8F4) = 0;
    DISP_HR_LINE(0);
    return 0;
}


// src: MH1 0x005FF3C0
s32 tagAct_062(int arg0, int arg1) {
    tagoutprintf6(arg1);
    F(s16, bsw, 0x8F2) = 4;
    F(s16, bsw, 0x8F4) = 0;
    return 0;
}


// src: MH1 0x005FF400
s32 tagAct_180(int arg0, int arg1) {
    tagoutprintf6(arg1);
    if (F(u16, bsw, 0x8F4) != 0) {
        DISP_HR_LINE(1);
    } else {
        DISP_HR_LINE(0);
    }
    return 0;
}
