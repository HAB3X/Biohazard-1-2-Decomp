// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/nethttp/posix -I/Users/marcuschandler/Developer/outbreak-decomp/scratch-https3/posix2 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_if.c). */
/*
 * op_if and op_maths: conditional jump and arithmetic opcodes of the RCOM
 * BER interpreter.
 */
/*
 * Compares the operand `op1` with 0 (mode 0 ==, 1 !=, 2 <=, 3 >=, 4 <, 5 >)
 * and, if true, jumps to label `label | labelHi << 8`. Mode 6 saves the pc in a
 * register and jumps (a call), mode 7 sets the pc to the operand (a return).
 */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/*
 * Register `dst` = lhs <op> rhs, with op by mode: + - * / % | & ^.
 * Division and modulo by zero return 5.
 */
// src: OPENBN src/rcom/op_if.c op_maths
int op_maths(OpCtx *ctx, int mode, unsigned int dst, unsigned int lhs, unsigned int rhs) {
    long lhsVal;
    long rhsVal;
    long *slot;

    if (!(dst & 0x80))
        return 2;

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
        if (rhsVal == 0)
            return 5;
        *slot = lhsVal / rhsVal;
        break;
    case 4:
        if (rhsVal == 0)
            return 5;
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
