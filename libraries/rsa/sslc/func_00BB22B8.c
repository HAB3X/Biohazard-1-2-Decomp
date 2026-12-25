// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB22B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: DSA_params_dup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB22B8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Copies a DSA key's three shared numbers into a new record. DSA's functions are installed in the library's shared
   settings so that a build can leave DSA out; this one calls the installed function. Out: the copy, or 0 with an
   error noted when none is installed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB22B8.c func_00BB22B8
s32 DSA_params_dup(s32 dsa) {
    s32 (*method)(s32);

    method = get_common_global()->dsa_params_dup;
    if (method == NULL) {
        ERR_put_error(0xA, 0x6D, 0xE, 0, 0);
        return 0;
    }
    return method(dsa);
}
