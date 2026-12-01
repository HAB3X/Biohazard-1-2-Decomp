// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA42B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA42B0 BN_clear_free
#define func_00BC0A88 R_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);
extern void *memset(void *, int, size_t);


// src: PES6 src/overlays/https/func_00BA42B0.c func_00BA42B0
void func_00BA42B0(BIGNUM *a) {
    int i;
    if (a == 0)
        return;
    if (a->d != 0) {
        memset(a->d, 0, a->max * (sizeof(a->d[0])));
        if (!(a->flags & 0x02))
            func_00BC0A88((char *)a->d);
    }
    i = a->flags & 0x01;
    memset(a, 0, sizeof(BIGNUM));
    if (i)
        func_00BC0A88((char *)a);
}
