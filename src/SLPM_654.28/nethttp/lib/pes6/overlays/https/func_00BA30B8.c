// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA30B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2FC0 BIO_ctrl
#define func_00BA30B8 BIO_push

#include "pes6/https/ssleay_091b_types.h"

extern long func_00BA2FC0(BIO *b, int cmd, long larg, char *parg);


// src: PES6 src/overlays/https/func_00BA30B8.c func_00BA30B8
BIO *func_00BA30B8(BIO *b, BIO *bio) {
    BIO *lb;
    if (b == 0)
        return bio;
    lb = b;
    while (lb->next_bio != 0)
        lb = lb->next_bio;

    lb->next_bio = bio;
    if (bio != 0)
        bio->prev_bio = lb;
    func_00BA2FC0(b, 6, 0, (void *)0);
    return b;
}
