// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6378.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB6378 lh_retrieve
#define func_00BB6710 getrn

#include "pes6/https/ssleay_091b_types.h"

extern LHASH_NODE **func_00BB6710(LHASH *lh, char *data, unsigned long *rhash);


// src: PES6 src/overlays/https/func_00BB6378.c func_00BB6378
char *func_00BB6378(LHASH *lh, char *data) {
    unsigned long hash;
    LHASH_NODE **rn;
    char *ret;
    lh->error = 0;
    rn = func_00BB6710(lh, data, &hash);
    if ((*rn) == 0) {
        lh->num_retrieve_miss++;
        return (void *)0;
    } else {
        ret = (*rn)->data;
        lh->num_retrieve++;
    }
    return ret;
}
