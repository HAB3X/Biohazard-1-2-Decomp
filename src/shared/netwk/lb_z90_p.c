// cc: mwcps2-3.0b52-030722 -O4,p
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z90.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x00602900
s32 get_center_data(u16 *arg0) {
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 var_a1;
    u16 temp_v0;
    void *temp_v1;

    temp_v1 = bsw;
    var_a1 = 0;
    if (F(u8, temp_v1, 0x14) != 0) {
        temp_v0 = *arg0;
        temp_v1_2 = F(u16, temp_v1, 0x10) - F(u16, temp_v1, 0x12);
        if (temp_v0 < temp_v1_2) {
            temp_v0_2 = temp_v1_2 - temp_v0;
            var_a1 = temp_v0_2 >> 1;
            if (temp_v0_2 < 0) {
                var_a1 = (temp_v0_2 + 1) >> 1;
            }
        }
    }
    return var_a1 & 0xFFFF;
}
