// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_to_binary.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABF68.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720448[];

/* i2d_X509, provider slot 5. */
// src: PES6 src/overlays/https/func_00BABF68.c func_00BABF68
s32 SSLCERT_to_binary(X509 *cert, u8 **out) {
    typedef s32 (*Operation)(X509 *cert, u8 **out);
    Operation operation = (Operation)D_00720448[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6a);
        return 0;
    }
    return operation(cert, out);
}
