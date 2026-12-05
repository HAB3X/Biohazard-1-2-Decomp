// cc: ee-gcc2.9-991111 -O2
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_STORE_CTX_get_ex_data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA58.c. */

#include "pes6/types.h"

extern s32 CRYPTO_get_ex_data(void *, s32, s8 *);

// src: PES6 src/overlays/https/func_00BDDA58.c func_00BDDA58
s32 X509_STORE_CTX_get_ex_data(s32 arg0, s32 arg1, s8 *arg2) {
    return CRYPTO_get_ex_data((arg0 + 0x2C), arg1, arg2);
}
