// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0AB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BC0AB0 R_remalloc

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);


// src: PES6 src/overlays/https/func_00BC0AB0.c func_00BC0AB0
char *func_00BC0AB0(char *a, int n) {
    if (a != 0)
        func_00BC0A88((char *)a);
    a = (char *)func_00BC0A38(n);
    return a;
}
