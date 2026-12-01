/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_dd12.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 *bsw;

u8 *check_upTD_rowspan2();
int check_rowspan_sub();
int SetTableData();
void set_TH_TD_data_1st();
void init_td_data();

// src: MH1 0x00606070
int check_rowspan2(u8 *prev, u8 *o) {
    u8 *cell;
    s32 temp_s3;
    u8 *w;
    u8 *c;
    u8 *r;
    for (;;) {
        init_td_data();
        if (SetTableData(4) < 0) {
            return -1;
        }
        w = bsw;
        c = (u8 *)((*(u16 *)(w + 0xD894) * 0x5C) + (int)w);
        cell = c + 0x24E0;
        temp_s3 = *(s32 *)(cell);
        if (temp_s3 == 0) {
            return -1;
        }
        w[0x18D] = 1;
        set_TH_TD_data_1st(cell, temp_s3);
        if (check_rowspan_sub(cell, temp_s3, prev) < 0) {
            return -1;
        }
        r = check_upTD_rowspan2(o);
        prev = r;
        if (r == 0) {
            return 0;
        }
    }
}
