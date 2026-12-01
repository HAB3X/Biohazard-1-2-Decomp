// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACD48.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACD48 SSLCERT_check_private_key
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204F4[];


/* X509_check_private_key, provider slot 32. */
// src: PES6 src/overlays/https/func_00BACD48.c func_00BACD48
s32 func_00BACD48(X509 *cert, EVP_PKEY *key) {
    typedef s32 (*Operation)(X509 *cert, EVP_PKEY *key);
    Operation operation = (Operation)D_007204F4[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6d);
        return 0;
    }
    return operation(cert, key);
}
