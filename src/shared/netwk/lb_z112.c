/* NETWK.BIN: the browser's HTML tag actions.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z112.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define bsw D_0023C0A8
#include "common.h"
#include "mh1/lobby_a.h"
extern int bsw;

// src: MH1 0x005FED80
s32 tagAct_132(void) {
    int temp_v1;

    temp_v1 = bsw;
    if ((F(s8, temp_v1, 0x186) == 0) && (F(u8, temp_v1, 0xE96B) == 0)) {
        stockActionURL(temp_v1 + 0x101C, F(u8, temp_v1, 0x111C));
    }
    return 0;
}

// src: MH1 0x005FE1D0 (the same code as tagAct_046, other symbols)
s32 tagAct_034(int arg0, int arg1) {
    tagoutprintf3(arg1);
    input_type_clear();
    return 0;
}
