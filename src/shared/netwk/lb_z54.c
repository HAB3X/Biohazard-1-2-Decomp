/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z54.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsCur D_0023C094
#include "mh1/lobby_f.h"
extern u8 * bsCur;


// src: MH1 0x005F73C0
void BsCsInit(void) {
    F(s8, bsCur, 0) = 1;
    F(s8, bsCur, 1) = 0;
    F(s16, bsCur, 0x10) = 0x96;
    F(s16, bsCur, 0x12) = 0x64;
    F(s32, bsCur, 0x14) = 0;
    F(s32, bsCur, 0x18) = 0;
}
