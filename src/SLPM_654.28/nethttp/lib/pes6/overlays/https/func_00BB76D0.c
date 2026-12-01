// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB76D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3DAC8 names_cmp
#define D_00C3DACC names_hash
#define func_00BB6818 lh_strhash
#define func_00BB76D0 OBJ_NAME_new_index
#define func_00BD9A70 sk_new
#define func_00BD9E98 sk_push

#include "pes6/https/object_names.h"

extern int strcmp(const char *, const char *);
extern unsigned long func_00BB6818(char *c);
extern STACK *func_00BD9A70(int (*cmp)());
extern int func_00BD9E98(STACK *st, char *data);
extern int D_00716FC4;
extern STACK *D_00C3DAC8;
extern STACK *D_00C3DACC;
extern STACK *D_00716FD0;

// src: PES6 src/overlays/https/func_00BB76D0.c func_00BB76D0
int func_00BB76D0(unsigned long (*hash_func)(), int (*cmp_func)(), void (*free_func)()) {
    int ret;
    int i;
    if (D_00716FD0 == ((void *)0)) {
        D_00C3DACC = func_00BD9A70((void *)0);
        D_00C3DAC8 = func_00BD9A70((void *)0);
        D_00716FD0 = func_00BD9A70((void *)0);
    }
    if (((D_00716FD0 == ((void *)0)) || (D_00C3DACC == ((void *)0))) ||
        (D_00C3DAC8 == ((void *)0))) {
        return 0;
    }
    ret = D_00716FC4;
    D_00716FC4++;
    for (i = D_00716FD0->num; i < D_00716FC4; i++) {
        func_00BD9E98(D_00C3DACC, (char *)strcmp);
        func_00BD9E98(D_00C3DAC8, (char *)func_00BB6818);
        func_00BD9E98(D_00716FD0, (void *)0);
    }

    if (hash_func != ((void *)0))
        D_00C3DACC->data[ret] = (char *)hash_func;
    if (cmp_func != ((void *)0))
        D_00C3DAC8->data[ret] = (char *)cmp_func;
    if (free_func != ((void *)0))
        D_00716FD0->data[ret] = (char *)free_func;
    return ret;
}
