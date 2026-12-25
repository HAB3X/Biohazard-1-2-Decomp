// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BEBBD8_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: setting up a packing job (the record that builds packed data, item by item,
   and writes it to an output). The DNAS check (Sony's disc and network check, run before File 2 goes online) packs
   its data in this layout; the player sees only the check's progress. File 2's copy of netdnas's code; the matching
   C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as packed item and pool are explained in
   libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Sets up a packing job that writes to a given output: clears its 24 (0x18) bytes of counts and lists, makes its
   memory pool, and notes the output. Out: 0, or the pool's error when it cannot be made. Runs during the DNAS check,
   before it packs data. Probably RSA's ASN_EncodeCtxConstructor: netdnas's copy has that name, and the same C builds
   these bytes.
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
