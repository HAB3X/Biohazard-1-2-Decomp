// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_NAME_hash.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC440.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720480[];

/* X509_NAME_hash, provider slot 19. */
// src: PES6 src/overlays/https/func_00BAC440.c func_00BAC440
unsigned long SSLCERT_NAME_hash(X509_NAME *name) {
    typedef unsigned long (*Operation)(X509_NAME *name);
    Operation operation = (Operation)D_00720480[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x81);
        return 0;
    }
    return operation(name);
}
