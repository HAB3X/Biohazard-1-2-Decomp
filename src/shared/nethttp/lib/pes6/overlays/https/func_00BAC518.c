// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC518.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC518 SSLCERT_NAME_to_binary
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_0072048C[];


/* i2d_X509_NAME, provider slot 31. */
// src: PES6 src/overlays/https/func_00BAC518.c func_00BAC518
s32 func_00BAC518(X509_NAME *name, u8 **out) {
    typedef s32 (*Operation)(X509_NAME *name, u8 **out);
    Operation operation = (Operation)D_0072048C[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x83);
        return 0;
    }
    return operation(name, out);
}
