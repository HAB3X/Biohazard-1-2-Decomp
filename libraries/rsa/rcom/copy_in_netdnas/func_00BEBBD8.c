// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BEBBD8.c */
/* netdnas: clears an ASN.1 encoding context, gives it a memory pool and attaches its output stream.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Sets up a packing job that writes to a given output. Out: 0, or an error when its memory pool cannot be made.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BEBBD8.c func_00BEBBD8
s32 ASN_EncodeCtxConstructor(AsnEncodeCtx *ctx, AsnOutStream *stream) {
    s32 status;

    T_memset(&ctx->count, 0, 0x18);
    status = U_MemPoolCreate(&ctx->pool);
    if (status == 0) {
        ctx->stream = stream;
    }
    return status;
}
