// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_load.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (op_load.c).
   op_push_pop: the coder's push and pop opcode.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define op_pop_args op_pop
#define op_push_args op_push
#include "rcom/bsafe.h"
#include "rcom/op_ctx_2.h"
#include "rcom/r_com.h"

int op_push_args(OpCtx *ctx, unsigned int *operands, int n);

int op_pop_args(OpCtx *ctx, unsigned int *operands, int n);

/* The script step "push or pop, or load a value": saves registers on the script's stack, takes them back, or puts a
   16-bit or full value into a register. Out: 0, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/op_load.c op_push_pop
int op_push_pop(OpCtx *ctx, int mode, unsigned int operand1, unsigned int operand2, unsigned int operand3) {
    int ret;
    unsigned int operands[3];

    operands[0] = operand1;
    operands[1] = operand2;
    operands[2] = operand3;
    if (mode == 0) {
        ret = op_push_args(ctx, operands, 3);
        if (ret != 0) {
            return ret;
        }
    } else if (mode == 1) {
        ret = op_pop_args(ctx, operands, 3);
        if (ret != 0) {
            return ret;
        }
    } else {
        return 2;
    }
    return 0;
}
