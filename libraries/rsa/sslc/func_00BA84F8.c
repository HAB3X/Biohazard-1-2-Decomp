// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA84F8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: bn_mont_ctx_free_word.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA84F8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - Montgomery speed-up: a way of doing many multiply-and-take-remainder sums against the same number quickly.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* the word method's Montgomery context */
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 mont;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ void *unk_18;
} BnMontWord;

M2C_UNK BN_MONT_CTX_free(s32);

M2C_UNK R_free(void *);

/* Frees the working memory of the one-digit form of the Montgomery speed-up (see bn_mont_ctx_new_word): its speed-up
   record, its two work areas (`unk_14` and `unk_18`, not yet named) and the record. Out: 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA84F8.c func_00BA84F8
s32 bn_mont_ctx_free_word(BnMontWord *ctx) {
    void *buffer14;
    void *buffer18;

    BN_MONT_CTX_free(ctx->mont);
    buffer14 = ctx->unk_14;
    if (buffer14 != NULL) {
        R_free(buffer14);
    }
    buffer18 = ctx->unk_18;
    if (buffer18 != NULL) {
        R_free(buffer18);
    }
    R_free(ctx);
    return 0;
}
