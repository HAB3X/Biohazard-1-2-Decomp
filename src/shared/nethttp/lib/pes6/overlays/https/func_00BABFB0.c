// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_from_binary.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABFB0.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072044C[];

/* d2i_X509, provider slot 6. */
// src: PES6 src/overlays/https/func_00BABFB0.c func_00BABFB0
X509 *SSLCERT_from_binary(X509 **cert, u8 **input, long length) {
    typedef X509 *(*Operation)(X509 **cert, u8 **input, long length);
    Operation operation = (Operation)D_0072044C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x69);
        return 0;
    }
    return operation(cert, input, length);
}
