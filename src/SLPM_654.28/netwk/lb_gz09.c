/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_gz09.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;
extern char tr_align_dat[];
extern char tr_valign_dat[];


// src: MH1 0x006010F0
s32 tagAct_341(int arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s8, bsw, 0xF16) = get_input_type(sp10, &tr_align_dat, 0x20);
    return 0;
}


// src: MH1 0x00601150
s32 tagAct_342(int arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s8, bsw, 0xF17) = get_input_type(sp10, &tr_valign_dat, 0x20);
    return 0;
}
