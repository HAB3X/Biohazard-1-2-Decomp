// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_asn1_check.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_asn1_check.c). op_asn1_check: checks the header of the current BER item (RCOM
   interpreter).
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* The script step "check the present item": compares its class, kind number and other marks with what the script
   expects. (A script is a list of steps the library's packer runs to write or read keys and certificates in their
   standard packed form. Registers are the script runner's numbered slots for values; the present item is the packed
   value the script is at.) Out: 0 when it fits; 3 when not (or, when mode has 8 added, 0 with the result put in
   register 0 for the script to test); 2 when there is no item.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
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
