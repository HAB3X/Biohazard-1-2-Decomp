/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/yn/yn_mc.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"

typedef struct YN_MC {
    u8 _pad0[1];
    s8 state;       /* 0x1 */
    u8 _pad2[3];
    s8 slot;        /* 0x5 */
} YN_MC;

typedef struct MC_W { u8 _pad0[0xA4]; s32 busy; u8 _padA8[0xB4 - 0xA8]; } MC_W;
extern MC_W MemcardWork;
extern char lit_197_00541180[];
extern char lit_230_00541190[];
extern u8 table[];

void McActInit(int);
void McActFormatSet(int);
void McActListSet(int, char *, u8 *);
void McActMain(void);
s32 McActResult(void);

s32 yn_mc_error_conv(s32);

s32 yn_mc_format(YN_MC *w);

// src: MH1 0x0053AFC0
void yn_mc_set_current(YN_MC *w, s8 slot) {
    w->slot = slot;
}

s8 yn_mc_get_current(YN_MC *w);

s32 yn_mc_ynfile_check(YN_MC *w);

// src: MH1 0x0053B0C0
void yn_mc_gmfile_current_set(void) {
}

s32 yn_mc_gmfile_check(YN_MC *w);

// src: MH1 0x0053B1B0
s32 yn_mc_gmfile_save(void) {
    return -1;
}

s32 yn_mc_error_conv(s32 e);

extern char D_005FE6A8[];

/* The memory card check behind opening the settings: -1 while running, -2 or a card error. */
s32 net_endpoint_open_close_a(s8 *state) {
    s32 result;

    switch (state[1]) {
    case 0:
        if (state[5] >= 2) {
            return -0xF;
        }
        state[1]++;
        McActInit(0);
        McActListSet(state[5], D_005FE6A8, table);
    case 1:
        McActMain();
        result = McActResult();
        if (result == -1) {
            break;
        }
        state[1] = 0;
        if (result < 0) {
            return yn_mc_error_conv(result);
        }
        return -1;
    }
    return -2;
}
