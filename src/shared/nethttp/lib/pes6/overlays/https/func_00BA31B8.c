// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA31B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2B20 BIO_free
#define func_00BA31B8 BIO_free_all

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BA2B20(BIO *a);


// src: PES6 src/overlays/https/func_00BA31B8.c func_00BA31B8
void func_00BA31B8(BIO *bio) {
    BIO *b;
    int ref;
    while (bio != 0) {
        b = bio;
        ref = b->references;
        bio = bio->next_bio;
        func_00BA2B20(b);
        if (ref > 1)
            break;
    }
}
