// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABF20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BABF20 SSLCERT_digest
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720444[];


/* X509_digest, provider slot 4. */
// src: PES6 src/overlays/https/func_00BABF20.c func_00BABF20
s32 func_00BABF20(X509 *cert, EVP_MD *type, u8 *digest, u32 *length) {
    typedef s32 (*Operation)(X509 *cert, EVP_MD *type, u8 *digest, u32 *length);
    Operation operation = (Operation)D_00720444[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6e);
        return 0;
    }
    return operation(cert, type, digest, length);
}
