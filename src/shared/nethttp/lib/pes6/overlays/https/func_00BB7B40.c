// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7B40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB62C0 lh_delete
#define func_00BB7B40 OBJ_NAME_remove
#define func_00BC0A88 R_free

#include "pes6/https/object_names.h"

extern void func_00BC0A88(void *);
extern char *func_00BB62C0(LHASH *lh, char *data);
extern LHASH *D_00716FC0;
extern STACK *D_00716FD0;

// src: PES6 src/overlays/https/func_00BB7B40.c func_00BB7B40
int func_00BB7B40(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    void (*f)();
    if (D_00716FC0 == 0)
        return 0;
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    ret = (OBJ_NAME *)func_00BB62C0(D_00716FC0, (char *)(&on));
    if (ret != 0) {
        if ((D_00716FD0 != 0) && (D_00716FD0->num > type)) {
            f = (void (*)())D_00716FD0->data[type];
            f(ret->name, ret->type, ret->data);
        }
        func_00BC0A88((char *)((char *)ret));
        return 1;
    } else
        return 0;
}
