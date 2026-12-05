// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_STORE_get_by_subject.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC910.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204A0[];

/* X509_STORE_get_by_subject, provider slot 27. */
// src: PES6 src/overlays/https/func_00BAC910.c func_00BAC910
s32 SSLCERT_STORE_get_by_subject(X509_STORE_CTX *ctx, s32 type, X509_NAME *name, X509_OBJECT *out) {
    typedef s32 (*Operation)(X509_STORE_CTX *ctx, s32 type, X509_NAME *name, X509_OBJECT *out);
    Operation operation = (Operation)D_007204A0[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x93);
        return 0;
    }
    return operation(ctx, type, name, out);
}
