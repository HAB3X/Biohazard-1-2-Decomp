// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE8E8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDE8E8 X509v3_get_ext

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BDE8E8.c func_00BDE8E8
X509_EXTENSION *func_00BDE8E8(STACK *x, int loc) {
    if (((x == 0) || (x->num <= loc)) || (loc < 0))
        return (void *)0;
    else
        return (X509_EXTENSION *)x->data[loc];
}
