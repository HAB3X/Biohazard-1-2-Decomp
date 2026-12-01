// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3DC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3DC0 EVP_CipherInit
#define func_00BB3E00 EVP_EncryptInit
#define func_00BB3E80 EVP_DecryptInit
#include "pes6/https/evp_cipher_state.h"

// src: PES6 src/overlays/https/func_00BB3DC0.c func_00BB3DC0
s32 func_00BB3DC0(CipherState *ctx, const PalCipher *cipher, const u8 *key, const u8 *iv,
                  s32 encrypt) {
    if (encrypt < 0)
        encrypt = ctx->encrypt;
    if (encrypt)
        return func_00BB3E00(ctx, cipher, key, iv);
    return func_00BB3E80(ctx, cipher, key, iv);
}
