// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_digest.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABF20.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720444[];

/* X509_digest, provider slot 4. */
// src: PES6 src/overlays/https/func_00BABF20.c func_00BABF20
s32 SSLCERT_digest(X509 *cert, EVP_MD *type, u8 *digest, u32 *length) {
    typedef s32 (*Operation)(X509 *cert, EVP_MD *type, u8 *digest, u32 *length);
    Operation operation = (Operation)D_00720444[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6e);
        return 0;
    }
    return operation(cert, type, digest, length);
}
