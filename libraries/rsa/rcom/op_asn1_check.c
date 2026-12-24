// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_asn1_check.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_asn1_check.c). op_asn1_check: checks the header of the current BER item (RCOM
   interpreter).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* The script step "check the present item": compares its class, kind number and length with what the script expects.
   Out: 0 when it fits; 3 when not (or, in one mode, the result is left for the script to test); 2 when there is no
   item.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/rcom/op_asn1_check.c op_asn1_check
int op_asn1_check(OpCtx *ctx, int mode, unsigned int op1, unsigned int op2, unsigned int op3) {
    BER_ITEM *rec;
    int expClass;
    int result;
    long val1;
    long val2;
    long val3;

    if (ctx->cur < 0) {
        return 2;
    }

    rec = (&ctx->sk)->arr + ctx->cur;
    val1 = OP_VAL(ctx, op1);
    val2 = OP_VAL(ctx, op2);
    val3 = OP_VAL(ctx, op3);

    if (!(mode & 4)) {
        expClass = (mode & 3) << 6;
        result = expClass != (unsigned char)(rec->flags & 0xc0);
        result = (val1 != (unsigned int)rec->tag) ? (result | 2) : result;
        result = (((rec->flags & ~0xc0) & val3) != val2) ? (result | 4) : result;
    } else {
        result = val1 != (unsigned char)(rec->flags & 0xc0);
        val3 = 1 << rec->tag;
        result = ((val3 & val2) != val3) ? (result | 2) : result;
    }

    if (mode & 8) {
        ctx->regs[0] = result;
        return 0;
    } else {
        return result ? 3 : 0;
    }
}
