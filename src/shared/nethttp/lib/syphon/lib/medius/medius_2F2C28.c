// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/medius/medius_2F2C28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "syphon/types.h"

typedef struct {
    unsigned int state[4];
    unsigned int count[2];
    unsigned char buffer[64];
} MD5_CTX;


/* MD5Init: sets the initial chaining values and clears the bit count. */
// src: SYPHON src/lib/medius/medius_2F2C28.c md5Init
void md5Init(MD5_CTX* context) {
    context->count[0] = context->count[1] = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
}
