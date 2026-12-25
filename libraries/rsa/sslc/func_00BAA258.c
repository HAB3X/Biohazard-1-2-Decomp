// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA258.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   sock_read: receives with sceNetGlueRecv and sets the retry flag for a temporary failure.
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
#define func_00BA28D8 BIO_set_retry_read
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BD7200 SIO_sock_should_retry
#define func_00C04080 sceNetGlueRecv
#define func_00C043E8 __sceNetGlueErrnoLoc
#include "http/bio_io.h"

/* Reads up to `length` bytes from the network through a channel (with the PS2 network call sceNetGlueRecv), and marks
   "try again" when nothing was ready yet. Out: the number read.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA258.c func_00BAA258
int sock_read(BIO *bio, char *buffer, int length) {
    int result = 0;

    if (buffer) {
        *__sceNetGlueErrnoLoc() = 0;
        result = sceNetGlueRecv(bio->num, buffer, length, 0);
        BIO_clear_retry_flags(bio);
        if (result <= 0 && SIO_sock_should_retry(result)) {
            BIO_set_retry_read(bio);
        }
    }
    return result;
}
