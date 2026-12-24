// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_ctx_decode.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_ctx_decode.c).
   OP_CTX_run: the coder interpreter, dispatching each code word to its operation table and calling the callback in
   the older mode.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/op_ctx.h"

/* Runs a loaded script from its first step: each step's number picks a function from the table, which is called with
   the step's values, until a step ends the script or fails. Out: 0, or the failing step's error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/op_ctx_decode.c OP_CTX_run
int OP_CTX_run(OpCtx *ctx, void *arg) {
    unsigned long *table;
    unsigned long code;
    int lowByte;
    int nibbleHigh;
    int nibbleLow;
    int status = 0;
    int operand1;
    int operand2;
    int operand3;
    int count = 0;
    int legacy;

    ctx->pc = 0;
    table = ctx->code;
    legacy = ctx->flags & 0x2;
    if (legacy != 0) {
        if (ctx->callback == 0) {
            legacy = 0;
        }
    }
    ctx->arg = arg;

    for (;;) {
        if (ctx->pc > ctx->codeLen) {
            return 9;
        }

        if (legacy != 0) {
            status = ctx->callback(ctx, ctx->arg, ctx->regs, 0xffffffffU, 0, 0);
            if (status != 0) {
                break;
            }
        }

        if ((code = table[ctx->pc++]) == 0) {
            break;
        }

        count++;
        lowByte = code & 0xff;
        nibbleLow = lowByte & 0xf;
        nibbleHigh = (lowByte >> 4) & 0xf;
        operand1 = (code >> 8) & 0xff;
        operand2 = (code >> 16) & 0xff;
        operand3 = (code >> 24) & 0xff;

        status = ctx->funcs[nibbleHigh](ctx, nibbleLow, operand1, operand2, operand3);
        if (status != 0 || lowByte == 1) {
            break;
        }
    }
    return status;
}
