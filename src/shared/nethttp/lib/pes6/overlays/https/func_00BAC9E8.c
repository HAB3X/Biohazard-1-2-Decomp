// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC9E8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC9E8 SSLCERT_STORE_CTX_free
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204C0[];


/* X509_STORE_CTX_free, provider slot 42. */
// src: PES6 src/overlays/https/func_00BAC9E8.c func_00BAC9E8
void func_00BAC9E8(X509_STORE_CTX *ctx) {
    typedef void (*Operation)(X509_STORE_CTX *ctx);
    Operation operation = (Operation)D_007204C0[0];
    if (operation) {
        operation(ctx);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x98);
    }
}
