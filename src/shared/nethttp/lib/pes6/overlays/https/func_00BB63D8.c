// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB63D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB63D8 lh_doall_arg

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BB63D8.c func_00BB63D8
void func_00BB63D8(LHASH *lh, void (*func)(), char *arg) {
    int i;
    LHASH_NODE *a;
    LHASH_NODE *n;
    for (i = lh->num_nodes - 1; i >= 0; i--) {
        a = lh->b[i];
        while (a != 0) {
            n = a->next;
            func(a->data, arg);
            a = n;
        }
    }
}
