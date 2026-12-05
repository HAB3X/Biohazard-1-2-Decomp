// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_sign.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2110.c. */

/* the donor headers' and sources' names for these */
#define func_00BAD1A0 get_common_global
#define func_00BB3380 ERR_put_error
#include "pes6/https/signature_methods.h"

// src: PES6 src/overlays/https/func_00BB2110.c func_00BB2110
s32 DSA_sign(s32 type, const u8 *digest, u32 length, u8 *signature, u32 *size, void *key) {
    PalSignMethod method = func_00BAD1A0()->sign;
    if (!method) {
        func_00BB3380(10, 105, 14, 0, 0);
        return -1;
    }
    return method(type, digest, length, signature, size, key);
}
