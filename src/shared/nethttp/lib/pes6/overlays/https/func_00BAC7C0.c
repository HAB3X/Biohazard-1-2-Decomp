// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC7C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC7C0 SSLCERT_STORE_new
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204A4[];


/* X509_STORE_new, provider slot 35. */
// src: PES6 src/overlays/https/func_00BAC7C0.c func_00BAC7C0
X509_STORE *func_00BAC7C0(void) {
    typedef X509_STORE *(*Operation)(void);
    Operation operation = (Operation)D_007204A4[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x94);
        return 0;
    }
    return operation();
}
