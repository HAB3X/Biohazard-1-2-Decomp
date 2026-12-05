// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BBF988 func_006EF940
#define func_00BC0210 func_006F01C8
#define func_00BC6730 func_006F66E8
#define func_00BC67C8 func_006F6780
#include "pes6/https/rsa_encoding.h"

// src: PES6 src/overlays/https/func_00BC6D90.c func_00BC6D90
struct rsa_st *func_006F6D48(struct rsa_st **owner, u8 **input, long length) {
    u64 consumed;
    struct rsa_st *rsa = 0;

    if (owner)
        rsa = *owner;
    if (!rsa) {
        rsa = (struct rsa_st *)func_00BC67C8();
        if (!rsa)
            goto done;
    }
    if (func_00BBF988(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *input, length, &consumed) ||
        func_00BC0210(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0)) {
        if (!owner || rsa != *owner)
            func_00BC6730(rsa);
        rsa = 0;
    }
done:
    if (owner && rsa)
        *owner = rsa;
    return rsa;
}
