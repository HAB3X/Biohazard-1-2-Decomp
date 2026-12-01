/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z61.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsCur D_0023C094
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
extern u8 * bsCur;
extern u8 * bsSys;


// src: MH1 0x005FD3B0
void ScrollXY(s32 arg0, s32 arg1) {
    void *temp_a0;
    void *temp_a2;

    temp_a2 = bsSys;
    F(s32, temp_a2, 4) = (F(s32, temp_a2, 4) + arg0);
    temp_a0 = bsSys;
    F(s32, temp_a0, 8) = (F(s32, temp_a0, 8) + arg1);
    F(s8, bsCur, 4) = 0;
}
