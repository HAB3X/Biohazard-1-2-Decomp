// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDA038.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A88 R_free
#define func_00BDA038 sk_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);


// src: PES6 src/overlays/https/func_00BDA038.c func_00BDA038
void func_00BDA038(STACK *st) {
    if (st == 0)
        return;
    if (st->data != 0)
        func_00BC0A88((char *)((char *)st->data));
    func_00BC0A88((char *)((char *)st));
}
