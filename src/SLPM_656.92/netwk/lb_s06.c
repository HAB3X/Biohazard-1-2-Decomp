/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/lb_s06.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_s06.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;

s32 func_005828E0(s32 arg0, s32 arg1);
s32 func_00582E20(s32 arg0, s32 arg1);

// src: MH1 0x00600930
s32 func_005828E0(s32 arg0, s32 arg1) {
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

// src: MH1 0x00600930
s32 func_00582E20(s32 arg0, s32 arg1) {
    if (chack_TableTagClose(arg0, arg1, 4) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(u8 *)arg1) = 0;
    init_td_data();
    if (SetTableData(4) < 0) {
        return -1;
    }
    tagAct_340(arg0, arg1);
    return 0;
}
