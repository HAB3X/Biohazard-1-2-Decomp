// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9D18.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA9D18 mem_free
#define func_00BAA588 BUF_MEM_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BAA588(BUF_MEM *a);


// src: PES6 src/overlays/https/func_00BA9D18.c func_00BA9D18
int func_00BA9D18(BIO *a) {
    if (a == 0)
        return 0;
    if (a->shutdown) {
        if (a->init && (a->ptr != 0)) {
            func_00BAA588((BUF_MEM *)a->ptr);
            a->ptr = (void *)0;
        }
    }
    return 1;
}
