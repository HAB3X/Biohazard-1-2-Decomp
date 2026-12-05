// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BFC118 func_006D43B0
#define func_00BFC528 func_006D47C0
#define func_00BFC5E0 func_006D4878
#include "pes6/https/block_keys.h"

// src: PES6 src/overlays/https/func_00BFCEB8.c func_00BFCEB8
s32 func_006D4DE8(const u8 *input, const u8 key[8],
                  u8 *output, const u8 iv[8], s32 blocks) {
    HttpsBlockState *state;
    if (func_00BFC118(key, iv, &state) != 0)
        return -1;
    if (func_00BFC528(state, input, output, blocks) != 0)
        return -1;
    return func_00BFC5E0(state) == 0 ? 0 : -1;
}
