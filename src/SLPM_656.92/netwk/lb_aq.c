/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/lb_aq.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_aq.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 *bsw;
void tagoutprintf2();

s32 func_00581D60(int arg0, char *buf);
s32 func_00581DD0(int arg0, char *buf);
s32 func_00581E40(int arg0, char *buf);
s32 func_00581EB0(int arg0, char *buf);
s32 func_00581F20(int arg0, char *buf);
s32 func_00581F90(int arg0, char *buf);

// src: MH1 0x005FFD90
s32 func_00581D60(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 60;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581DD0(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 62;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581E40(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 34;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581EB0(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 38;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581F20(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 7;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581F90(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 39;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}
