// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7858.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3DAC8 names_cmp
#define func_00BB7858 obj_name_cmp

#include "pes6/https/object_names.h"

extern int strcmp(const char *, const char *);
extern STACK *D_00C3DAC8;

// src: PES6 src/overlays/https/func_00BB7858.c func_00BB7858
int func_00BB7858(OBJ_NAME *a, OBJ_NAME *b) {
    int ret;
    int (*cmp)();
    ret = a->type - b->type;
    if (ret == 0) {
        if ((D_00C3DAC8 != 0) && (D_00C3DAC8->num > a->type)) {
            cmp = (int (*)())D_00C3DAC8->data[a->type];
            ret = cmp(a->name, b->name);
        } else
            ret = strcmp(a->name, b->name);
    }
    return ret;
}
