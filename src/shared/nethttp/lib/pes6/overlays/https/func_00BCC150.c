// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl3_get_cipher.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC150.c. */

#include "pes6/m2c.h"

extern char D_00718C38[];

// src: PES6 src/overlays/https/func_00BCC150.c func_00BCC150
void *ssl3_get_cipher(u32 arg0) {
    if (arg0 < 0x23U) {
        return ((0x22 - arg0) * 0x28) + ((void *)D_00718C38);
    }
    return NULL;
}
