// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9C10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD9C10 sk_delete_ptr
#define func_00BD9C70 sk_delete

#include "pes6/https/ssleay_091b_types.h"

extern char *func_00BD9C70(STACK *st, int loc);


// src: PES6 src/overlays/https/func_00BD9C10.c func_00BD9C10
char *func_00BD9C10(STACK *st, char *p) {
    int i;
    for (i = 0; i < st->num; i++)
        if (st->data[i] == p)
            return func_00BD9C70(st, i);

    return (void *)0;
}
