// cc: ee-gcc2.9-991111 -Os -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA5690.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BN_MONT_CTX_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5690.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - Montgomery speed-up: a way of doing many multiply-and-take-remainder sums against the same number quickly.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a Montgomery context, as far as this reaches it (SSLeay's BN_MONT_CTX) */
typedef struct {
    /* 0x00 */ s32 ri;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 RR[0x14];
    /* 0x20 */ u8 N[0x14];
    /* 0x34 */ u8 Ni[0x14];
    /* 0x48 */ char unk_48[0x8];
    /* 0x50 */ s32 flags; /* 1: allocated, so BN_MONT_CTX_free frees it */
} MontCtx;

M2C_UNK BN_free(s32);

M2C_UNK R_free(void *);

/* Frees the big numbers a Montgomery speed-up record holds, and the record itself when it was made with fresh
   memory.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA5690.c func_00BA5690
void BN_MONT_CTX_free(void *mont) {
    BN_free(mont + 0xC);
    BN_free(mont + 0x20);
    BN_free(mont + 0x34);
    if (((MontCtx *)mont)->flags & 1) {
        R_free(mont);
    }
}
