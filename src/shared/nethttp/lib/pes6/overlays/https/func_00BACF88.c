// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACF88.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACF88 SSLCERT_get_version
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"
extern RcomApiFunction D_00720514[];


/* Provider slot 56: X509_get_version. */
// src: PES6 src/overlays/https/func_00BACF88.c func_00BACF88
s64 func_00BACF88(X509 *cert) {
    typedef s64 (*Operation)(X509 *cert);
    Operation operation = (Operation)D_00720514[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x97);
        return 0;
    }
    return operation(cert);
}
