/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s26.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x00605A80
void set_TH_TD_disp_data(s32 arg0, s32 arg1) {
    int temp_a1;

    F(u16, bsw, 0xD8D6) = (u16) F(u16, arg0, 0x28);
    F(u16, bsw, 0xD8D8) = (u16) F(u16, arg0, 0x2A);
    F(s16, bsw, 0xD8D2) = 0;
    F(s16, bsw, 0xD8CE) = 0;
    F(s16, bsw, 0xD8D4) = 0;
    F(s16, bsw, 0xD8D0) = 0;
    temp_a1 = F(u16, arg0, 0x1C);
    F(u16, bsw, 0xD8DC) = temp_a1;
    F(s8, bsw, 0xD8DE) = 0;
    F(s16, bsw, 0x16) = 0;
    F(s16, arg0, 0x3A) = 0;
    F(s16, arg0, 0x3C) = 0;
    if (F(s8, bsw, 0x186) == 0) {
        set_valign_data(arg0, temp_a1);
        set_align_data(arg0);
    }
}
