// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9F80.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD9F40 sk_zero
#define func_00BD9F80 sk_clear

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BD9F40(STACK *st);


// src: PES6 src/overlays/https/func_00BD9F80.c func_00BD9F80
void func_00BD9F80(STACK *st, void (*func)()) {
    int i;
    if (st == 0)
        return;
    for (i = 0; i < st->num; i++)
        if (st->data[i] != 0)
            func(st->data[i]);

    func_00BD9F40(st);
}
