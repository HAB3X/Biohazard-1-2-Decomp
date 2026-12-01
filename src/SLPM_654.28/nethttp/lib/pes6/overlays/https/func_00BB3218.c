// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3218.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3090 EVP_DecodeBlock
#define func_00BB3218 EVP_DecodeFinal

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BB3090(unsigned char *t, unsigned char *f, int n);


// src: PES6 src/overlays/https/func_00BB3218.c func_00BB3218
int func_00BB3218(EVP_ENCODE_CTX *ctx, unsigned char *out, int *outl) {
    int i;
    *outl = 0;
    if (ctx->num != 0) {
        i = func_00BB3090(out, ctx->enc_data, ctx->num);
        if (i < 0)
            return -1;
        ctx->num = 0;
        *outl = i;
        return 1;
    } else
        return 1;
}
