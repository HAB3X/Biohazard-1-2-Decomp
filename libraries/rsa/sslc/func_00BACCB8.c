// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BACCB8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_do_application_cb: calls the certificate provider's function in slot 29 (SSL-C installs
   sslcert_do_application_verify_cb there, in SSLCERT_normal_setup); without one it reports a missing callback and
   returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACCB8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204EC[];

/* Hands the other side's chain to the program's own checking function. The secure-connection layer does all its
   certificate work through a table of installed functions, so the certificate code can be swapped; this one calls
   the table's entry for the job. Out: the entry's answer, or 0 when none is installed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BACCB8.c func_00BACCB8
s32 SSLCERT_do_application_cb(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback) {
    typedef s32 (*Operation)(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback);
    Operation operation = (Operation)D_007204EC[0];
    if (!operation) {
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x6f);
        return 0;
    }
    return operation(ssl, chain, callback);
}
