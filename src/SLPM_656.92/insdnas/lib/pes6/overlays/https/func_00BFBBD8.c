// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BFAE28 func_006D2958
#define func_00BFBB58 func_006D3688
#include "pes6/https/random_word.h"

extern s32 func_00BFAE28(void *clock);
extern void func_00BFBB58(s32 seed);

// src: PES6 src/overlays/https/func_00BFBBD8.c func_00BFBBD8
s32 func_006D3708(void) {
    Ps2DiscClock clock;
    func_00BFAE28(&clock);
    func_00BFBB58(seedFromDiscClock(&clock));
    return 0;
}
