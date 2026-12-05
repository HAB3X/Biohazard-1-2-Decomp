/* Switching the texture filter mode through the render state.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/font/fs1_01.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define system_w D_003065A4

#include "mh1/g_alias.h"
#include "mh1/types.h"
#include "mh1/sysw.h"

extern u32 filter_mode_265[2];

void flSetRenderState(int, u32);

// src: MH1 0x00161500
void SetFilterMode(int mode) {
    if (system_w.filter != mode) {
        system_w.filter = mode;
        flSetRenderState(0x63, filter_mode_265[mode]);
    }
}
