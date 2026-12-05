// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABE48.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720438[];

/* X509_new, provider slot 1. */
// src: PES6 src/overlays/https/func_00BABE48.c func_00BABE48
X509 *SSLCERT_new(void) {
    typedef X509 *(*Operation)(void);
    Operation operation = (Operation)D_00720438[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x84);
        return 0;
    }
    return operation();
}
