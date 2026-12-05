// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BFAE28 func_0073D808
#define func_00BFBB58 func_0073E538
#include "pes6/https/random_word.h"

extern s32 func_00BFAE28(void *clock);
extern void func_00BFBB58(s32 seed);

// src: PES6 src/overlays/https/func_00BFBBD8.c func_00BFBBD8
s32 func_0073E5B8(void) {
    Ps2DiscClock clock;
    func_00BFAE28(&clock);
    func_00BFBB58(seedFromDiscClock(&clock));
    return 0;
}
