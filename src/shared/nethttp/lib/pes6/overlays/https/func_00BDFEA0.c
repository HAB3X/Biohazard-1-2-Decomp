// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFEA0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9FFD8 X509_NAME_free
#define func_00BD9A70 sk_new
#define func_00BD9E98 sk_push
#define func_00BDA010 sk_pop_free
#define func_00BDFEA0 X509_NAME_dup_stack

#include "pes6/https/ssleay_091b_types.h"

extern STACK *func_00BD9A70(int (*cmp)());
extern void func_00BDA010(STACK *st, void (*func)());
extern int func_00BD9E98(STACK *st, char *data);
typedef struct X509_name_st {
    STACK *entries;
    int modified;
    char *bytes;
    unsigned long hash;
} X509_NAME;
extern X509_NAME *func_0070D3A8(X509_NAME *xn);
extern void func_00B9FFD8(X509_NAME *a);

// src: PES6 src/overlays/https/func_00BDFEA0.c func_00BDFEA0
STACK *func_00BDFEA0(STACK *sk) {
    int i;
    STACK *ret;
    X509_NAME *name;
    ret = func_00BD9A70(0);
    for (i = 0; i < sk->num; i++) {
        name = func_0070D3A8((X509_NAME *)sk->data[i]);
        if ((name == 0) || (!func_00BD9E98(ret, (char *)name))) {
            func_00BDA010(ret, func_00B9FFD8);
            return (void *)0;
        }
    }

    return ret;
}
