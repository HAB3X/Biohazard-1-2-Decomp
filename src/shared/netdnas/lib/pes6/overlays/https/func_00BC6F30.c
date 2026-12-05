// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BBF920 func_006EF8D8
#include "pes6/https/rsa_encoding.h"

// src: PES6 src/overlays/https/func_00BC6F30.c func_00BC6F30
s32 func_006F6EE8(struct rsa_st *rsa, u8 **output) {
    u64 written;
    s32 length = -1;

    if (!func_00BBF920(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0, &written, 0)) {
        length = (s32)written;
        if (output && func_00BBF920(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *output, &written, written))
            length = -1;
    }
    return length;
}
