// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC9F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCC9F8 ssl3_put_cipher_by_char

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BCC9F8.c func_00BCC9F8
int func_00BCC9F8(SSL_CIPHER *c, unsigned char *p) {
    long l;
    if (p != 0) {
        l = c->id;
        if ((l & 0xff000000) != 0x03000000)
            return 0;
        p[0] = ((unsigned char)(l >> 8L)) & 0xFF;
        p[1] = ((unsigned char)l) & 0xFF;
    }
    return 2;
}
