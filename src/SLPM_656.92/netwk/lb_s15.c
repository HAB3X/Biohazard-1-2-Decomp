/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/lb_s15.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s15.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;
extern char D_005E2B60[];
extern char D_005E2BD0[];
extern char tr_align_dat[];

s32 func_00580DF0(s32 arg0);
s32 func_00582A00(s32 arg0);
s32 func_00582A40(s32 arg0);

// src: MH1 0x005FEE00
s32 func_00580DF0(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s8, bsw, 0x4E4) = get_input_type(sp10, D_005E2B60, 72);
    return 0;
}

// src: MH1 0x005FEE00
s32 func_00582A00(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s8, bsw, 0xf16) = get_input_type(sp10, tr_align_dat, 32);
    return 0;
}

// src: MH1 0x005FEE00
s32 func_00582A40(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s8, bsw, 0xf17) = get_input_type(sp10, D_005E2BD0, 32);
    return 0;
}
