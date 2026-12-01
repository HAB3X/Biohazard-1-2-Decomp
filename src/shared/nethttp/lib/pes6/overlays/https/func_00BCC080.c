// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC080.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB1E68 EVP_DigestInit
#define func_00BCC080 ssl3_init_finished_mac
#include "pes6/m2c.h"

s32 func_00BB1E68(s32, s32);


// src: PES6 src/overlays/https/func_00BCC080.c func_00BCC080
s32 func_00BCC080(void *arg0) {
    if (func_00BB1E68(M2C_FIELD(M2C_FIELD(arg0, void **, 0x54), s32 *, 0xF8),
                      M2C_FIELD(M2C_FIELD(arg0, void **, 0xDC), s32 *, 0x104)) == 0) {
        return 0;
    }
    return func_00BB1E68(M2C_FIELD(M2C_FIELD(arg0, void **, 0x54), s32 *, 0xFC),
                         M2C_FIELD(M2C_FIELD(arg0, void **, 0xDC), s32 *, 0x108)) != 0;
}
