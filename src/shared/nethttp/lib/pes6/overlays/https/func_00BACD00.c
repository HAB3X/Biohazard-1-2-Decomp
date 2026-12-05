// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_do_verify_cb.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACD00.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204F0[];

/* The certificate provider installs this operation in slot 30. */
// src: PES6 src/overlays/https/func_00BACD00.c func_00BACD00
s32 SSLCERT_do_verify_cb(SSL *ssl, RcomCertificateChain *chain, X509_STORE *store, RcomVerifyCallback verify,
                         void *argument, s64 *error) {
    typedef s32 (*Operation)(SSL *ssl, RcomCertificateChain *chain, X509_STORE *store, RcomVerifyCallback verify,
                             void *argument, s64 *error);
    Operation operation = (Operation)D_007204F0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x64);
        return 0;
    }
    return operation(ssl, chain, store, verify, argument, error);
}
