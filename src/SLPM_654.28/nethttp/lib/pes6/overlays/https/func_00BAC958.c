// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC958.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC958 SSLCERT_STORE_CTX_new
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204B8[];


/* X509_STORE_CTX_new, provider slot 40. */
// src: PES6 src/overlays/https/func_00BAC958.c func_00BAC958
X509_STORE_CTX *func_00BAC958(void) {
    typedef X509_STORE_CTX *(*Operation)(void);
    Operation operation = (Operation)D_007204B8[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x99);
        return 0;
    }
    return operation();
}
