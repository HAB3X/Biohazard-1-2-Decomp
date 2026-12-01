// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC9A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC9A0 SSLCERT_STORE_CTX_init
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204BC[];


/* X509_STORE_CTX_init, provider slot 41. */
// src: PES6 src/overlays/https/func_00BAC9A0.c func_00BAC9A0
void func_00BAC9A0(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain) {
    typedef void (*Operation)(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain);
    Operation operation = (Operation)D_007204BC[0];
    if (operation) {
        operation(ctx, store, cert, chain);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8f);
    }
}
