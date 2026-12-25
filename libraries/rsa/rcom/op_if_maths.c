// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_if_maths.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_if.c).
   op_maths: the coder's register arithmetic.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* The script step "sum": puts the result of add, subtract, multiply, divide, remainder, or, and, or exclusive-or of two
   values into a register. (A script is a list of steps the library's packer runs to write or read keys and certificates
   in their standard packed form. Registers are the script runner's numbered slots for values; the present item is the
   packed value the script is at.) Out: 0; 5 for division by zero; 2 for a bad step.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/rcom/op_if.c op_maths
int op_maths(OpCtx *ctx, int mode, unsigned int dst, unsigned int lhs, unsigned int rhs) {
    long lhsVal;
    long rhsVal;
    long *slot;

    if (!(dst & 0x80)) {
        return 2;
    }

    slot = &OP_REG(ctx, dst);
    lhsVal = OP_VAL(ctx, lhs);
    rhsVal = OP_VAL(ctx, rhs);

    switch (mode) {
    case 0:
        *slot = lhsVal + rhsVal;
        break;
    case 1:
        *slot = lhsVal - rhsVal;
        break;
    case 2:
        *slot = lhsVal * rhsVal;
        break;
    case 3:
        if (rhsVal == 0) {
            return 5;
        }
        *slot = lhsVal / rhsVal;
        break;
    case 4:
        if (rhsVal == 0) {
            return 5;
        }
        *slot = lhsVal % rhsVal;
        break;
    case 5:
        *slot = lhsVal | rhsVal;
        break;
    case 6:
        *slot = lhsVal & rhsVal;
        break;
    case 7:
        *slot = lhsVal ^ rhsVal;
        break;
    default:
        return 2;
    }
    return 0;
}
