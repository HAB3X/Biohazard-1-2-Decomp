// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_if_if.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_if.c).
   op_if: the coder's conditional jump, call and return.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* The script step "if": compares a value with 0 in one of six ways and jumps to a label when the test holds. Two more
   modes call a labelled part of the script and return from it. (A script is a list of steps the library's packer runs
   to write or read keys and certificates in their standard packed form. Registers are the script runner's numbered
   slots for values; the present item is the packed value the script is at.) Out: 0, or 2 for a bad step.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/rcom/op_if.c op_if
int op_if(OpCtx *ctx, int mode, unsigned int op1, int label, unsigned int labelHi) {
    long operand;
    int cmpResult;
    int geOne;
    int signBit;
    int isZero;

    label = label | (labelHi << 8);

    operand = OP_VAL(ctx, op1);

    geOne = operand >= 1;
    signBit = operand < 0;
    isZero = operand == 0;
    cmpResult = 0;

    switch (mode) {
    case 0:
        cmpResult = isZero;
        break;
    case 1:
        cmpResult = isZero == 0;
        break;
    case 2:
        cmpResult = isZero;
    case 4:
        cmpResult |= signBit;
        break;
    case 3:
        cmpResult = isZero;
    case 5:
        cmpResult |= geOne;
        break;
    case 6:
        cmpResult = 1;
        if (!(op1 & 0x80)) {
            return 2;
        }
        OP_REG(ctx, op1) = ctx->pc;
        break;
    case 7:
        cmpResult = 0;
        ctx->pc = operand;
        break;
    default:
        return 2;
    }

    if (cmpResult) {
        if (label >= ctx->labelCount) {
            return 2;
        }
        ctx->pc = ctx->labels[label];
    }
    return 0;
}
