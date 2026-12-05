// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_get_subject_name.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC118.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720460[];

/* X509_get_subject_name, provider slot 11. */
// src: PES6 src/overlays/https/func_00BAC118.c func_00BAC118
X509_NAME *SSLCERT_get_subject_name(X509 *cert) {
    typedef X509_NAME *(*Operation)(X509 *cert);
    Operation operation = (Operation)D_00720460[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x78);
        return 0;
    }
    return operation(cert);
}
