// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: R_rand_meth_sha1. */

/* the donor headers' and sources' names for these */
#define D_00C3F208 D_007186C8
#define D_00C3F240 md_rand_sha1
#define func_00BB6928 EVP_sha1_digest
#define func_00BC6428 md_ctrl
#include "pes6/https/byte_generator.h"

extern PalRandomState D_00C3F208;

extern HttpsByteSource D_00C3F240;

// src: PES6 src/overlays/https/func_00BC5F68.c func_00BC5F68
HttpsByteSource *R_rand_meth_sha1(s32 argument) {
    if (!(D_00C3F208.flags & 2)) {
        s32 mode = 2;
        D_00C3F208.flags |= 2;
        D_00C3F208.secondarySeed = D_00C3F208.seed;
        D_00C3F208.method = func_00BB6928();
        D_00C3F208.digest = 0;
        func_00BC6428(&D_00C3F240, 16, &mode);
    }
    return &D_00C3F240;
}
