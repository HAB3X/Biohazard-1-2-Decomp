// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD930.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAD930 crypto_sslc_random_gen_rand
#define func_00BC0E68 R_rand_bytes
#define func_00BC1088 R_rand_get_default
#include "pes6/types.h"
extern void *func_00BC1088(void);
extern u32 func_00BC0E68(void *, u32, u32);

// src: PES6 src/overlays/https/func_00BAD930.c func_00BAD930
s32 func_00BAD930(void *context, u32 first, u32 second, u32 *out) {
    *out = func_00BC0E68(func_00BC1088(), second, first);
    return 0;
}
