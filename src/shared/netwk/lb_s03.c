/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s03.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x005FE510
s32 tagAct_061(int arg0, s32 arg1) {
    int temp_a0;

    temp_a0 = bsw;
    if (F(u8, temp_a0, 0xD892) != 0) {
        BSC(s16, temp_a0, F(u16, temp_a0, 0xD894), 0x251E) = 0;
    } else {
        F(s16, temp_a0, 0x12) = 0;
    }
    tagoutprintf6(arg1);
    return 0;
}
