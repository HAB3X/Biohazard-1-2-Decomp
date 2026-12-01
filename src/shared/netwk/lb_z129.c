/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z129.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x005FFD20
s32 tagAct_603(int arg0, int arg1) {
    u8 var_v0;
    int temp_v1;

    font_data_clear();
    tagoutprintf3(arg1);
    temp_v1 = bsw;
    var_v0 = F(u8, (F(s16, temp_v1, 0x124) + temp_v1), 0x168);
    if (var_v0 < 7) {
        var_v0 = (var_v0 + 1) & 0xFF;
    }
    F(s8, temp_v1, 0x2D3) = (s8) ((var_v0 & 0xFF) + 0x30);
    F(s8, bsw, 0x2D4) = 0;
    font_data_set();
    return 0;
}
