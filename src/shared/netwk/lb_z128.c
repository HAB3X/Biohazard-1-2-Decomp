/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z128.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x00604CC0
void Disp_Title(int arg0) {
    int temp_a1;

    temp_a1 = bsw;
    if ((F(s8, temp_a1, 0x186) == 0) && (F(u8, temp_a1, 0xE96B) == 0)) {
        stockTitle(arg0, temp_a1);
    }
    F(s32, bsw, 4) = 0;
    (*(s8 *)arg0) = 0;
}
