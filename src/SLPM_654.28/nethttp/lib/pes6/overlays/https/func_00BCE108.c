// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE108.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCE108 ssl_cipher_id_cmp

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BCE108.c func_00BCE108
int func_00BCE108(const SSL_CIPHER *a, const SSL_CIPHER *b) {
    long difference = a->id - b->id;
    if (difference == 0)
        return 0;
    return difference > 0 ? 1 : -1;
}
