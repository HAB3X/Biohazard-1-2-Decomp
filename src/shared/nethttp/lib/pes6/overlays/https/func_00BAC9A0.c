// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_STORE_CTX_init.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC9A0.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204BC[];

/* X509_STORE_CTX_init, provider slot 41. */
// src: PES6 src/overlays/https/func_00BAC9A0.c func_00BAC9A0
void SSLCERT_STORE_CTX_init(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain) {
    typedef void (*Operation)(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain);
    Operation operation = (Operation)D_007204BC[0];
    if (operation) {
        operation(ctx, store, cert, chain);
    } else {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8f);
    }
}
