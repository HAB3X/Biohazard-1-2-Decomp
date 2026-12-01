// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3E80.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3B50 EVP_CIPHER_CTX_set_cipher
#define func_00BB3E80 EVP_DecryptInit
#include "pes6/https/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB3E80.c func_00BB3E80
s32 func_00BB3E80(CipherState *ctx, const PalCipher *cipher, const u8 *key, const u8 *iv) {
    if (cipher && !func_00BB3B50(ctx, cipher))
        return 0;
    ctx->cipher->init(ctx, key, iv, 0);
    ctx->used = ctx->encrypt = 0;
    return 1;
}
