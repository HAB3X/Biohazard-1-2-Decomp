// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB2088.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_sign_setup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2088.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

extern void ERR_put_error(s32, s32, s32, s32, s32);

/* Prepares the values of a DSA signature ahead of time. DSA's functions are installed in the library's shared
   settings so that a build can leave DSA out; this one calls the installed function. Out: its answer, or -1 with an
   error noted when none is installed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB2088.c func_00BB2088
s32 DSA_sign_setup(s32 dsa, s32 ctx, s32 kinvOut, s32 rOut) {
    s32 (*method)(s32, s32, s32, s32);

    method = get_common_global()->dsa_sign_setup;
    if (method == NULL) {
        ERR_put_error(0xA, 0x6A, 0xE, 0, 0);
        return -1;
    }
    return method(dsa, ctx, kinvOut, rOut);
}
