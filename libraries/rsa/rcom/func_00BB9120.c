// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BB9120.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB9120.c.
   The words these comments use are explained in libraries/README.md. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* Empties a script-runner record for its next use: frees its list of packed values and starts an empty one, empties
   its stack of saved numbers, says there is no present value (-1), and clears its 16 registers.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BB9120.c func_00BB9120
void OP_CTX_reset(OpCtx *ctx) {
    BER_ITEMS_SK *sk = &ctx->sk;

    BER_ITEMS_SK_free(sk);
    BER_ITEMS_SK_init(sk, 0, 0, 0);
    ctx->sp = 0;
    ctx->cur = -1;
    memset(ctx->regs, 0, sizeof(ctx->regs));
}
