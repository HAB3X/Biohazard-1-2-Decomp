// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4558.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA42B0 BN_clear_free
#define func_00BA4558 BN_CTX_free
#define func_00BC0A88 R_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);
extern void func_00BA42B0(BIGNUM *a);


// src: PES6 src/overlays/https/func_00BA4558.c func_00BA4558
void func_00BA4558(BN_CTX *c) {
    int i;
    for (i = 0; i < 12; i++)
        func_00BA42B0(&c->bn[i]);

    if (c->flags & 0x01)
        func_00BC0A88((char *)c);
}
