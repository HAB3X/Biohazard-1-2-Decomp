// cc: ee-gcc2.9-991111+as210 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_finish.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_finish.c). op_finish: final opcode of the RCOM BER interpreter.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* Returns the operand `op1`: register (op1 & 0xF) if bit 0x80 is set, otherwise the literal.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: OPENBN src/rcom/op_finish.c op_finish
int op_finish(void *ctx, void *mode, int op1, void *op2) {
    return (op1 & 0x80) ? OP_REG((OpCtx *)ctx, op1) : op1;
}
