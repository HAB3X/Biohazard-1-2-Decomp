// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE210.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAE210 crypto_sslc_rsa_ctx_init
#define func_00BBDD20 PK_CTX_new
#include "pes6/types.h"
#include "pes6/https/key_object.h"

// src: PES6 src/overlays/https/func_00BAE210.c func_00BAE210
s32 func_00BAE210(KeyOwner *owner) {
    KeyObject *key = func_00BBDD20();
    owner->key = key;
    return key ? 0 : 0x2715;
}
