// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_from_binary_bio.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACDD8.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204FC[];

/* d2i_X509_bio, provider slot 34. */
// src: PES6 src/overlays/https/func_00BACDD8.c func_00BACDD8
X509 *SSLCERT_from_binary_bio(BIO *bio, X509 **cert) {
    typedef X509 *(*Operation)(BIO *bio, X509 **cert);
    Operation operation = (Operation)D_007204FC[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x71);
        return 0;
    }
    return operation(bio, cert);
}
