// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2110.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAD1A0 get_common_global
#define func_00BB2110 DSA_sign
#define func_00BB3380 ERR_put_error
#include "pes6/https/signature_methods.h"

// src: PES6 src/overlays/https/func_00BB2110.c func_00BB2110
s32 func_00BB2110(s32 type, const u8 *digest, u32 length, u8 *signature, u32 *size, void *key) {
    PalSignMethod method = func_00BAD1A0()->sign;
    if (!method) {
        func_00BB3380(10, 105, 14, 0, 0);
        return -1;
    }
    return method(type, digest, length, signature, size, key);
}
