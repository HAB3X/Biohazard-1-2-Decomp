// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACB08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACB08 SSLCERT_STORE_CTX_set_ex_data
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204D0[];


/* X509_STORE_CTX_set_ex_data, provider slot 46. */
// src: PES6 src/overlays/https/func_00BACB08.c func_00BACB08
s32 func_00BACB08(X509_STORE_CTX *ctx, s32 index, char *value) {
    typedef s32 (*Operation)(X509_STORE_CTX *ctx, s32 index, char *value);
    Operation operation = (Operation)D_007204D0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x91);
        return 0;
    }
    return operation(ctx, index, value);
}
