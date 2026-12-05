// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_random_ctx_final: frees RCOM's default random generator.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE3B8.c. */

#include "pes6/m2c.h"

M2C_UNK R_rand_free(s32);

extern s32 R_rand_get_default(void);

// src: PES6 src/overlays/https/func_00BAE3B8.c func_00BAE3B8
s32 crypto_sslc_random_ctx_final(void) {
    R_rand_free(R_rand_get_default());
    return 0;
}
