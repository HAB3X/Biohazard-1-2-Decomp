// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACE68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACE68 SSLCERT_PKEY_free
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"
extern RcomApiFunction D_00720504[];


/* Provider slot 53: EVP_PKEY_free. */
// src: PES6 src/overlays/https/func_00BACE68.c func_00BACE68
void func_00BACE68(EVP_PKEY *key) {
    typedef void (*Operation)(EVP_PKEY *key);
    Operation operation = (Operation)D_00720504[0];
    if (operation) {
        operation(key);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x86);
    }
}
