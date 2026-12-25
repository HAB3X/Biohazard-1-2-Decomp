// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BA5648.c */
/* netdnas: clears a Montgomery context.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/montgomery_state.h"

extern void func_006D4E18(BIGNUM *number); /* BN_init */

/* Clears a Montgomery speed-up record. SSL-C's BN_MONT_CTX_init: the disc check's list of names it shares with the
   secure web program (netdnas.lib.txt) gives BN_MONT_CTX_init this address. That list already holds the name, so the C
   keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA5648.c func_00BA5648
void func_006D5FE0(BN_MONT_CTX *ctx) {
    ctx->use_word = 0;
    ctx->ri = 0;
    func_006D4E18(&ctx->RR);
    func_006D4E18(&ctx->N);
    func_006D4E18(&ctx->Ni);
    ctx->flags = 0;
}
