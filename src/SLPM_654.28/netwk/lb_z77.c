/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z77.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern s32 bsw;


// src: MH1 0x005FE6B0
s32 tagAct_104(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xBF6, 0x100);
    check_special_character(bsw + 0xBF6);
    return 0;
}


// src: MH1 0x005FE6F0
s32 tagAct_106(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xCF6, 0x100);
    return 0;
}
