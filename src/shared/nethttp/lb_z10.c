/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z10.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_f.h"


// src: MH1 0x005DBA60
void http_test_19(u8 *arg0) {
    F(u8, arg0, 0x40) = (u8) (F(u8, arg0, 0x40) + 1);
}


// src: MH1 0x005DBA70
void http_test_20(u8 *arg0) {
    F(s8, arg0, 0x68) = 2;
}
