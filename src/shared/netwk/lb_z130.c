/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z130.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x00604200
void set_1byte_lineBuf_nbsp(int arg0, int arg1) {
    int temp_a0;
    int temp_a2;

    temp_a2 = bsw;
    F(s8, (F(s32, temp_a2, 0x1C) + temp_a2), 0x20) = 0x20;
    temp_a0 = bsw;
    F(s32, temp_a0, 0x1C) = (F(s32, temp_a0, 0x1C) + 1);
    F(u16, arg1, 4) = (u16) (F(u16, arg1, 4) + F(u8, bsw, 0x181));
}
