// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF1A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2B20 BIO_free
#define func_00BA3138 BIO_pop
#define func_00BCF1A8 ssl_free_wbio_buffer
#include "pes6/m2c.h"

extern void func_00BA2B20(s32);

s32 func_00BA3138(s32);


// src: PES6 src/overlays/https/func_00BCF1A8.c func_00BCF1A8
void func_00BCF1A8(void *arg0) {
    s32 temp_a0;
    s32 temp_v0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_a0 != 0) {
        if (temp_a0 == M2C_FIELD(arg0, s32 *, 0x10)) {
            temp_v0 = func_00BA3138(temp_a0);
            if (temp_v0 != 0) {
                M2C_FIELD(arg0, s32 *, 0x10) = temp_v0;
            }
        }
        func_00BA2B20(M2C_FIELD(arg0, s32 *, 0x14));
        M2C_FIELD(arg0, s32 *, 0x14) = 0;
    }
}
