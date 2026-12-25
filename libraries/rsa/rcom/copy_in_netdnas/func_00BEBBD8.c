// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BEBBD8.c */
/* netdnas: sets up a packing job. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Sets up a packing job: the job's record that turns values into packed bytes (each a kind number, a length and the
   bytes) and sends them to an output. Clears its counts, gives it a memory pool (the list of memory blocks the job
   takes, so all of them can be given back together at the end) and notes the output. Out: 0, or an error number when
   the pool cannot be made.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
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
