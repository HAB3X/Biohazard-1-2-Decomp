// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4FC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB4EA8 CRYPTO_get_ex_data
#define func_00BB4FC0 CRYPTO_free_ex_data
#define func_00BDA038 sk_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BDA038(STACK *);
extern char *func_00BB4EA8(CRYPTO_EX_DATA *ad, int idx);


// src: PES6 src/overlays/https/func_00BB4FC0.c func_00BB4FC0
void func_00BB4FC0(STACK *meth, char *obj, CRYPTO_EX_DATA *ad) {
    CRYPTO_EX_DATA_FUNCS *m;
    char *ptr;
    int i;
    int max;
    if (meth != 0) {
        max = meth->num;
        for (i = 0; i < max; i++) {
            m = (CRYPTO_EX_DATA_FUNCS *)meth->data[i];
            if ((m != 0) && (m->free_func != 0)) {
                ptr = func_00BB4EA8(ad, i);
                m->free_func(obj, ptr, ad, i, m->argl, m->argp);
            }
        }
    }
    if (ad->sk != 0) {
        func_00BDA038(ad->sk);
        ad->sk = (void *)0;
    }
}
