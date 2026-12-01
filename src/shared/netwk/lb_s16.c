/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s16.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern u8 *bsw;


// src: MH1 0x005FF230
s32 tagAct_171(s32 arg0) {
    u8 sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (sp10[0] == 0x23) {
        F(s8, bsw, 0x17F) = 1;
        strcpy((bsw + 0x8F6), sp10);
    } else {
        F(s8, bsw, 0x17F) = 2;
        strcpy((bsw + 0x9F6), sp10);
    }
    return 0;
}
