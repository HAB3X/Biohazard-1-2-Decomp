// cc: ee-gcc2.96 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BFC790 func_0072E6D0
#define func_00BFCC90 func_0072EBD0
#define func_00BFCD48 func_0072EC88
#include "pes6/https/block_keys.h"

// src: PES6 src/overlays/https/func_00BFCE30.c func_00BFCE30
s32 func_0072F450(const u8 *input, const u8 key[8],
                  u8 *output, s32 blocks) {
    HttpsBlockState *state;
    if (func_00BFC790(key, &state) != 0)
        return -1;
    if (func_00BFCC90(state, input, output, blocks) != 0)
        return -1;
    return func_00BFCD48(state) == 0 ? 0 : -1;
}
