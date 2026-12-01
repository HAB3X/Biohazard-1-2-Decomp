// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACD90.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACD90 SSLCERT_PEM_read_bio_SSLCERT
#define func_00BB3380 ERR_put_error
#include "pes6/rcom_certificate.h"

extern RcomApiFunction D_007204F8[];


/* PEM_read_X509, provider slot 33. */
// src: PES6 src/overlays/https/func_00BACD90.c func_00BACD90
X509 *func_00BACD90(RcomFile *file, X509 **cert, RcomPasswordCallback password) {
    typedef X509 *(*Operation)(RcomFile *file, X509 **cert, RcomPasswordCallback password);
    Operation operation = (Operation)D_007204F8[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x85);
        return 0;
    }
    return operation(file, cert, password);
}
