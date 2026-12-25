// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op.c).
   op_call: the coder opcode that calls the installed callback with three operands, in mode 1 past the current item's
   first value byte.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* The script step "call the caller's function": hands the present item and three values to the function installed in
   the runner. In mode 1 the function sees the item without its first value byte. (A script is a list of steps the
   library's packer runs to write or read keys and certificates in their standard packed form. Registers are the script
   runner's numbered slots for values; the present item is the packed value the script is at.) Out: the function's
   answer; 2 when no function is installed; 3 in mode 1 when the item is empty.
   @bug: in mode 1 with no present item it reads the item at memory address 0, which is not a real item.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/rcom/op.c op_call
int op_call(OpCtx *ctx, int mode, unsigned int op1, unsigned int op2, unsigned int op3) {
    int status;
    int borrow;
    long val1;
    long val2;
    long val3;
    BER_ITEM *rec = 0;

    if (ctx->callback == 0) {
        return 2;
    }

    val1 = OP_VAL(ctx, op1);
    val2 = OP_VAL(ctx, op2);
    val3 = OP_VAL(ctx, op3);

    if (ctx->cur < 0) {
        ctx->curItem = 0;
    } else {
        ctx->curItem = (&ctx->sk)->arr + ctx->cur;
    }

    borrow = mode == 1;
    if (borrow) {
        rec = ctx->curItem;
        if (rec->len == 0) {
            return 3;
        }
        rec->len--;
        rec->data++;
    }

    status = ctx->callback(ctx, ctx->arg, ctx->regs, val1, val2, val3);

    if (borrow) {
        rec->len++;
        rec->data--;
    }
    return status;
}
