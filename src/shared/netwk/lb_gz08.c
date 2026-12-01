/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_gz08.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x00600CE0
s32 tagAct_052(int arg0, int arg1) {
    int temp_a1;

    if (chack_TableTagClose(arg0, arg1, 3) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(s8 *)arg1) = 0;
    init_td_data();
    if (SetTableData(3) < 0) {
        return -1;
    }
    temp_a1 = bsw;
    {
        int k = F(u16, temp_a1, 0xD894) * 0x5C;
        F(s8, (k + temp_a1), 0x252F) = 1;
    }
    DispFontSize(1, temp_a1);
    return 0;
}


// src: MH1 0x00600D80
s32 tagAct_339(s32 arg0, int arg1) {
    int temp_a1;

    if (chack_TableTagClose(arg0, arg1, 3) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(s8 *)arg1) = 0;
    init_td_data();
    if (SetTableData(3) < 0) {
        return -1;
    }
    temp_a1 = bsw;
    {
        int k = F(u16, temp_a1, 0xD894) * 0x5C;
        F(s8, (k + temp_a1), 0x252F) = 1;
    }
    DispFontSize(1, temp_a1);
    tagAct_340(arg0, arg1);
    return 0;
}


// src: MH1 0x00600E40
s32 tagAct_053(int arg0, int arg1) {
    if (chack_TableTagClose(arg0, arg1, 4) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(s8 *)arg1) = 0;
    init_td_data();
    return -(SetTableData(4) < 0);
}


// src: MH1 0x00600EA0
s32 tagAct_349(s32 arg0, int arg1) {
    if (chack_TableTagClose(arg0, arg1, 4) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(s8 *)arg1) = 0;
    init_td_data();
    if (SetTableData(4) < 0) {
        return -1;
    }
    tagAct_340(arg0, arg1);
    return 0;
}
