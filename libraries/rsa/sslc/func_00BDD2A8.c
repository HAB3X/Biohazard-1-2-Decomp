// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD2A8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_LOOKUP_ctrl: runs the method's control call; 1 when it has none, -1 without a method.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD2A8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

/* Sends a command to a certificate look-up, through its way's own function. Out: its answer; 1 when the way has no
   such function; -1 when there is no way.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_STORE_set_default_paths.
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
