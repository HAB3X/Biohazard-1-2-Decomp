/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/lb_z76.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z76.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern s32 bsw;

s32 func_005806F0(int arg0);
s32 func_005807E0(int arg0);
s32 func_005808C0(int arg0);
s32 func_00580AD0(int arg0);
s32 func_00580BD0(int arg0);
s32 func_00580C00(int arg0);
s32 func_00580C30(int arg0);
s32 func_00580C60(int arg0);
s32 func_00580CF0(int arg0);
s32 func_00580E30(int arg0);
s32 func_00580FA0(int arg0);
s32 func_00581170(int arg0);
s32 func_00581590(int arg0);
s32 func_00581690(int arg0);
s32 func_00582410(int arg0);
s32 func_00583380(int arg0);

// src: MH1 0x005FE600
s32 func_005806F0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xAF6, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_005807E0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xcf6, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_005808C0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1528, 0x10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580AD0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1428, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580BD0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x193, 0x10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580C00(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1a3, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580C30(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2a3, 0x10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580C60(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2b3, 0x10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580CF0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x101c, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580E30(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2e4, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580FA0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x4eb, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00581170(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x7f1, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00581590(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2d3, 0x10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00581690(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x6f0, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00582410(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xe10, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00583380(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xf1c, 0x100);
    return 0;
}
