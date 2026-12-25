// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > op_asn1_get.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0 (op_asn1_get.c). op_asn1_get: reads fields of the current BER item into the registers of
   the RCOM interpreter.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "nethttp/rcom-1.1.0/op_ctx.h"

/* The script step "read from the present item": in mode 0 puts its class, its kind number and its other mark bits into
   registers; in mode 1 reads its value as a whole number into a register. (A script is a list of steps the library's
   packer runs to write or read keys and certificates in their standard packed form. Registers are the script runner's
   numbered slots for values; the present item is the packed value the script is at.) Out: 0, or an error.
   @bug: when asked to read through a copy, it sets kind 2 (whole number) on the original item instead of the copy, so
   the original is changed and the copy keeps its own kind.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN src/rcom/op_asn1_get.c op_asn1_get
int op_asn1_get(OpCtx *ctx, int mode, unsigned int op1, unsigned int op2, unsigned int op3) {
    BER_ITEM *rec;
    int sel;
    int status;
    unsigned char copy[24];
    BER_ITEM *src;

    if (ctx->cur < 0) {
        return 2;
    }

    rec = (&ctx->sk)->arr + ctx->cur;

    if (mode == 0) {
        if (op1 & 0x80) {
            OP_REG(ctx, op1) = (unsigned char)(rec->flags & 0xc0);
        }
        if (op2 & 0x80) {
            OP_REG(ctx, op2) = (unsigned int)rec->tag;
        }
        if (op3 & 0x80) {
            OP_REG(ctx, op3) = (unsigned char)(rec->flags & 0x2f);
        }
        return 0;
    } else if (mode == 1) {
        if (!(op1 & 0x80)) {
            return 2;
        }
        sel = OP_VAL(ctx, op2);
        if (sel != 0) {
            memcpy(copy, rec, 24);
            rec->tag = 2;
            src = (BER_ITEM *)copy;
        } else {
            src = rec;
        }
        status = BER_ITEM_get_long(src, &OP_REG(ctx, op1));
        return status;
    }
    return 2;
}
