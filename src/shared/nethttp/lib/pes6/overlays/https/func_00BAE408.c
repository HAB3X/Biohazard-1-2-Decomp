// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: crypto_sslc_random_set_info.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE408.c. */

#include "pes6/m2c.h"

/* a random generator's context, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 unk_14;
} RandCtx;

// src: PES6 src/overlays/https/func_00BAE408.c func_00BAE408
s32 crypto_sslc_random_set_info(void **arg0, s32 arg1, s32 *arg2) {
    s32 var_a3;

    var_a3 = 0;
    if (arg1 == 0xC) {
        ((RandCtx *)*arg0)->unk_14 = (s32)*arg2;
    } else {
        var_a3 = 0x2722;
    }
    return var_a3;
}
