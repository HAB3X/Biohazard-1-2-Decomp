/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_dd10.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 *bsw;
u8 *pullTableImage();
void stockTableOutline();

// src: MH1 0x00607C20
void Disp_TABLE_Line(u8 *o) {
    u8 *w = bsw;
    if (*(s8 *)(w + 0x186) == 0 && *(w + 0xE96B) == 0) {
        u8 *img = pullTableImage();
        u16 y = *(u16 *)(o + 0x2A);
        u16 x = *(u16 *)(o + 0x28);
        stockTableOutline(x, y, (x + *(u16 *)(o + 0x1C)) & 0xFFFF, (y + *(u16 *)(o + 0x1E)) & 0xFFFF, o[0x1A], *(int *)(o + 0x54) & 0xFFFFFFFF, o[0x45], *(int *)(o + 0x58), img);
    }
}
