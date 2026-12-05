// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_PKEY_from_binary.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACEB0.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720508[];

/* d2i_PrivateKey, provider slot 51. */
// src: PES6 src/overlays/https/func_00BACEB0.c func_00BACEB0
EVP_PKEY *SSLCERT_PKEY_from_binary(s32 type, EVP_PKEY **key, u8 **input, long length) {
    typedef EVP_PKEY *(*Operation)(s32 type, EVP_PKEY **key, u8 **input, long length);
    Operation operation = (Operation)D_00720508[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6b);
        return 0;
    }
    return operation(type, key, input, length);
}
