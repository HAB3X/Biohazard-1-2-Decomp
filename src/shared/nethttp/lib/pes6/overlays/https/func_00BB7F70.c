// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7F70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3EFA0 added
#define func_00BB6148 lh_free
#define func_00BB63D0 lh_doall
#define func_00BB7EF8 cleanup1
#define func_00BB7F18 cleanup2
#define func_00BB7F30 cleanup3
#define func_00BB7F70 OBJ_cleanup

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BB6148(LHASH *lh);
extern void func_00BB63D0(LHASH *lh, void (*func)());
typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;
extern LHASH *D_00C3EFA0;
extern void func_00BB7EF8(ADDED_OBJ *a);
extern void func_00BB7F18(ADDED_OBJ *a);
extern void func_00BB7F30(ADDED_OBJ *a);

// src: PES6 src/overlays/https/func_00BB7F70.c func_00BB7F70
void func_00BB7F70(void) {
    if (D_00C3EFA0 == 0)
        return;
    D_00C3EFA0->down_load = 0;
    func_00BB63D0(D_00C3EFA0, func_00BB7EF8);
    func_00BB63D0(D_00C3EFA0, func_00BB7F18);
    func_00BB63D0(D_00C3EFA0, func_00BB7F30);
    func_00BB6148(D_00C3EFA0);
    D_00C3EFA0 = (void *)0;
}
