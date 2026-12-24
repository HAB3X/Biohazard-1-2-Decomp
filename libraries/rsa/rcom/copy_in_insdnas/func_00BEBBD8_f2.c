// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BEBBD8_f2.c */
/* insdnas: clears an ASN.1 encoding context, gives it a memory pool and attaches its output stream. File 2's insdnas
   copy of netdnas's code.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* likely: ASN_EncodeCtxConstructor (high; the same C as netdnas's ASN_EncodeCtxConstructor builds these bytes; that
   copy has the name) */
/* Sets up a packing job that writes to a given output. Out: 0, or an error when its memory pool cannot be made.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BEBBD8.c func_00BEBBD8
s32 func_006BB698(AsnEncodeCtx *ctx, AsnOutStream *stream) {
    s32 status;

    T_memset(&ctx->count, 0, 0x18);
    status = U_MemPoolCreate(&ctx->pool);
    if (status == 0) {
        ctx->stream = stream;
    }
    return status;
}
