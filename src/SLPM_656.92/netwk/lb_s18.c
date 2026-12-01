/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/lb_s18.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s18.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern u8 *bsw;

s32 func_00582350(s32 arg0);
s32 func_005832E0(s32 arg0);

// src: MH1 0x00600360
s32 func_00582350(s32 arg0) {
    u8 sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    if (sp10[0] == 0) {
        return 0;
    }
    F(s32, bsw, 0xE0C) = get_numeric_parameter5(sp10);
    return 0;
}

// src: MH1 0x00600360
s32 func_005832E0(s32 arg0) {
    u8 sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    if (sp10[0] == 0) {
        return 0;
    }
    F(s32, bsw, 0xf18) = get_numeric_parameter5(sp10);
    return 0;
}
