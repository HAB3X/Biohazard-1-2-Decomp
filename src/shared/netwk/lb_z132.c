/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z132.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x00609300
void lineBuf_print_t(int arg0) {
    int temp_a0;
    int temp_a1;
    int temp_v1;

    temp_a1 = bsw;
    if (F(s32, temp_a1, 0x1C) != 0) {
        F(s16, temp_a1, 0xD8C8) = (s16) (F(u16, temp_a1, 0xD8D2) - F(u16, temp_a1, 0xD8CE));
        temp_v1 = bsw;
        F(s8, (F(s32, temp_v1, 0x1C) + temp_v1), 0x20) = 0;
        Disp_Text_t(arg0, temp_a1);
        temp_a0 = bsw;
        F(u16, temp_a0, 0xD8CE) = (u16) F(u16, temp_a0, 0xD8D2);
        F(s32, bsw, 0x1C) = 0;
        F(s8, bsw, 0x18D) = 0;
    }
}
