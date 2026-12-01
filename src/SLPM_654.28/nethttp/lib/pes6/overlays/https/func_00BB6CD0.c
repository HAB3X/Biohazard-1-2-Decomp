// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6CD0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB6AA8 md2_block
#define func_00BB6CD0 MD2_Final

#include "pes6/https/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);
extern void func_00BB6AA8(MD2_CTX *c, unsigned char *d);


// src: PES6 src/overlays/https/func_00BB6CD0.c func_00BB6CD0
void func_00BB6CD0(unsigned char *md, MD2_CTX *c) {
    int i;
    int v;
    register unsigned char *cp;
    register unsigned int *p1;
    register unsigned int *p2;
    cp = c->data;
    p1 = c->state;
    p2 = c->cksm;
    v = 16 - c->num;
    for (i = c->num; i < 16; i++)
        cp[i] = (unsigned char)v;

    func_00BB6AA8(c, cp);
    for (i = 0; i < 16; i++)
        cp[i] = (unsigned char)p2[i];

    func_00BB6AA8(c, cp);
    for (i = 0; i < 16; i++)
        md[i] = (unsigned char)(p1[i] & 0xff);

    memset((char *)(&c), 0, sizeof(c));
}
