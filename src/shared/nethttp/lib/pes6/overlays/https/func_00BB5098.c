// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5098.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB4EA8 CRYPTO_get_ex_data
#define func_00BB5098 CRYPTO_new_ex_data

#include "pes6/https/ssleay_091b_types.h"

extern char *func_00BB4EA8(CRYPTO_EX_DATA *ad, int idx);


// src: PES6 src/overlays/https/func_00BB5098.c func_00BB5098
void func_00BB5098(STACK *meth, char *obj, CRYPTO_EX_DATA *ad) {
    CRYPTO_EX_DATA_FUNCS *m;
    char *ptr;
    int i;
    int max;
    ad->sk = (void *)0;
    if (meth != 0) {
        max = meth->num;
        for (i = 0; i < max; i++) {
            m = (CRYPTO_EX_DATA_FUNCS *)meth->data[i];
            if ((m != 0) && (m->new_func != 0)) {
                ptr = func_00BB4EA8(ad, i);
                m->new_func(obj, ptr, ad, i, m->argl, m->argp);
            }
        }
    }
}
