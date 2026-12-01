/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s11.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x005FF450
s32 tagAct_181(s32 arg0) {
    u16 *pp;
    char sp10[0x108];
    int temp_v0;

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(u16, bsw, 0x8F2) = get_numeric_parameter2(sp10);
    temp_v0 = bsw;
    pp = &F(u16, temp_v0, 0x8F2);
    if (F(u16, temp_v0, 0x8F2) < 4) {
        *pp = 4U;
    }
    return 0;
}


// src: MH1 0x005FF4B0
s32 tagAct_182(s32 arg0) {
    u16 *pp;
    char sp10[0x108];
    int temp_v0;

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(u16, bsw, 0x8F4) = get_numeric_parameter4(sp10, 0);
    temp_v0 = bsw;
    pp = &F(u16, temp_v0, 0x8F4);
    if (F(u16, temp_v0, 0x8F4) < 2) {
        *pp = 2U;
    }
    return 0;
}
