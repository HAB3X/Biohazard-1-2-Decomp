/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z86.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern s32 bsw;
extern char lit_1389_006677C0[];


// src: MH1 0x005FF510
s32 tagAct_193(void) {
    font_data_clear();
    strcpy(bsw + 0x2D3, &lit_1389_006677C0);
    font_data_set();
    return 0;
}

s32 tagAct_032(int arg0, int arg1);
