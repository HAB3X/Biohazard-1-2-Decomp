// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_PKEY_from_PUBKEY_binary.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACEF8.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072050C[];

/* The certificate provider installs this operation in slot 54. */
// src: PES6 src/overlays/https/func_00BACEF8.c func_00BACEF8
EVP_PKEY *SSLCERT_PKEY_from_PUBKEY_binary(s32 type, EVP_PKEY **out, u8 **input, long length) {
    typedef EVP_PKEY *(*Operation)(s32 type, EVP_PKEY **out, u8 **input, long length);
    Operation operation = (Operation)D_0072050C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6c);
        return 0;
    }
    return operation(type, out, input, length);
}
