// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_verify.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB21B8.c. */

/* the donor headers' and sources' names for these */
#define func_00BAD1A0 get_common_global
#define func_00BB3380 ERR_put_error
#include "pes6/https/signature_methods.h"

// src: PES6 src/overlays/https/func_00BB21B8.c func_00BB21B8
s32 DSA_verify(s32 type, const u8 *digest, u32 length, const u8 *signature, u32 size, void *key) {
    PalVerifyMethod method = func_00BAD1A0()->verify;
    if (!method) {
        func_00BB3380(10, 108, 14, 0, 0);
        return -1;
    }
    return method(type, digest, length, signature, size, key);
}
