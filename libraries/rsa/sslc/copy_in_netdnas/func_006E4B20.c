// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_006E4B20.c */
/* netdnas: SSL-C's accessor for a digest context's method. Syphon Filter's decomp matched the same bytes under a
   name from its own library; that name does not fit this code.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

/* likely: EVP_MD_CTX_digest (high; same instructions as nethttp's EVP_MD_CTX_digest, placed by address order and
   member offset; name held: already a symbol of the game) */
/* Gives the fingerprint method a working record is using.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/medius/medius_41.c GetPlayerCountInSet
EVP_MD *func_006E4B20(EVP_MD_CTX *ctx) {
    return ctx->digest;
}
