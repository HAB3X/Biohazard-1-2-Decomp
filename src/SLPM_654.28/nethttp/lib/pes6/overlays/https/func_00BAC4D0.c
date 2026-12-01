// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC4D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAC4D0 SSLCERT_NAME_from_binary
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_00720488[];


/* d2i_X509_NAME, provider slot 22. */
// src: PES6 src/overlays/https/func_00BAC4D0.c func_00BAC4D0
X509_NAME *func_00BAC4D0(X509_NAME **name, u8 **input, long length) {
    typedef X509_NAME *(*Operation)(X509_NAME **name, u8 **input, long length);
    Operation operation = (Operation)D_00720488[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x7d);
        return 0;
    }
    return operation(name, input, length);
}
