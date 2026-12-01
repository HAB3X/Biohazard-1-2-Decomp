/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/lb_z68.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z68.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;

s32 func_00580040(int arg0, int arg1);
s32 func_00580070(int arg0, int arg1);
s32 func_005800A0(int arg0, int arg1);
s32 func_005800D0(int arg0, int arg1);
s32 func_005811C0(int arg0, int arg1);

// src: MH1 0x005FDF20
s32 func_00580040(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17E) = 1;
    return 0;
}

// src: MH1 0x005FDF50
s32 func_00580070(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17E) = 0;
    return 0;
}

// src: MH1 0x005FDF20
s32 func_005800A0(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17d) = 1;
    return 0;
}

// src: MH1 0x005FDF50
s32 func_005800D0(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17d) = 0;
    return 0;
}

// src: MH1 0x005FDF50
s32 func_005811C0(int arg0, int arg1) {
    Disp_Send_PullDown(arg1);
    F(s8, bsw, 0x7f0) = 0;
    return 0;
}
