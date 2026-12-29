// cc: ee-gcc2.9-991111 -O2 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BB9048.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   The words these comments use are explained in libraries/README.md. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* Clears a script-runner record to zeros, gives it an empty list of packed values, and sets the steps it may use to the
   set given.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BB9048.c func_00BB9048
int OP_CTX_init_meth(OpCtx *ctx, void *funcs) {
    memset(ctx, 0, sizeof(*ctx));
    BER_ITEMS_SK_init(&ctx->sk, 0, 0, 0);
    ctx->funcs = funcs;
}
