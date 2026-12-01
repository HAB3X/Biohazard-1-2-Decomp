/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z92.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x00602E70
s32 tagprintf_cr2(s16 **arg0, s32 arg1) {
    void *temp_a0;
    void *temp_v0;

    temp_a0 = bsw;
    if (F(s8, temp_a0, 0x186) == 1) {
        **arg0 = F(u16, temp_a0, 0xD8C4) + (arg1 & 0xFFFF);
    }
    F(s32, bsw, 0x1C) = 0;
    pos_cr(bsw + 0xD8BC, arg0);
    ck_line_no_add2(arg0);
    set_MAX_Y_SIZE(bsw + 0xD8BC);
    temp_v0 = bsw;
    return (F(u16, temp_v0, 0xD8BC) + (F(u16, temp_v0, 0x12) + F(u16, temp_v0, 0xD8C4))) & 0xFFFF;
}
