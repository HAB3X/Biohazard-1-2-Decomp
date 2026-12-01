/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s12.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x00600120
s32 tagAct_311(s32 arg0) {
    u8 *pp;
    char sp10[0x108];
    u8 temp_v0_2;
    int temp_v0;

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(u8, bsw, 0xDFC) = get_numeric_parameter2(sp10);
    temp_v0 = bsw;
    pp = &F(u8, temp_v0, 0xDFC);
    temp_v0_2 = F(u8, temp_v0, 0xDFC);
    if (temp_v0_2 != 0) {
        *pp = (u8) (temp_v0_2 + 1);
    }
    return 0;
}
