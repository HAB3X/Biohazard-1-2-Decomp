// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7948.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C3DAC0 D_00756690
#define func_00BB6378 func_006E6368
#define func_00BB7688 func_006E7678

#include "pes6/https/object_names.h"

extern char *func_00BB6378(LHASH *lh, char *data);
extern LHASH *D_00C3DAC0;
extern int func_00BB7688();

// src: PES6 src/overlays/https/func_00BB7948.c func_00BB7948
char *func_006E7938(char *name, int type) {
    OBJ_NAME on;
    OBJ_NAME *ret;
    int num = 0;
    int alias;
    if (name == 0)
        return (void *)0;
    if ((D_00C3DAC0 == 0) && (!func_00BB7688()))
        return (void *)0;
    alias = type & 0x8000;
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    for (;;) {
        ret = (OBJ_NAME *)func_00BB6378(D_00C3DAC0, (char *)(&on));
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
