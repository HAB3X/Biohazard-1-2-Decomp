// cc: ee-gcc2.9-991111 -Os -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BA5690.c */
/* netdnas: releases a Montgomery context's numbers, and the context when it was allocated.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/montgomery_state.h"

extern void func_006D4CD0(BIGNUM *number); /* BN_free */
extern void func_006F0A40(void *memory);   /* R_free */

/* Frees what a Montgomery speed-up record holds, and the record itself when it was made with fresh memory.
   likely: BN_MONT_CTX_free (high; same instructions as nethttp's BN_MONT_CTX_free; name held: already a symbol of
   the game)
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
