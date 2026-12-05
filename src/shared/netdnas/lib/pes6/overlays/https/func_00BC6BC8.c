// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BBDEF0 func_006EDEA8
#define func_00BC7080 func_006F7038
#include "pes6/https/rsa_provider.h"

// src: PES6 src/overlays/https/func_00BC6BC8.c func_00BC6BC8
s32 func_006F6B80(s32 length, u8 *input, u8 *output, struct rsa_st *rsa, s32 padding) {
    s32 result = 0;
    u32 written;
    KeyObject *key;
    void *options = padding == RsaSslv23Padding ? (void *)KeySslv23Padding : 0;

    key = func_00BC7080(rsa);
    if (key && func_00BBDEF0(key, output, &written, ~(u32)0, input, length, options) == 0)
        result = written;
    return result;
}
