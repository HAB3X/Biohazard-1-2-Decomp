// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACBE0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACBE0 SSLCERT_STORE_CTX_set_error
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204DC[];


/* X509_STORE_CTX_set_error, provider slot 49. */
// src: PES6 src/overlays/https/func_00BACBE0.c func_00BACBE0
void func_00BACBE0(X509_STORE_CTX *ctx, s32 error) {
    typedef void (*Operation)(X509_STORE_CTX *ctx, s32 error);
    Operation operation = (Operation)D_007204DC[0];
    if (operation) {
        operation(ctx, error);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x90);
    }
}
