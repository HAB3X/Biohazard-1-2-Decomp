/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z115.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x005FF830
s32 tagAct_301(void) {
    s32 temp_a0;
    int temp_v1;

    temp_v1 = bsw;
    if ((F(u8, temp_v1, 0x1120) != 0) && (F(u8, temp_v1, 0xE96B) == 0)) {
        if (F(s8, temp_v1, 0x186) == 0) {
            stockMetaRefresh(F(s32, temp_v1, 0x1124), temp_v1 + 0x1128);
        } else {
            temp_a0 = F(s32, temp_v1, 0x1124);
            if (temp_a0 == 0) {
                stockMetaRefresh(temp_a0, temp_v1 + 0x1128);
            }
        }
    }
    return 0;
}
