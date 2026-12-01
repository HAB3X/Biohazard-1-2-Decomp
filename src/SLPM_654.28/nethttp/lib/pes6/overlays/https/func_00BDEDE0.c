// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEDE0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C40618 extensions
#define func_00BD9CF8 sk_find
#define func_00BDEDE0 find_by_nid

#include "pes6/https/ssleay_091b_types.h"

extern int func_00BD9CF8(STACK *st, char *data);
typedef struct x509_extension_method_st {
    int nid;
    int data_type;
    int pack_type;
    void (*ex_clear)();
    int (*ex_get_bool)();
    int (*ex_set_bool)();
    int (*ex_get_str)();
    int (*ex_set_str)();
    char *(*ex_get_struct)();
    int (*ex_set_struct)();
    int (*a2i)();
    int (*i2a)();
} X509_EXTENSION_METHOD;
extern STACK *D_00C40618;

// src: PES6 src/overlays/https/func_00BDEDE0.c func_00BDEDE0
X509_EXTENSION_METHOD *func_00BDEDE0(int nid) {
    X509_EXTENSION_METHOD x;
    int i;
    x.nid = nid;
    if (D_00C40618 == 0)
        return (void *)0;
    i = func_00BD9CF8(D_00C40618, (char *)(&x));
    if (i < 0)
        return (void *)0;
    else
        return (X509_EXTENSION_METHOD *)D_00C40618->data[i];
}
