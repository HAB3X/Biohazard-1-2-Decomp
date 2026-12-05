// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_do_application_cb.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACCB8.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204EC[];

/* The certificate provider installs this operation in slot 29. */
// src: PES6 src/overlays/https/func_00BACCB8.c func_00BACCB8
s32 SSLCERT_do_application_cb(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback) {
    typedef s32 (*Operation)(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback);
    Operation operation = (Operation)D_007204EC[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6f);
        return 0;
    }
    return operation(ssl, chain, callback);
}
