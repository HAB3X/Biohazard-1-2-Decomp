// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABE90.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072043C[];

/* X509_free, provider slot 2. */
// src: PES6 src/overlays/https/func_00BABE90.c func_00BABE90
void SSLCERT_free(X509 *cert) {
    typedef void (*Operation)(X509 *cert);
    Operation operation = (Operation)D_0072043C[0];
    if (operation) {
        operation(cert);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x70);
    }
}
