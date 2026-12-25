// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAB3E8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   sslcert_do_application_verify_cb: hands the certificate chain to the application's verify callback; 0 without one.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB3E8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_certificate.h"

/* Hands the other side's chain of certificates to the program's own checking function. Out: its answer; 0 when there
   is none.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAB3E8.c func_00BAB3E8
s32 sslcert_do_application_verify_cb(SSL *ssl, RcomCertificateChain *chain, RcomChainCallback callback) {
    if (!callback) {
        return 0;
    }
    return callback(ssl, chain->certificates, chain->count);
}
