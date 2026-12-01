// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBF920.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBA190 OP_decode
#define func_00BBF920 PK_decode_rsa_private_key
#define func_00BC7200 OP_rsa_pkcs1_private_key_decode
#include "pes6/m2c.h"

extern s32 func_00BC7200(void);

s32 func_00BBA190(M2C_UNK, s32, s32, s32, s32, s32);


// src: PES6 src/overlays/https/func_00BBF920.c func_00BBF920
s32 func_00BBF920(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return func_00BBA190(0, func_00BC7200(), arg0, arg1, arg2, arg3);
}
