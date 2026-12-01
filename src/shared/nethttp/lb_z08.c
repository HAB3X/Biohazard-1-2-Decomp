/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z08.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_f.h"


// src: MH1 0x005D9C70
void http_test_02(u8 *arg0) {
    s32 temp_v0;

    if (F(s8, arg0, 0x35) != 0) {
        F(s8, arg0, 0x3D) = 0x11;
        F(s8, arg0, 0x3C) = 1;
        F(u8, arg0, 0x40) = 0xBU;
        return;
    }
    temp_v0 = sceHTTPCreate();
    F(s32, arg0, 0x6C) = temp_v0;
    if (temp_v0 == 0) {
        F(s8, arg0, 0x3D) = 2;
        F(s8, arg0, 0x3C) = 1;
        F(u8, arg0, 0x40) = 0xBU;
        return;
    }
    F(u8, arg0, 0x40) = (u8) (F(u8, arg0, 0x40) + 1);
    F(s8, arg0, 0x41) = 0;
}
