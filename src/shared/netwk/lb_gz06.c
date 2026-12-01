/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_gz06.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_a.h"
extern int bsw;


// src: MH1 0x006000A0
void tagAct_310(void) {
    int temp_a0;
    int temp_s0;
    int temp_v0;
    int temp_v1;

    temp_a0 = bsw;
    temp_v0 = temp_a0 + (F(u16, temp_a0, 0xD894) * 0x5C);
    F(s8, temp_a0, 0x18D) = 0;
    temp_s0 = temp_v0 + 0x24E0;
    DispFontSize(F(u8, temp_v0, 0x252F));
    set_TABLE_data_1st(temp_s0);
    temp_v1 = bsw;
    if (F(s8, temp_v1, 0x186) == 0) {
        pushTableImage(temp_v1 + 0xE10);
    }
    set_TABLE_position(temp_s0);
}
