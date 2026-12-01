/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_dd13.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 *bsw;


// src: MH1 0x00604F20
void set_align_data(u8 *arg0) {
    s32 temp_a1;
    s32 temp_t0;
    u16 temp_a3;
    u8 temp_a2_2;
    u8 *temp_a2;
    u16 *tp;

    if (arg0[0x50] & 1) {
        *(s16 *)(arg0 + 0x3A) = 0;
        return;
    }
    temp_a2 = bsw;
    tp = (u16 *)(temp_a2 + (*(u16 *)(temp_a2 + 0x188) * 4) + 0x1540);
    if (*(s8 *)(temp_a2 + 0x186) == 0) {
        *(s16 *)(arg0 + 0x3A) = 0;
        temp_a3 = *tp;
        temp_t0 = *(u16 *)(bsw + 0xD8DC) - *(u16 *)(arg0 + 0x3E);
        if (temp_a3 < temp_t0) {
            temp_a2_2 = arg0[0x4A];
            if (temp_a2_2 == 2 || arg0[0x51] != 0 || arg0[0x1B] == 3) {
                temp_a1 = temp_t0 - temp_a3;
                *(s16 *)(arg0 + 0x3A) = temp_a1 / 2;
            } else if (temp_a2_2 == 3) {
                *(s16 *)(arg0 + 0x3A) = temp_t0 - temp_a3;
            }
        }
    }
}
