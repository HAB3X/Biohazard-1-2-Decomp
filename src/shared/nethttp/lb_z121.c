/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z121.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_a.h"


// src: MH1 0x005D9710
s32 HttpTaskPush(int arg0) {
    if (F(s8, arg0, MH2V(0x68, 0x7C)) != 0) {
        memset(arg0, 0, MH2V(0xC0, 0xE4));
    }
    return 0;
}
