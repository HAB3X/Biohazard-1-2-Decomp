// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_NAME_to_binary.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC518.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072048C[];

/* i2d_X509_NAME, provider slot 31. */
// src: PES6 src/overlays/https/func_00BAC518.c func_00BAC518
s32 SSLCERT_NAME_to_binary(X509_NAME *name, u8 **out) {
    typedef s32 (*Operation)(X509_NAME *name, u8 **out);
    Operation operation = (Operation)D_0072048C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x83);
        return 0;
    }
    return operation(name, out);
}
