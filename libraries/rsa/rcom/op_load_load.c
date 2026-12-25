// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_load_load.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_load.c).
   The coder's register load and its push and pop on the operand stack.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/op_ctx.h"
#include "rcom/r_com.h"

/* The script step "load": puts a value into a register. Mode 0 sets the whole register to a 16-bit value; mode 1
   replaces its top part with a 16-bit value moved up 16 bits; mode 2 sets it to the next script word. (A script is a
   list of steps the library's packer runs to write or read keys and certificates in their standard packed form.
   Registers are the script runner's numbered slots for values; the present item is the packed value the script is at.)
   Out: 0, or 2 for a bad step.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/op_load.c op_load
int op_load(OpCtx *ctx, int mode, unsigned int reg, unsigned int lowByte, unsigned int highByte) {
    long *slot;

    if (!(reg & 0x80)) {
        return 2;
    }

    slot = &OP_REG(ctx, reg);

    switch (mode) {
    case 0:
        *slot = (long)(int)(lowByte | (highByte << 8));
        break;
    case 1:
        *slot = (*slot & 0xffff) | ((long)(int)(lowByte | (highByte << 8)) << 16);
        break;
    case 2:
        *slot = ctx->code[ctx->pc++];
        break;
    default:
        return 2;
    }
    return 0;
}

// src: OPENBN ref/rcom-1.1.0/op_load.c op_push_args
#line 39

/* Saves the named registers on the script's stack (a pile of saved values, last in, first out), making the stack bigger
   when it is full. Out: 0, or 3 when memory runs out.
   @bug: the stack's room grows by 6 places (48 bytes), but the memory block is made only 6 bytes bigger, so later
   pushes write past its end.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/op_load.c op_push_args
int op_push(OpCtx *ctx, unsigned int *operands, int n) {
    unsigned long *buf;
    int i;

    if (ctx->sp + n >= ctx->stackCap) {
        buf = (unsigned long *)R_realloc((char *)ctx->stack, ctx->stackCap * 8 + 6, ctx->stackCap * 8);
        if (buf == 0) {
            return 3;
        }
        ctx->stack = buf;
        ctx->stackCap = ctx->stackCap + 6;
    }

    for (i = n - 1; i >= 0; i--) {
        if (!(operands[i] & 0x80)) {
            continue;
        }
        ctx->stack[ctx->sp++] = OP_VAL(ctx, operands[i]);
    }
    return 0;
}

/* Takes values back off the script's stack into the named registers. Out: 0, or 4 when the stack is empty.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/op_load.c op_pop_args
int op_pop(OpCtx *ctx, unsigned int *operands, int n) {
    int i;

    if (ctx->sp == 0) {
        return 4;
    }
    for (i = 0; i < n; i++) {
        if (!(operands[i] & 0x80)) {
            continue;
        }
        OP_REG(ctx, operands[i]) = ctx->stack[--ctx->sp];
    }
    return 0;
}
