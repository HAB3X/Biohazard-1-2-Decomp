// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4F20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD4F20 des_is_weak_key

#include "pes6/https/ssleay_091b_types.h"

int func_001C4698__as_memcmp(const void *, const void *, size_t) __asm__("memcmp");
extern int func_001C4698__as_memcmp(const void *, const void *, size_t);
extern des_cblock D_00719280[16];

// src: PES6 src/overlays/https/func_00BD4F20.c func_00BD4F20
int func_00BD4F20(des_cblock *key) {
    int i;
    for (i = 0; i < 16; i++)
        if (func_001C4698__as_memcmp(D_00719280[i], key, sizeof(des_cblock)) == 0)
            return 1;

    return 0;
}
