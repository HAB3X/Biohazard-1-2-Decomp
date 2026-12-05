// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_STORE_CTX_get_current_cert.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACC70.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204E4[];

/* X509_STORE_CTX_get_current_cert, provider slot 59. */
// src: PES6 src/overlays/https/func_00BACC70.c func_00BACC70
X509 *SSLCERT_STORE_CTX_get_current_cert(X509_STORE_CTX *ctx) {
    typedef X509 *(*Operation)(X509_STORE_CTX *ctx);
    Operation operation = (Operation)D_007204E4[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8b);
        return 0;
    }
    return operation(ctx);
}
