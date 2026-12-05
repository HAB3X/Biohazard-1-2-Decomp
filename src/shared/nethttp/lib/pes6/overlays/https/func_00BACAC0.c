// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSLCERT_STORE_CTX_cleanup_ex_data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACAC0.c. */

/* the donor headers' and sources' names for these */
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204CC[];

/* store context extension cleanup, provider slot 45. */
// src: PES6 src/overlays/https/func_00BACAC0.c func_00BACAC0
s32 SSLCERT_STORE_CTX_cleanup_ex_data(void) {
    typedef s32 (*Operation)(void);
    Operation operation = (Operation)D_007204CC[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8a);
        return 0;
    }
    return operation();
}
