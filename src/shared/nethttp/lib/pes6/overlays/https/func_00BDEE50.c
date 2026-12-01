// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_0070E370.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C40618 extensions
#define func_00BC0A88 R_free
#define func_00BDA038 sk_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BDA038(STACK *);
extern void func_00BC0A88(void *);
extern STACK *D_00C40618;

// src: PES6 src/overlays/https/func_0070E370.c func_0070E370
void func_0070E370(void) {
    int i;
    if (D_00C40618 != 0) {
        for (i = 0; i < D_00C40618->num; i++)
            func_00BC0A88((char *)D_00C40618->data[i]);

        func_00BDA038(D_00C40618);
        D_00C40618 = (void *)0;
    }
}
