// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA5648.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BN_MONT_CTX_init.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5648.c.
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

extern void BN_init(s32);

/* Clears a Montgomery speed-up record (see BN_MONT_CTX_new): its numbers and marks to 0, and its three big numbers
   (at bytes 12, 32 and 52 of the record, not yet named) to empty.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA5648.c func_00BA5648
void BN_MONT_CTX_init(s32 mont) {
    ((MontCtx *)mont)->ri = 0;
    ((MontCtx *)mont)->unk_08 = 0;
    BN_init(mont + 0xC);
    BN_init(mont + 0x20);
    BN_init(mont + 0x34);
    ((MontCtx *)mont)->flags = 0;
}
