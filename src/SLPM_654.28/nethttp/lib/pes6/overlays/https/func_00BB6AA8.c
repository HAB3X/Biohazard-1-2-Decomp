// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6AA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3D6C0 S
#define func_00BB6AA8 md2_block

#include "pes6/https/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);
extern void *memset(void *, int, size_t);
extern unsigned int D_00C3D6C0[256];

// src: PES6 src/overlays/https/func_00BB6AA8.c func_00BB6AA8
void func_00BB6AA8(MD2_CTX *c, unsigned char *d) {
    register unsigned int t;
    register unsigned int *sp1;
    register unsigned int *sp2;
    register int i;
    register int j;
    unsigned int state[48];
    sp1 = c->state;
    sp2 = c->cksm;
    j = sp2[16 - 1];
    for (i = 0; i < 16; i++) {
        state[i] = sp1[i];
        state[i + 16] = (t = d[i]);
        state[i + 32] = t ^ sp1[i];
        j = (sp2[i] ^= D_00C3D6C0[t ^ j]);
    }

    t = 0;
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 48; j += 8) {
            t = (state[j + 0] ^= D_00C3D6C0[t]);
            t = (state[j + 1] ^= D_00C3D6C0[t]);
            t = (state[j + 2] ^= D_00C3D6C0[t]);
            t = (state[j + 3] ^= D_00C3D6C0[t]);
            t = (state[j + 4] ^= D_00C3D6C0[t]);
            t = (state[j + 5] ^= D_00C3D6C0[t]);
            t = (state[j + 6] ^= D_00C3D6C0[t]);
            t = (state[j + 7] ^= D_00C3D6C0[t]);
        }

        t = (t + i) & 0xff;
    }

    memcpy(sp1, state, 16 * (sizeof(unsigned int)));
    memset(state, 0, 48 * (sizeof(unsigned int)));
}
