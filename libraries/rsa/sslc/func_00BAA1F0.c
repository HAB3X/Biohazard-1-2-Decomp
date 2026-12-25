// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA1F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sock_free: the socket BIO's destructor; calls sceNetGlueShutdown twice where SSLeay calls shutdown and then
   closesocket.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00C04228 sceNetGlueShutdown
#include "http/bio_io.h"

/* Closes a network channel's connection, when the channel was told to, and marks it not connected. Out: 1; 0 for no
   channel.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA1F0.c func_00BAA1F0
int sock_free(BIO *bio) {
    if (!bio) {
        return 0;
    }
    if (bio->shutdown) {
        if (bio->init) {
            sceNetGlueShutdown(bio->num, 2);
            sceNetGlueShutdown(bio->num, 2);
        }
        bio->init = 0;
        bio->flags = 0;
    }
    return 1;
}
