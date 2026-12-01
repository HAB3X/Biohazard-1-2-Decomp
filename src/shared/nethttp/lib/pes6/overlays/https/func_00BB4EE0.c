// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4EE0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB4DB8 CRYPTO_set_ex_data
#define func_00BB4EA8 CRYPTO_get_ex_data
#define func_00BB4EE0 CRYPTO_dup_ex_data

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BB4DB8(CRYPTO_EX_DATA *ad, int idx, char *val);
extern char *func_00BB4EA8(CRYPTO_EX_DATA *ad, int idx);


// src: PES6 src/overlays/https/func_00BB4EE0.c func_00BB4EE0
int func_00BB4EE0(STACK *meth, CRYPTO_EX_DATA *to, CRYPTO_EX_DATA *from) {
    int i;
    int j;
    int m;
    int r;
    CRYPTO_EX_DATA_FUNCS *mm;
    char *from_d;
    if (meth == 0)
        return 1;
    if (from->sk == 0)
        return 1;
    m = meth->num;
    j = from->sk->num;
    for (i = 0; i < j; i++) {
        from_d = func_00BB4EA8(from, i);
        if (i < m) {
            mm = (CRYPTO_EX_DATA_FUNCS *)meth->data[i];
            if (mm->dup_func != 0)
                r = mm->dup_func(to, from, (char **)(&from_d), i, mm->argl, mm->argp);
        }
        func_00BB4DB8(to, i, from_d);
    }

    return 1;
}
