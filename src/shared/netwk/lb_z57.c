/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z57.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
extern u8 * bsSys;


// src: MH1 0x005F9440
void historyForward(void) {
    s32 temp_v0;

    if (BsRouteForwardCheck() == 0) {
        To_BodyMain_ActDsp();
        return;
    }
    temp_v0 = BsRouteForward();
    if (temp_v0 == 0) {
        To_BodyMain_ActDsp();
        return;
    }
    F(s8, bsSys, 0x33) = 0;
    SetNextURL(temp_v0);
    To_BodyMain_RcvSrc();
}
