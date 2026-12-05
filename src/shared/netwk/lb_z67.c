/* NETWK.BIN: the browser's HTML tag actions.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z67.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define bsw D_0023C0A8
#include "common.h"
#include "mh1/lobby_f.h"
extern u8 * bsw;
extern char lit_457_006677A0[];
extern char lit_458_006677A8[];

// src: MH1 0x005FDC70
s32 tagAct_001(int arg0, s8 *arg1) {
    F(s32, bsw, 4) = 0;
    *arg1 = 0;
    F(s16, bsw, 0xD8C4) = 0;
    F(s16, bsw, 0xD8C6) = 0;
    F(s16, bsw, 0xD8C0) = 0;
    F(s16, bsw, 0xD8BC) = 0;
    F(s16, bsw, 0xD8C2) = 0;
    F(s16, bsw, 0xD8BE) = 0;
    F(s8, bsw, 0xD8CC) = 0;
    F(s32, bsw, 0x1C) = 0;
    strcpy(bsw + 0x2A3, &lit_457_006677A0);
    strcpy(bsw + 0x2B3, &lit_458_006677A8);
    return 0;
}

// src: MH1 0x005FE580 (the same code as tagAct_030, other symbols)
s32 tagAct_040(int arg0, int arg1) {
    tagoutprintf4(arg1);
    return 0;
}

// src: MH1 0x005FE580 (the same code as tagAct_030, other symbols)
s32 tagAct_047(int arg0, int arg1) {
    tagoutprintf4(arg1);
    return 0;
}

extern u8 *D_0023C0A8;

s32 tagAct_002(void *tag, u8 *out) {
    *(s32 *)(D_0023C0A8 + 4) = 0;
    *out = 0;
    return 0;
}

// src: MH1 0x005FE580 (the same code as tagAct_030, other symbols)
s32 tagAct_210(int arg0, int arg1) {
    Disp_Title(arg1);
    return 0;
}
