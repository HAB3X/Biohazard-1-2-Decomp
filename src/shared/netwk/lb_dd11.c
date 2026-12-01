/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_dd11.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsw D_0023C0A8
#include "mh1/lobby_f.h"
extern u8 *bsw;

u8 *check_upTD_rowspan();
int check_rowspan_sub();
int SetTableData();
void set_TH_TD_data_1st();

// src: MH1 0x00606160
int check_rowspan(void) {
    u8 *var_v0;
    u8 *temp_a0;
    u8 *temp_v0;
    u8 *var_s1;
    s32 var_s0;

    temp_a0 = bsw;
    temp_v0 = (u8 *)(temp_a0 + (*(u16 *)(temp_a0 + 0xD894) * 0x5C));
    var_s0 = *(s32 *)(temp_v0 + 0x24E0);
    var_s1 = temp_v0 + 0x24E0;
    if (var_s0 == 0) {
        return -1;
    }
    var_v0 = check_upTD_rowspan(var_s1);
    if (var_v0 == 0) {
        return 0;
    }
    do {
        if (check_rowspan_sub(var_s1, var_s0, var_v0) < 0) {
            return -1;
        }
        if (SetTableData(4) < 0) {
            return -1;
        }
        temp_a0 = bsw;
        temp_v0 = (u8 *)(temp_a0 + (*(u16 *)(temp_a0 + 0xD894) * 0x5C));
        var_s0 = *(s32 *)(temp_v0 + 0x24E0);
        var_s1 = temp_v0 + 0x24E0;
        if (var_s0 == 0) {
            return -1;
        }
        set_TH_TD_data_1st(var_s1, var_s0);
        var_v0 = check_upTD_rowspan(var_s1);
    } while (var_v0 != 0);
    return 0;
}
