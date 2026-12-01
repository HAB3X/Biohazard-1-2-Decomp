// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7E28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC7E28 ssl23_get_cipher
#define func_00BCA090 ssl2_get_cipher
#define func_00BCC148 ssl3_num_ciphers
#define func_00BCC150 ssl3_get_cipher

#include "pes6/https/ssleay_091b_types.h"

extern SSL_CIPHER *func_00BCA090(unsigned int u);
extern int func_00BCC148(void);
extern SSL_CIPHER *func_00BCC150(unsigned int u);


// src: PES6 src/overlays/https/func_00BC7E28.c func_00BC7E28
SSL_CIPHER *func_00BC7E28(unsigned int u) {
    unsigned int uu = func_00BCC148();
    if (u < uu)
        return func_00BCC150(u);
    else
        return func_00BCA090(u - uu);
}
