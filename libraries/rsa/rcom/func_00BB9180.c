// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BB9180.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB9180.c.
   The words these comments use are explained in libraries/README.md. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* Writes a script-runner record's tree of packed values out as bytes. First works out the total length and gives it to
   the caller; with no output place given it stops there. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BB9180.c func_00BB9180
int OP_CTX_encode(OpCtx *ctx, unsigned char *buf, long *outLen, int bufLen) {
    long len;

    len = BER_ITEMS_recalc_length(ctx->sk.arr);
    if (outLen != 0) {
        *outLen = len;
    }
    if (buf == 0) {
        return 0;
    }
    return BER_ITEMS_encode(ctx->sk.arr, (char *)buf, outLen, bufLen);
}
