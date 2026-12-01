/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x005FDE10
s32 tagAct_bon(int arg0, s32 arg1) {
    int temp_a1;

    tagoutprintf3(arg1);
    temp_a1 = bsw;
    if (F(u8, temp_a1, 0xD892) != 0) {
        BSC(s8, temp_a1, F(u16, temp_a1, 0xD894), 0x252F) = 1;
    } else {
        F(s8, temp_a1, 0x17C) = 1;
    }
    DispFontSize(1, temp_a1);
    return 0;
}

s32 tagAct_bof(int arg0, s32 arg1);
