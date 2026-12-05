// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_NAME_dup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC3F8.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072047C[];

/* X509_NAME_dup, provider slot 18. */
// src: PES6 src/overlays/https/func_00BAC3F8.c func_00BAC3F8
X509_NAME *SSLCERT_NAME_dup(X509_NAME *name) {
    typedef X509_NAME *(*Operation)(X509_NAME *name);
    Operation operation = (Operation)D_0072047C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x7a);
        return 0;
    }
    return operation(name);
}
