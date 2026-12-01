// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBDD20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBDD20 PK_CTX_new
#define func_00BC0A38 R_malloc
#include "pes6/types.h"
#include "pes6/https/key_object.h"

// src: PES6 src/overlays/https/func_00BBDD20.c func_00BBDD20
KeyObject *func_00BBDD20(void) {
    KeyObject *key = func_00BC0A38(sizeof(KeyObject));
    KeyObject *result = 0;
    if (key) {
        key->flags = 1;
        key->methods = &D_00718548;
        key->parameters = 0;
        key->privateData = 0;
        result = key;
    }
    return result;
}
