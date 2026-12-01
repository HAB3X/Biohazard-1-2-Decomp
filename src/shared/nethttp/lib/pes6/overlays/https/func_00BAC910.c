// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC910.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC910 SSLCERT_STORE_get_by_subject
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204A0[];


/* X509_STORE_get_by_subject, provider slot 27. */
// src: PES6 src/overlays/https/func_00BAC910.c func_00BAC910
s32 func_00BAC910(X509_STORE_CTX *ctx, s32 type, X509_NAME *name, X509_OBJECT *out) {
    typedef s32 (*Operation)(X509_STORE_CTX *ctx, s32 type, X509_NAME *name, X509_OBJECT *out);
    Operation operation = (Operation)D_007204A0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x93);
        return 0;
    }
    return operation(ctx, type, name, out);
}
