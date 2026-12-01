// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC3F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC3F8 SSLCERT_NAME_dup
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072047C[];


/* X509_NAME_dup, provider slot 18. */
// src: PES6 src/overlays/https/func_00BAC3F8.c func_00BAC3F8
X509_NAME *func_00BAC3F8(X509_NAME *name) {
    typedef X509_NAME *(*Operation)(X509_NAME *name);
    Operation operation = (Operation)D_0072047C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x7a);
        return 0;
    }
    return operation(name);
}
