// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_ctx_code.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_ctx_code.c).
   OP_CTX_free: frees a coder context's items, tables and stack, and the context if it was allocated.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/op_ctx.h"
#include "rcom/r_com.h"

/* Frees a script-runner record: its items, its three working lists and, when it was made with fresh memory, the record
   itself. OP_decode and OP_encode call it when a key has been read or written.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/op_ctx_code.c OP_CTX_free
#line 115

void OP_CTX_free(OpCtx *ctx) {
    BER_ITEMS_SK_free(&ctx->sk);
    if (ctx->marks != 0) {
        R_free(ctx->marks);
    }
    if (ctx->labels != 0) {
        R_free(ctx->labels);
    }
    if (ctx->stack != 0) {
        R_free(ctx->stack);
    }
    if (ctx->flags & 0x1) {
        R_free(ctx);
    }
}
