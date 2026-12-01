/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z91.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x00602B90
void ck_line_no_add(void) {
    u16 temp_v1;
    void *temp_a1;

    temp_a1 = bsw;
    temp_v1 = F(u16, temp_a1, 0x188);
    F(u16, temp_a1, 0x188) = (u16) (temp_v1 + 1);
    if (temp_v1 >= 0x3E7) {
        F(u16, bsw, 0x188) = 0x3E7U;
    }
}


// src: MH1 0x00602BC0
void ck_line_no_add2(s32 *arg0) {
    u16 temp_v1;
    void *temp_a2;

    temp_a2 = bsw;
    temp_v1 = F(u16, temp_a2, 0x188);
    F(u16, temp_a2, 0x188) = (u16) (temp_v1 + 1);
    if (temp_v1 >= 0x3E7) {
        F(u16, bsw, 0x188) = 0x3E7U;
        return;
    }
    *arg0 += 4;
}
