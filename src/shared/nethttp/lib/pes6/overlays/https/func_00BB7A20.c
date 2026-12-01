// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7A20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB61D0 lh_insert
#define func_00BB7688 OBJ_NAME_init
#define func_00BB7A20 OBJ_NAME_add
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free

#include "pes6/https/object_names.h"

extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern char *func_00BB61D0(LHASH *lh, char *data);
extern LHASH *D_00716FC0;
extern STACK *D_00716FD0;
extern int func_00BB7688();

// src: PES6 src/overlays/https/func_00BB7A20.c func_00BB7A20
int func_00BB7A20(char *name, int type, char *data) {
    void (*f)();
    OBJ_NAME *onp;
    OBJ_NAME *ret;
    int alias;
    if ((D_00716FC0 == 0) && (!func_00BB7688()))
        return 0;
    alias = type & 0x8000;
    type &= ~0x8000;
    onp = (OBJ_NAME *)func_00BC0A38(sizeof(OBJ_NAME));
    if (onp == 0) {
        return 0;
    }
    onp->name = name;
    onp->alias = alias;
    onp->type = type;
    onp->data = data;
    ret = (OBJ_NAME *)func_00BB61D0(D_00716FC0, (char *)onp);
    if (ret != 0) {
        if ((D_00716FD0 != 0) && (D_00716FD0->num > ret->type)) {
            f = (void (*)())D_00716FD0->data[ret->type];
            f(ret->name, ret->type, ret->data);
        }
        func_00BC0A88((char *)((char *)ret));
    } else {
        if (D_00716FC0->error) {
            return 0;
        }
    }
    return 1;
}
