// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB69A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB69A8 MD2_Update
#define func_00BB6AA8 md2_block

#include "pes6/https/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);
extern void func_00BB6AA8(MD2_CTX *c, unsigned char *d);


// src: PES6 src/overlays/https/func_00BB69A8.c func_00BB69A8
void func_00BB69A8(MD2_CTX *c, register unsigned char *data, unsigned long len) {
    register unsigned char *p;
    if (len == 0)
        return;
    p = c->data;
    if (c->num != 0) {
        if ((c->num + len) >= 16) {
            memcpy(&p[c->num], data, 16 - c->num);
            func_00BB6AA8(c, c->data);
            data += 16 - c->num;
            len -= 16 - c->num;
            c->num = 0;
        } else {
            memcpy(&p[c->num], data, (int)len);
            c->num += (int)len;
            return;
        }
    }
    while (len >= 16) {
        func_00BB6AA8(c, data);
        data += 16;
        len -= 16;
    }

    memcpy(p, data, (int)len);
    c->num = (int)len;
}
