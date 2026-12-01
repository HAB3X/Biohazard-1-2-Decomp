// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC850.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC850 SSLCERT_STORE_load_locations
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204AC[];


/* X509_STORE_load_locations, provider slot 37. */
// src: PES6 src/overlays/https/func_00BAC850.c func_00BAC850
s32 func_00BAC850(X509_STORE *store, char *file, char *directory) {
    typedef s32 (*Operation)(X509_STORE *store, char *file, char *directory);
    Operation operation = (Operation)D_007204AC[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x67);
        return 0;
    }
    return operation(store, file, directory);
}
