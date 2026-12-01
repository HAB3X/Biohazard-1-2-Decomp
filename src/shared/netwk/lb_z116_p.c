// cc: mwcps2-3.0b52-030722 -O4,p
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z116.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x006018C0
void set_MAX_Y_SIZE(int arg0) {
    s32 temp_a0;
    int temp_a2;

    temp_a2 = bsw;
    if (F(s8, temp_a2, 0x186) == 0) {
        temp_a0 = F(u16, arg0, 0xA) + F(u16, arg0, 6);
        if (F(u16, temp_a2, 0x184) < temp_a0) {
            F(u16, temp_a2, 0x184) = (u16) temp_a0;
        }
    }
}
