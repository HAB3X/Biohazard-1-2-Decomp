// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA9810.c */
/* NETHTTP.BIN: library code: scefd_write.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9810.c.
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

#include "http/m2c.h"

/* a BIO, as far as this reaches it */
typedef struct {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ s32 num; /* the file descriptor */
} ScefdBio;

s32 sceWrite(s32, s32, s32);

extern s32 *__errno(void);

M2C_UNK BIO_set_retry_write(void *);

M2C_UNK BIO_clear_retry_flags(void *);

s32 SIO_fd_should_retry(s32);

/* Writes `length` bytes to a console file (a file opened with the PS2's own file functions, here sceWrite) through
   its channel, and marks "try again" when the write failed for a reason that passes. Out: the number written.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA9810.c func_00BA9810
s32 scefd_write(void *bio, s32 data, s32 length) {
    s32 written;

    *__errno() = 0;
    written = sceWrite(((ScefdBio *)bio)->num, data, length);
    BIO_clear_retry_flags(bio);
    if ((written <= 0) && (SIO_fd_should_retry(written) != 0)) {
        BIO_set_retry_write(bio);
    }
    return written;
}
