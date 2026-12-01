// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7E78.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC7E78 ssl23_get_cipher_by_char
#define func_00BCA240 ssl2_get_cipher_by_char
#define func_00BCC148 ssl3_num_ciphers
#define func_00BCC8F0 ssl3_get_cipher_by_char

#include "pes6/https/ssleay_091b_types.h"

extern SSL_CIPHER *func_00BCA240(unsigned char *p);
extern SSL_CIPHER *func_00BCC8F0(unsigned char *p);
extern int func_00BCC148(void);


// src: PES6 src/overlays/https/func_00BC7E78.c func_00BC7E78
SSL_CIPHER *func_00BC7E78(unsigned char *p) {
    SSL_CIPHER c;
    SSL_CIPHER *cp;
    unsigned long id;
    int n;
    n = func_00BCC148();
    id = ((0x03000000 | (((unsigned long)p[0]) << 16L)) | (((unsigned long)p[1]) << 8L)) |
         ((unsigned long)p[2]);
    c.id = id;
    cp = func_00BCC8F0(p);
    if (cp == 0)
        cp = func_00BCA240(p);
    return cp;
}
