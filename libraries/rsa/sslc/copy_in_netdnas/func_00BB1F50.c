// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB1F50.c */
/* netdnas: feeds data to a running digest.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_digest.h"

/* likely: EVP_DigestUpdate (high; same instructions as nethttp's EVP_DigestUpdate; name held: already a symbol of
   the game) */
/* Feeds more data into a fingerprint sum.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1F50.c func_00BB1F50
void func_006E2418(RcomEvpDigest *context, const void *data, u32 size) {
    context->method->update(context->state, data, (u64)size);
}
