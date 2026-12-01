/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z95.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 * bsw;


// src: MH1 0x00604990
void input_type_clear(void) {
    memset(bsw + 0x2E4, 0, 0x40C);
    F(s16, bsw, 0x4E8) = 0x100;
    F(s16, bsw, 0x6EE) = 0x1E;
    F(s16, bsw, 0x6EC) = 0x1E;
}
