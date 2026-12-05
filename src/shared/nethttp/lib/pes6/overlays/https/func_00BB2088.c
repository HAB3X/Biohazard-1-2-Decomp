// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_sign_setup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2088.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/common_global.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

// src: PES6 src/overlays/https/func_00BB2088.c func_00BB2088
s32 DSA_sign_setup(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v0)(s32, s32, s32, s32);

    temp_v0 = get_common_global()->dsa_sign_setup;
    if (temp_v0 == NULL) {
        ERR_put_error(0xA, 0x6A, 0xE, 0, 0);
        return -1;
    }
    return temp_v0(arg0, arg1, arg2, arg3);
}
