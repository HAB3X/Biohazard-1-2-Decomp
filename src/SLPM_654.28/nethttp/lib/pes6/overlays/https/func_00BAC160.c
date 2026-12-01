// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC160.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC160 SSLCERT_get_pubkey
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720464[];


/* X509_get_pubkey, provider slot 12. */
// src: PES6 src/overlays/https/func_00BAC160.c func_00BAC160
EVP_PKEY *func_00BAC160(X509 *cert) {
    typedef EVP_PKEY *(*Operation)(X509 *cert);
    Operation operation = (Operation)D_00720464[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x75);
        return 0;
    }
    return operation(cert);
}
