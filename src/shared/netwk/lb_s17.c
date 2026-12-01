/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s17.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern u8 *bsw;


// src: MH1 0x005FF7C0
s32 tagAct_303(s32 arg0) {
    u8 sp10[0x108];

    if (F(u8, bsw, 0x1120) != 0) {
        get_tag_in_parameter3(arg0, sp10, 0x100);
        F(s32, bsw, 0x1124) = get_numeric_parameter2(sp10);
    }
    return 0;
}
