// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_PKEY_reference_inc.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABFF8.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720510[];

/* certificate reference increment, provider slot 7. */
// src: PES6 src/overlays/https/func_00BABFF8.c func_00BABFF8
void SSLCERT_PKEY_reference_inc(X509 *cert) {
    typedef s32 (*Operation)(X509 *cert);
    Operation operation = (Operation)D_00720510[0];
    if (operation) {
        operation(cert);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x88);
    }
}
