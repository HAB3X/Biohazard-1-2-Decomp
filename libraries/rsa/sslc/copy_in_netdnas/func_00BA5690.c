// cc: ee-gcc2.9-991111 -Os -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BA5690.c */
/* netdnas: releases a Montgomery context's numbers, and the context when it was allocated.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/montgomery_state.h"

extern void func_006D4CD0(BIGNUM *number); /* BN_free */
extern void func_006F0A40(void *memory);   /* R_free */

/* Frees what a Montgomery speed-up record holds, and the record itself when it was made with fresh memory. SSL-C's
   BN_MONT_CTX_free: the disc check's list of names it shares with the secure web program (netdnas.lib.txt) gives
   BN_MONT_CTX_free this address. That list already holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA5690.c func_00BA5690
void func_006D6028(BN_MONT_CTX *ctx) {
    func_006D4CD0(&ctx->RR);
    func_006D4CD0(&ctx->N);
    func_006D4CD0(&ctx->Ni);
    if (ctx->flags & 1) {
        func_006F0A40(ctx);
    }
}
