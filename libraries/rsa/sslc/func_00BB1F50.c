// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB1F50.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_DigestUpdate: feeds bytes into the context's digest.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_digest.h"

/* Feeds more data into a fingerprint sum.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1F50.c func_00BB1F50
void EVP_DigestUpdate(RcomEvpDigest *context, const void *data, u32 size) {
    context->method->update(context->state, data, (u64)size);
}
