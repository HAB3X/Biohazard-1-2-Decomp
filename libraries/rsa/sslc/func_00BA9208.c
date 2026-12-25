// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA9208.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BIO_new_file: a file BIO opened on a named file, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9208.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct Bio Bio;

typedef struct BioMethod BioMethod;

extern BioMethod *BIO_s_file(void);

extern Bio *BIO_new(BioMethod *);

extern int BIO_open_file(Bio *, const char *, const char *), BIO_free(Bio *);

/* Makes a file channel (a data channel that reads and writes a file) and opens a named file on it in the given mode.
   Out: the channel, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA9208.c func_00BA9208
Bio *BIO_new_file(const char *name, const char *mode) {
    Bio *bio = BIO_new(BIO_s_file());
    if (bio) {
        if (BIO_open_file(bio, name, mode) > 0) {
            return bio;
        }
        BIO_free(bio);
    }
    return 0;
}
