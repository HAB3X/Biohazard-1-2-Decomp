/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/lb_z70.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z70.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lobby_f.h"

s32 func_0057FE60(int arg0, int arg1);
s32 func_0057FE80(int arg0, int arg1);
s32 func_00580670(int arg0, int arg1);

// src: MH1 0x005FE580
s32 func_0057FE60(int arg0, int arg1) {
    tagoutprintf4(arg1);
    return 0;
}

// src: MH1 0x005FE580
s32 func_0057FE80(int arg0, int arg1) {
    tagoutprintf4(arg1);
    return 0;
}

// src: MH1 0x005FE580
s32 func_00580670(int arg0, int arg1) {
    tagoutprintf3(arg1);
    return 0;
}
