// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD268.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_LOOKUP_shutdown: runs the method's shutdown; 1 when it has none, 0 without a method.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD268.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

/* Shuts a certificate look-up down, through its way's own function. Out: 1, or 0 when it has no way.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD268.c func_00BDD268
int X509_LOOKUP_shutdown(X509_LOOKUP *ctx) {
    if (ctx->method == 0) {
        return 0;
    }
    if (ctx->method->shutdown != 0) {
        return ctx->method->shutdown(ctx);
    } else {
        return 1;
    }
}
