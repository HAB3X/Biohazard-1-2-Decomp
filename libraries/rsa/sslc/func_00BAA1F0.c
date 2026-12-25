// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA1F0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sock_free: the socket BIO's destructor; calls sceNetGlueShutdown twice where SSLeay calls shutdown and then
   closesocket.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The shared headers below still use the address names (func_...) of the decomp the code came from; these lines
   turn them into the library's own names. */
#define func_00C04228 sceNetGlueShutdown
#include "http/bio_io.h"

/* Shuts a network channel's connection down when the channel's close-on-free setting is on, and marks it not
   connected. Out: 1; 0 for no channel. The shut-down call (both directions, 2) is made twice in a row; the code does
   not say why, and the second call has nothing left to do.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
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
