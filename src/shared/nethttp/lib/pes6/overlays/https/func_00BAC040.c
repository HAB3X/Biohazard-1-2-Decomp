// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC040.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC040 SSLCERT_get_signature_type
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"
extern RcomApiFunction D_00720454[];


/* Provider slot 8: X509_get_signature_type. */
// src: PES6 src/overlays/https/func_00BAC040.c func_00BAC040
s32 func_00BAC040(X509 *cert) {
    typedef s32 (*Operation)(X509 *cert);
    Operation operation = (Operation)D_00720454[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x77);
        return 0;
    }
    return operation(cert);
}
