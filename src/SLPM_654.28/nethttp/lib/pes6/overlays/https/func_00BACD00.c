// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACD00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACD00 SSLCERT_do_verify_cb
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204F0[];


/* The certificate provider installs this operation in slot 30. */
// src: PES6 src/overlays/https/func_00BACD00.c func_00BACD00
s32 func_00BACD00(SSL *ssl, RcomCertificateChain *chain, X509_STORE *store, RcomVerifyCallback verify, void *argument, s64 *error) {
    typedef s32(*Operation)(SSL *ssl, RcomCertificateChain *chain, X509_STORE *store, RcomVerifyCallback verify, void *argument, s64 *error);
    Operation operation = (Operation)D_007204F0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x64);
        return 0;
    }
    return operation(ssl, chain, store, verify, argument, error);
}
