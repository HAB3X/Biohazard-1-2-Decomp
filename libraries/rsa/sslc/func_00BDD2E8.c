// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD2E8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_LOOKUP_by_subject: asks the lookup's method for a certificate or revocation list by subject, unless the
   lookup is skipped.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD2E8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

/* Asks a look-up for the certificate with a given owner's name. Out: its answer; 0 when the way cannot do this or
   the look-up is switched off.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD2E8.c func_00BDD2E8
int X509_LOOKUP_by_subject(X509_LOOKUP *ctx, int type, X509_NAME *name, X509_OBJECT *ret) {
    if ((ctx->method == 0) || (ctx->method->get_by_subject == 0)) {
        return 0;
    }
    if (ctx->skip) {
        return 0;
    }
    return ctx->method->get_by_subject(ctx, type, name, ret);
}
