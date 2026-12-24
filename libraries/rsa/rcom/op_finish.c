// cc: ee-gcc2.9-991111+as210 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_finish.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_finish.c). op_finish: final opcode of the RCOM BER interpreter.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* The script step "finish": ends the script with a result, taken from a register or given directly.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/rcom/op_finish.c op_finish
int op_finish(void *ctx, void *mode, int op1, void *op2) {
    return (op1 & 0x80) ? OP_REG((OpCtx *)ctx, op1) : op1;
}
