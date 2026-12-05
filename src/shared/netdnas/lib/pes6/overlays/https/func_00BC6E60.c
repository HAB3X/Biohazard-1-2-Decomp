// cc: ee-gcc2.9-991111 -O2 -G0
/* netdnas: library code inside the DNAS overlay (not the DNAS check itself). */
#define func_00BBF9F0 func_006EF9A8
#define func_00BC0210 func_006F01C8
#define func_00BC6730 func_006F66E8
#define func_00BC67C8 func_006F6780
#include "pes6/https/rsa_encoding.h"

// src: PES6 src/overlays/https/func_00BC6E60.c func_00BC6E60
struct rsa_st *func_006F6E18(struct rsa_st **owner, u8 **input, long length) {
    u64 consumed;
    struct rsa_st *rsa = 0;

    if (owner)
        rsa = *owner;
    if (!rsa) {
        rsa = (struct rsa_st *)func_00BC67C8();
        if (!rsa)
            goto done;
    }
    if (func_00BBF9F0(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *input, length, &consumed) ||
        func_00BC0210(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0)) {
        if (!owner || *owner != rsa)
            func_00BC6730(rsa);
        rsa = 0;
    }
done:
    if (rsa && owner)
        *owner = rsa;
    return rsa;
}
