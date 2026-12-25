// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD2A8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_LOOKUP_ctrl: runs the method's control call; 1 when it has none, -1 without a method.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD2A8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

/* Sends a command to a certificate look-up, through its way's own function. Out: its answer; 1 when the way has no
   such function; -1 when there is no way.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD2A8.c func_00BDD2A8
int X509_LOOKUP_ctrl(X509_LOOKUP *ctx, int cmd, char *argc, long argl, char **ret) {
    if (ctx->method == 0) {
        return -1;
    }
    if (ctx->method->ctrl != 0) {
        return ctx->method->ctrl(ctx, cmd, argc, argl, ret);
    } else {
        return 1;
    }
}
