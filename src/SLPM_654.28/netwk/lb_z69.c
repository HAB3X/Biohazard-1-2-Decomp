/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z69.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_f.h"


// src: MH1 0x005FE1D0 (the code of MH1's tagAct_046; calls Html_PopFont)
s32 func_0057EDF0(int arg0, int arg1) {
    tagoutprintf4(arg1);
    Html_PopFont();
    return 0;
}

// src: MH1 0x005FE1D0
s32 tagAct_046(int arg0, int arg1) {
    tagoutprintf3(arg1);
    Init_Image();
    return 0;
}
