/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/yn/yn_mc.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define MemcardWork D_00308D74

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


/* Outbreak passes McActInit(0) (MH1: 2) */
// src: MH1 0x0053AF00
s32 yn_mc_format(YN_MC *w) {
    switch (w->state) {
    case 0:
        if (w->slot >= 2) {
            return -15;
        }
        if (MemcardWork.busy == 0) {
            w->state++;
            McActInit(0);
            McActFormatSet(w->slot);
    case 1:
            McActMain();
            {
                s32 r = McActResult();
                if (r != -1) {
                    w->state = 0;
                    return yn_mc_error_conv(r);
                }
            }
        }
    default:
        return -2;
    }
}

void yn_mc_set_current(YN_MC *w, s8 slot);

s8 yn_mc_get_current(YN_MC *w);

s32 yn_mc_ynfile_check(YN_MC *w);

void yn_mc_gmfile_current_set(void);


/* Outbreak passes McActInit(0) (MH1: 2) */
// src: MH1 0x0053B0D0
s32 yn_mc_gmfile_check(YN_MC *w) {
    switch (w->state) {
    case 0:
        if (w->slot >= 2) {
            return -15;
        }
        if (MemcardWork.busy == 0) {
            w->state++;
            McActInit(0);
            McActListSet(w->slot, lit_230_00541190, table);
    case 1:
            McActMain();
            {
                s32 r = McActResult();
                if (r != -1) {
                    w->state = 0;
                    if (r < 0) {
                        return yn_mc_error_conv(r);
                    }
                    return -1;
                }
            }
        }
    default:
        return -2;
    }
}

s32 yn_mc_gmfile_save(void);

s32 yn_mc_error_conv(s32 e);
