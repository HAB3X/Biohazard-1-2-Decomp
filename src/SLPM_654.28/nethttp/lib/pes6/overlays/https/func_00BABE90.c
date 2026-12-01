// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABE90.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BABE90 SSLCERT_free
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072043C[];


/* X509_free, provider slot 2. */
// src: PES6 src/overlays/https/func_00BABE90.c func_00BABE90
void func_00BABE90(X509 *cert) {
    typedef void (*Operation)(X509 *cert);
    Operation operation = (Operation)D_0072043C[0];
    if (operation) {
        operation(cert);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x70);
    }
}
