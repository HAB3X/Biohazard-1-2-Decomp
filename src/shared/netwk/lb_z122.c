/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z122.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x005FDDC0
s32 tagAct_110(int arg0) {
    char sp10[0x100];
    int temp_v1;

    get_tag_in_parameter(arg0, sp10, 0x100);
    temp_v1 = bsw;
    if ((F(s8, temp_v1, 0x186) == 0) && (F(u8, temp_v1, 0xE96B) == 0)) {
        stockBaseURL(sp10);
    }
    return 0;
}
