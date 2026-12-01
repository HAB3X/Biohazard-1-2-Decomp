// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6958.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB6958 MD2_Init

#include "pes6/https/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);


// src: PES6 src/overlays/https/func_00BB6958.c func_00BB6958
void func_00BB6958(MD2_CTX *c) {
    c->num = 0;
    memset(c->state, 0, 16 * (sizeof(unsigned int)));
    memset(c->cksm, 0, 16 * (sizeof(unsigned int)));
    memset(c->data, 0, 16);
}
