/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z125.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x005FF800
s32 tagAct_304(int arg0) {
    int temp_v1;

    temp_v1 = bsw;
    if (F(u8, temp_v1, 0x1120) != 0) {
        get_tag_in_parameter(arg0, temp_v1 + 0x1128, 0x100);
    }
    return 0;
}
