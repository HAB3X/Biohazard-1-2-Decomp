// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD97D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSL_EVP_PKEY_cmp_parameters: EVP_PKEY_cmp_parameters when DSA is enabled, else -1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD97D0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

s32 EVP_PKEY_cmp_parameters(s32, s32);

s32 SSL_feature_test(M2C_UNK);

/* Compares the shared numbers of two DSA keys, when DSA is switched on. Out: 0 when the same, 1 when different, -1
   when they cannot be compared.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD97D0.c func_00BD97D0
s32 SSL_EVP_PKEY_cmp_parameters(s32 first, s32 second) {
    if (SSL_feature_test(2) != 0) {
        return EVP_PKEY_cmp_parameters(first, second);
    }
    return -1;
}
