/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z70.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_f.h"


// src: MH1 0x005FE580
s32 tagAct_030(int arg0, int arg1) {
    tagoutprintf3(arg1);
    return 0;
}

s32 tagAct_105(int arg0, int arg1);

s32 tagAct_036(int arg0, int arg1);
