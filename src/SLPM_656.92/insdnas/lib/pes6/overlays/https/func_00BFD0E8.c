// cc: ee-gcc2.96 -O2 -G0
/* insdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BFC398 func_006D3EC8
#define func_00BFC5A8 func_006D40D8
#define func_00BFC628 func_006D4158
#include "pes6/https/block_keys.h"

// src: PES6 src/overlays/https/func_00BFD0E8.c func_00BFD0E8
s32 func_006D4C18(const u8 *input, const u8 key1[8], const u8 key2[8], const u8 key3[8],
                  u8 *output, const u8 iv[8], s32 blocks) {
    HttpsBlockState *state;
    if (func_00BFC398(key1, key2, key3, iv, &state) != 0)
        return -1;
    if (func_00BFC5A8(state, input, output, blocks) != 0)
        return -1;
    return func_00BFC628(state) == 0 ? 0 : -1;
}
