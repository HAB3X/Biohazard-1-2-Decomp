// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA9660.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   file_gets: the file BIO's line read; returns the line's length.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9660.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* match: the calls go through other names (such as memcpy_call) so the compiler cannot put its own built-in copies
   of those functions in their place, which would change the code. */
size_t strlen_call(const char *) __asm__("strlen");

extern char *Libc_Fgets(char *, int, FILE *);

extern size_t strlen_call(const char *);

/* Reads one line from a file channel's file. Out: its length.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA9660.c func_00BA9660
int file_gets(BIO *bp, char *buf, int size) {
    int ret = 0;
    buf[0] = '\0';
    Libc_Fgets(buf, size, (FILE *)bp->ptr);
    if (buf[0] != '\0') {
        ret = strlen_call(buf);
    }
    return ret;
}
