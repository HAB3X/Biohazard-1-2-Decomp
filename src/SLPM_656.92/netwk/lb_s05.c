/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/lb_s05.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s05.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;

s32 func_00582270(s32 arg0);
s32 func_00583120(s32 arg0);

// src: MH1 0x00600260
s32 func_00582270(s32 arg0) {
    char sp20[0x108];
    int var_s0;
    int temp_a0;
    int temp_v0;

    var_s0 = 0;
    get_tag_in_parameter(arg0, sp20, 0x100);
    temp_a0 = bsw;
    if (F(s8, temp_a0, 0x186) != -0xA) {
        return 0;
    }
    temp_v0 = BSC(int, temp_a0, F(u16, temp_a0, 0xD894), 0x24E0);
    if (temp_v0 != 0) {
        var_s0 = F(u16, temp_v0, 0x1C);
    }
    F(s16, bsw, 0xE02) = get_numeric_parameter4(sp20, var_s0);
    return 0;
}

// src: MH1 0x00600260
s32 func_00583120(s32 arg0) {
    char sp20[0x108];
    int var_s0;
    int temp_a0;
    int temp_v0;

    var_s0 = 0;
    get_tag_in_parameter(arg0, sp20, 0x100);
    temp_a0 = bsw;
    if (F(s8, temp_a0, 0x186) != -0xA) {
        return 0;
    }
    temp_v0 = BSC(int, temp_a0, F(u16, temp_a0, 0xD894), 0x24E0);
    if (temp_v0 != 0) {
        var_s0 = F(u16, temp_v0, 0x1C);
    }
    F(s16, bsw, 0xf10) = get_numeric_parameter4(sp20, var_s0);
    return 0;
}
