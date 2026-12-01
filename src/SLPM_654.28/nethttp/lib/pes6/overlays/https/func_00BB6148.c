// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6148.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB6148 lh_free
#define func_00BC0A88 R_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00BB6148.c func_00BB6148
void func_00BB6148(LHASH *lh) {
    unsigned int i;
    LHASH_NODE *n;
    LHASH_NODE *nn;
    for (i = 0; i < lh->num_nodes; i++) {
        n = lh->b[i];
        while (n != 0) {
            nn = n->next;
            func_00BC0A88((char *)n);
            n = nn;
        }
    }

    func_00BC0A88((char *)((char *)lh->b));
    func_00BC0A88((char *)((char *)lh));
}
