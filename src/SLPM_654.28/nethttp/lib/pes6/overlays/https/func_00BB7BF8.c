// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7BF8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00CC9628 free_type
#define func_00BB7B40 OBJ_NAME_remove
#define func_00BB7BF8 names_lh_free

#include "pes6/https/object_names.h"
extern int D_00CC9628;
extern int func_00BB7B40(const char *, int);

// src: PES6 src/overlays/https/func_00BB7BF8.c func_00BB7BF8
void func_00BB7BF8(OBJ_NAME *entry) {
    if (D_00CC9628 < 0 || D_00CC9628 == entry->type)
        func_00BB7B40(entry->name, entry->type);
}
