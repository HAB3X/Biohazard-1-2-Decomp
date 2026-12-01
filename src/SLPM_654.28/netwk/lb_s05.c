/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s05.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x00600260
s32 tagAct_314(s32 arg0) {
    char sp20[0x108];
    int var_s0;
    int temp_a0;
    int temp_v0;

    var_s0 = 0;
    get_tag_in_parameter(arg0, sp20, 0x100);
    temp_a0 = bsw;
    if (F(s8, temp_a0, 0x186) != -0xA) {
        return 0;
    }
    temp_v0 = BSC(int, temp_a0, F(u16, temp_a0, 0xD894), 0x24E0);
    if (temp_v0 != 0) {
        var_s0 = F(u16, temp_v0, 0x1C);
    }
    F(s16, bsw, 0xE02) = get_numeric_parameter4(sp20, var_s0);
    return 0;
}
