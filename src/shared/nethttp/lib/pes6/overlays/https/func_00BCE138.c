// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE138.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCE138 ssl_cipher_ptr_id_cmp

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BCE138.c func_00BCE138
int func_00BCE138(SSL_CIPHER **ap, SSL_CIPHER **bp) {
    long l;
    l = (*ap)->id - (*bp)->id;
    if (l == 0L)
        return 0;
    else
        return (l > 0) ? (1) : (-1);
}
