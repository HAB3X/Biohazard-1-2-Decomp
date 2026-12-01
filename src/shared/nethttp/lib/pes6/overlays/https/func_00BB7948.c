// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7948.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB6378 lh_retrieve
#define func_00BB7688 OBJ_NAME_init
#define func_00BB7948 OBJ_NAME_get

#include "pes6/https/object_names.h"

extern char *func_00BB6378(LHASH *lh, char *data);
extern LHASH *D_00716FC0;
extern int func_00BB7688();

// src: PES6 src/overlays/https/func_00BB7948.c func_00BB7948
char *func_00BB7948(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    int num = 0;
    int alias;
    if (name == 0)
        return (void *)0;
    if ((D_00716FC0 == 0) && (!func_00BB7688()))
        return (void *)0;
    alias = type & 0x8000;
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    for (;;) {
        ret = (OBJ_NAME *)func_00BB6378(D_00716FC0, (char *)(&on));
        if (ret == 0)
            return (void *)0;
        if (ret->alias && (!alias)) {
            if ((++num) > 10)
                return (void *)0;
            on.name = ret->data;
        } else {
            return ret->data;
        }
    }
}
