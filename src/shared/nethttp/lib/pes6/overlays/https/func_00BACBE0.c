// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_STORE_CTX_set_error.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACBE0.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204DC[];

/* X509_STORE_CTX_set_error, provider slot 49. */
// src: PES6 src/overlays/https/func_00BACBE0.c func_00BACBE0
void SSLCERT_STORE_CTX_set_error(X509_STORE_CTX *ctx, s32 error) {
    typedef void (*Operation)(X509_STORE_CTX *ctx, s32 error);
    Operation operation = (Operation)D_007204DC[0];
    if (operation) {
        operation(ctx, error);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x90);
    }
}
