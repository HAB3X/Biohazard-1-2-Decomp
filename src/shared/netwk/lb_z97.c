/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z97.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x00605730
void set_TR_data_1st(u8 *arg0, u8 *arg1) {
    u8 temp_a2;

    if (F(s8, bsw, 0x186) == -0xA) {
        F(u8, arg0, 0x4C) = (u8) F(u8, arg1, 0x4C);
        temp_a2 = F(u8, arg1, 0x4D);
        F(u8, arg1, 0x4D) = (u8) (temp_a2 + 1);
        F(u8, arg0, 0x4D) = temp_a2;
        F(u8, arg0, 0x45) = (u8) F(u8, arg1, 0x45);
        F(u16, arg0, 0x32) = (u16) F(u16, arg1, 0x32);
        F(u16, arg0, 0x30) = (u16) F(u16, arg1, 0x30);
        F(s32, arg0, 0x54) = F(s32, bsw, 0xF18);
        F(u8, arg0, 0x4A) = (u8) F(u8, bsw, 0xF16);
        F(u8, arg0, 0x4B) = (u8) F(u8, bsw, 0xF17);
        F(u8, arg0, 0x46) = (u8) F(u8, arg1, 0x46);
        F(s8, arg0, 0x44) = 0;
        F(s16, arg0, 0x20) = 0;
        F(s16, arg0, 0x1C) = (s16) (F(u16, arg1, 0x1C) - ((F(u8, arg0, 0x45) + F(u16, arg0, 0x32)) * 2));
    }
}

void set_TR_position(u8 *arg0, u8 *arg1);
