// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB1F50.c */
/* netdnas: feeds data to a running digest.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_digest.h"

/* Feeds more data into a fingerprint sum. SSL-C's EVP_DigestUpdate: the disc check's list of names it shares with the
   secure web program (netdnas.lib.txt) gives EVP_DigestUpdate this address. That list already holds the name, so the C
   keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1F50.c func_00BB1F50
void func_006E2418(RcomEvpDigest *context, const void *data, u32 size) {
    context->method->update(context->state, data, (u64)size);
}
