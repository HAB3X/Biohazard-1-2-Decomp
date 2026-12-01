// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACC28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACC28 SSLCERT_STORE_CTX_get_error_depth
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204E0[];


/* X509_STORE_CTX_get_error_depth, provider slot 50. */
// src: PES6 src/overlays/https/func_00BACC28.c func_00BACC28
s32 func_00BACC28(X509_STORE_CTX *ctx) {
    typedef s32 (*Operation)(X509_STORE_CTX *ctx);
    Operation operation = (Operation)D_007204E0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8d);
        return 0;
    }
    return operation(ctx);
}
