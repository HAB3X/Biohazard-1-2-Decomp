// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BBA0A0.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The library reads and writes keys
   with a tiny script language of its own (OP): a script is a list of numbered steps with stores for numbers, jumps and
   sums, and a script-runner record holds one run: its list of packed values, its stores and the steps it may use.
   Packing writes each value as a kind number, its length, then its bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA0A0.c.
   The words these comments use are explained in libraries/README.md. */

#include "nethttp/rcom-1.1.0/op_ctx.h"

/* Reads a packed value (such as a key) in one call by running a reading script (`code`) over it. Uses the caller's
   script-runner record (emptied first), or one of its own for this call; loads the script when one is given, reads the
   packed bytes in, then runs the script, which pulls the wanted numbers out into a list of named values (`runArg`). Its
   own record is freed at the end. Out: 0 when it worked, else the error number of the step that failed.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BBA0A0.c func_00BBA0A0
int OP_decode(OpCtx *ctxArg, unsigned long *code, void *runArg, unsigned char *data, int len, long *consumed) {
    OpCtx localCtx;
    OpCtx *ctx;
    int status;

    if (ctxArg == 0) {
        OP_CTX_init_read(&localCtx);
        OP_CTX_set_function(&localCtx, (void *)OP_default_callback);
        ctx = &localCtx;
    } else {
        OP_CTX_reset(ctxArg);
        ctx = ctxArg;
    }
    if ((code == 0 || (status = OP_CTX_code(ctx, code)) == 0) &&
        (status = OP_CTX_decode(ctx, data, len, consumed)) == 0) {
        status = OP_CTX_run(ctx, runArg);
    }
    if (ctxArg == 0) {
        OP_CTX_free(&localCtx);
    }
    return status;
}
