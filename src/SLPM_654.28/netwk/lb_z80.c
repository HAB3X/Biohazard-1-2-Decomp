/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z80.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern s32 bsw;


// src: MH1 0x005FEBE0
s32 tagAct_121(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x193, 0x10);
    return 0;
}


// src: MH1 0x005FEC10
s32 tagAct_122(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1A3, 0x100);
    return 0;
}


// src: MH1 0x005FEC40
s32 tagAct_123(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2A3, 0x10);
    return 0;
}


// src: MH1 0x005FEC70
s32 tagAct_124(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2B3, 0x10);
    return 0;
}
