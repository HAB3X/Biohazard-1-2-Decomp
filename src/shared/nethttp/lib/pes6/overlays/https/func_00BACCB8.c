// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACCB8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACCB8 SSLCERT_do_application_cb
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204EC[];


/* The certificate provider installs this operation in slot 29. */
// src: PES6 src/overlays/https/func_00BACCB8.c func_00BACCB8
s32 func_00BACCB8(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback) {
    typedef s32(*Operation)(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback);
    Operation operation = (Operation)D_007204EC[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6f);
        return 0;
    }
    return operation(ssl, chain, callback);
}
