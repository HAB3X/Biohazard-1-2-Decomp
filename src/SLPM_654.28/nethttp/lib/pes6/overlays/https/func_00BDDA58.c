// cc: ee-gcc2.9-991111 -O2
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB4DB8 CRYPTO_set_ex_data
#define func_00BDDA58 X509_STORE_CTX_set_ex_data
#include "pes6/types.h"

extern s32 func_00BB4DB8(void *, s32, s8 *);


// src: PES6 src/overlays/https/func_00BDDA58.c func_00BDDA58
s32 func_00BDDA58(s32 arg0, s32 arg1, s8 *arg2) {
    return func_00BB4DB8((arg0 + 0x2C), arg1, arg2);
}
