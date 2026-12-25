// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA9720.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   scefd_free: the file-descriptor BIO's destructor; closes the descriptor with sceClose when the BIO owns it.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - console file: a file opened through the PS2's own file functions (Sony's sceOpen, sceRead, sceWrite, sceClose),
     known by its file number.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The shared headers below still use the address names (func_...) of the decomp the code came from; these lines
   turn them into the library's own names. */
#define func_0010A978 sceClose
#include "http/bio_io.h"

/* Closes the console file of a channel (a file opened with the PS2's own file functions, here sceClose) when the
   channel's close-on-free setting is on, and marks it not open. Out: 1; 0 for no channel.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA9720.c func_00BA9720
int scefd_free(BIO *bio) {
    if (!bio) {
        return 0;
    }
    if (bio->shutdown) {
        if (bio->init) {
            sceClose(bio->num);
        }
        bio->init = 0;
        bio->flags = 0;
    }
    return 1;
}
