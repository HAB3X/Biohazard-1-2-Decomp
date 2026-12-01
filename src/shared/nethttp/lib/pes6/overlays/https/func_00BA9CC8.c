// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9CC8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA9CC8 mem_new
#define func_00BAA530 BUF_MEM_new

#include "pes6/https/ssleay_091b_types.h"

extern BUF_MEM *func_00BAA530(void);


// src: PES6 src/overlays/https/func_00BA9CC8.c func_00BA9CC8
int func_00BA9CC8(BIO *bi) {
    BUF_MEM *b;
    if ((b = func_00BAA530()) == 0)
        return 0;
    bi->shutdown = 1;
    bi->init = 1;
    bi->num = -1;
    bi->ptr = (char *)b;
    return 1;
}
