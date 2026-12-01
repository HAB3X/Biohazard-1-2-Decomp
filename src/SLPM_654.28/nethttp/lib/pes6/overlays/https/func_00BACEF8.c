// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACEF8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACEF8 SSLCERT_PKEY_from_PUBKEY_binary
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072050C[];


/* The certificate provider installs this operation in slot 54. */
// src: PES6 src/overlays/https/func_00BACEF8.c func_00BACEF8
EVP_PKEY *func_00BACEF8(s32 type, EVP_PKEY **out, u8 **input, long length) {
    typedef EVP_PKEY *(*Operation)(s32 type, EVP_PKEY **out, u8 **input, long length);
    Operation operation = (Operation)D_0072050C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6c);
        return 0;
    }
    return operation(type, out, input, length);
}
