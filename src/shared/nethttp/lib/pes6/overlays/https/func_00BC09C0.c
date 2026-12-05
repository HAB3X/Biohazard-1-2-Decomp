// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: R_get_locked_mem_functions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC09C0.c. */

#include "pes6/m2c.h"

extern s32 D_00718684;

extern s32 D_00718688;

// src: PES6 src/overlays/https/func_00BC09C0.c func_00BC09C0
void R_get_locked_mem_functions(s32 *arg0, s32 *arg1) {
    if (arg0 != NULL) {
        *arg0 = D_00718684;
    }
    if (arg1 != NULL) {
        *arg1 = D_00718688;
    }
}
