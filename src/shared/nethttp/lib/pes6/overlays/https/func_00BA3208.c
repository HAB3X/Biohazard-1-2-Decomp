// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3208.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA28B0 BIO_set_flags
#define func_00BA2928 BIO_get_retry_flags
#define func_00BA3208 BIO_copy_next_retry
#include "pes6/m2c.h"

extern void func_00BA28B0(void *, s32);
extern s32 func_00BA2928(void *);


// src: PES6 src/overlays/https/func_00BA3208.c func_00BA3208
void func_00BA3208(s32 arg0) {
    func_00BA28B0((void *)arg0, func_00BA2928(M2C_FIELD(arg0, void **, 0x24)));
    M2C_FIELD(arg0, s32 *, 0x18) = (s32)M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x18);
}
