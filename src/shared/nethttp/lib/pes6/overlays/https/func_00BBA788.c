// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_PKEY_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA788.c. */

#include "pes6/m2c.h"

M2C_UNK EVP_PKEY_free_it(s32);

s32 R_locked_add(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

M2C_UNK R_free(s32);

extern char D_0071D260[];

// src: PES6 src/overlays/https/func_00BBA788.c func_00BBA788
void EVP_PKEY_free(s32 arg0) {
    if (arg0 != 0) {
        if (R_locked_add(arg0 + 8, -1, 0xA, ((void *)D_0071D260), 0xF2) <= 0) {
            EVP_PKEY_free_it(arg0);
            R_free(arg0);
        }
    }
}
