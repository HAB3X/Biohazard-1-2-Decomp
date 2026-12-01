// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4EA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB4EA8 CRYPTO_get_ex_data

#include "pes6/https/ssleay_091b_types.h"


// src: PES6 src/overlays/https/func_00BB4EA8.c func_00BB4EA8
char *func_00BB4EA8(CRYPTO_EX_DATA *ad, int idx) {
    if (ad->sk == 0)
        return 0;
    else if (idx >= ad->sk->num)
        return 0;
    else
        return ad->sk->data[idx];
}
