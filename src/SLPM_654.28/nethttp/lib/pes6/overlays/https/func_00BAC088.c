// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC088.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC088 SSLCERT_subject_name_cmp
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720458[];


/* X509_subject_name_cmp, provider slot 9. */
// src: PES6 src/overlays/https/func_00BAC088.c func_00BAC088
s32 func_00BAC088(X509 *a, X509 *b) {
    typedef s32 (*Operation)(X509 *a, X509 *b);
    Operation operation = (Operation)D_00720458[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x95);
        return 0;
    }
    return operation(a, b);
}
