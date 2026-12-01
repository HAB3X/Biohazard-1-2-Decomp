// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9F40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD9F40 sk_zero

#include "pes6/https/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);


// src: PES6 src/overlays/https/func_00BD9F40.c func_00BD9F40
void func_00BD9F40(STACK *st) {
    if (st == 0)
        return;
    if (st->num <= 0)
        return;
    memset((char *)st->data, 0, (sizeof(st->data)) * st->num);
    st->num = 0;
}
