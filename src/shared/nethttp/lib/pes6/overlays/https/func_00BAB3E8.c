// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB3E8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAB3E8 sslcert_do_application_verify_cb
#include "pes6/rcom_certificate.h"


// src: PES6 src/overlays/https/func_00BAB3E8.c func_00BAB3E8
s32 func_00BAB3E8(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback) {
    if (!callback)
        return 0;
    return callback(ssl, chain->certificates, chain->count);
}
