// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3138.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2FC0 BIO_ctrl
#define func_00BA3138 BIO_pop

#include "pes6/https/ssleay_091b_types.h"

extern long func_00BA2FC0(BIO *b, int cmd, long larg, char *parg);


// src: PES6 src/overlays/https/func_00BA3138.c func_00BA3138
BIO *func_00BA3138(BIO *b) {
    BIO *ret;
    if (b == 0)
        return (void *)0;
    ret = b->next_bio;
    if (b->prev_bio != 0)
        b->prev_bio->next_bio = b->next_bio;
    if (b->next_bio != 0)
        b->next_bio->prev_bio = b->prev_bio;
    b->next_bio = (void *)0;
    b->prev_bio = (void *)0;
    func_00BA2FC0(b, 7, 0, (void *)0);
    return ret;
}
