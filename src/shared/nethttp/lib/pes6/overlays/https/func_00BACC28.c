// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_STORE_CTX_get_error_depth.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACC28.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204E0[];

/* X509_STORE_CTX_get_error_depth, provider slot 50. */
// src: PES6 src/overlays/https/func_00BACC28.c func_00BACC28
s32 SSLCERT_STORE_CTX_get_error_depth(X509_STORE_CTX *ctx) {
    typedef s32 (*Operation)(X509_STORE_CTX *ctx);
    Operation operation = (Operation)D_007204E0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8d);
        return 0;
    }
    return operation(ctx);
}
