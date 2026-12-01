// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBDD68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BBDD68 PK_CTX_free
#define func_00BBFDA0 R_EITEMS_free
#define func_00BC0A88 R_free
#include "pes6/types.h"
#include "pes6/https/key_object.h"

// src: PES6 src/overlays/https/func_00BBDD68.c func_00BBDD68
void func_00BBDD68(KeyObject *key) {
    const KeyMethods *methods = key->methods;
    if (methods)
        methods->destroy(key);
    if (key->parameters)
        func_00BBFDA0(key->parameters);
    if (key->flags & 1)
        func_00BC0A88(key);
}
