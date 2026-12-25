// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA3208.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BIO_copy_next_retry.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3208.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a BIO, as far as this reaches it */
typedef struct bio_retry_st {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ s32 retry_reason;
    /* 0x1C */ char unk_1C[0x8];
    /* 0x24 */ struct bio_retry_st *next_bio;
} BioRetry;

extern void BIO_set_flags(void *, s32);

extern s32 BIO_get_retry_flags(void *);

/* Copies the "try again" marks and their reason from the next channel in the chain to this one, so a reader of this
   channel learns why the one behind it stopped.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA3208.c func_00BA3208
void BIO_copy_next_retry(s32 bio) {
    BIO_set_flags((void *)bio, BIO_get_retry_flags(((BioRetry *)bio)->next_bio));
    ((BioRetry *)bio)->retry_reason = ((BioRetry *)bio)->next_bio->retry_reason;
}
