// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl2_get_cipher.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA090.c. */

#include "pes6/m2c.h"

extern char D_00718A20[];

// src: PES6 src/overlays/https/func_00BCA090.c func_00BCA090
void *ssl2_get_cipher(u32 arg0) {
    if (arg0 < 8U) {
        return ((7 - arg0) * 0x28) + ((void *)D_00718A20);
    }
    return NULL;
}
