// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2C70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB2C70 EVP_EncodeFinal
#define func_00BB2CE8 EVP_EncodeBlock

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BB2CE8(unsigned char *t, unsigned char *f, int dlen);


// src: PES6 src/overlays/https/func_00BB2C70.c func_00BB2C70
void func_00BB2C70(EVP_ENCODE_CTX *ctx, unsigned char *out, int *outl) {
    unsigned int ret = 0;
    if (ctx->num != 0) {
        ret = func_00BB2CE8(out, ctx->enc_data, ctx->num);
        out[ret++] = '\n';
        out[ret] = '\0';
        ctx->num = 0;
    }
    *outl = ret;
}
