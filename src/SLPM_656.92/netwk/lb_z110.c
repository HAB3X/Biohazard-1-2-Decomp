/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/lb_z110.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z110.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern s32 bsw;

s32 func_00580890(void);
s32 func_00581720(void);

// src: MH1 0x005FE7A0
s32 func_00580890(void) {
    memset(bsw + 0x1228, 0, 0x318);
    return 0;
}

// src: MH1 0x005FE7A0
s32 func_00581720(void) {
    memset(bsw + 0x1120, 0, 0x108);
    return 0;
}
