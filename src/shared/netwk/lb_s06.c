/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s06.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x00600850
s32 tagAct_051(s32 arg0, s32 arg1) {
    s32 temp_v0;
    int temp_a0;

    if (chack_TableTagClose(arg0, arg1, 2) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(u8 *)arg1) = 0;
    init_tr_data();
    if (SetTableData(2) < 0) {
        return -1;
    }
    temp_a0 = bsw;
    if (F(s8, temp_a0, 0x186) != -0xA) {
        temp_v0 = BSC(s32, temp_a0, F(u16, temp_a0, 0xD894), 0x24F4);
        if (temp_v0 != 0) {
            (*(int *)arg0) = temp_v0;
            F(s32, bsw, 8) = 2;
            tagAct_320(arg0, arg1);
        }
    }
    return 0;
}


// src: MH1 0x00600930
s32 tagAct_324(s32 arg0, s32 arg1) {
    if (chack_TableTagClose(arg0, arg1, 2) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(u8 *)arg1) = 0;
    init_tr_data();
    if (SetTableData(2) < 0) {
        return -1;
    }
    tagAct_320(arg0, arg1);
    return 0;
}
