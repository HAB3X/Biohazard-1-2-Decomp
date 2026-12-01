/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/lb_z138.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z138.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;
extern char D_005F3250[];
extern char D_005F3260[];

s32 func_00580D20(s32 arg0);
s32 func_00581750(s32 arg0);

// src: MH1 0x005FED30
s32 func_00580D20(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter2(arg0, sp10, 0x100);
    if (strncmp(sp10, &D_005F3250, 4) == 0) {
        F(s8, bsw, 0x111C) = 1;
    }
    return 0;
}

// src: MH1 0x005FED30
s32 func_00581750(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter2(arg0, sp10, 0x100);
    if (strncmp(sp10, &D_005F3260, 7) == 0) {
        F(s8, bsw, 0x1120) = 1;
    }
    return 0;
}
