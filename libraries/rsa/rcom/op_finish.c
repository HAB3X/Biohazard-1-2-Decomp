// cc: ee-gcc2.9-991111+as210 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_finish.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_finish.c). op_finish: final opcode of the RCOM BER interpreter.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* The script step "finish": ends the script with a result, taken from a register or given directly. (A script is a list
   of steps the library's packer runs to write or read keys and certificates in their standard packed form. Registers
   are the script runner's numbered slots for values; the present item is the packed value the script is at.) Out: that
   result.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/rcom/op_finish.c op_finish
int op_finish(void *ctx, void *mode, int op1, void *op2) {
    return (op1 & 0x80) ? OP_REG((OpCtx *)ctx, op1) : op1;
}
