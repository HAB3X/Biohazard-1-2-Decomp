// cc: ee-gcc2.9-991111 -O2
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACA78.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACA78 SSLCERT_STORE_CTX_get_ex_new_index
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204C8[];


// src: PES6 src/overlays/https/func_00BACA78.c func_00BACA78
s32 func_00BACA78(long number, char *argument, int (*create)(), int (*duplicate)(), void (*destroy)()) {
    typedef s32 (*GetIndex)(long, char *, int (*)(), int (*)(), void (*)());
    GetIndex operation = (GetIndex)D_007204C8[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x66);
        return -1;
    }
    return operation(number, argument, create, duplicate, destroy);
}
