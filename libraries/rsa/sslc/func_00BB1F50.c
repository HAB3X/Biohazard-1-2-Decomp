// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB1F50.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_DigestUpdate: feeds bytes into the context's digest.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_digest.h"

/* Feeds more data into a fingerprint sum.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Called by crypto_sslc_digest_update,
   ssl3_finish_mac and 2 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB1F50.c func_00BB1F50
void EVP_DigestUpdate(RcomEvpDigest *context, const void *data, u32 size) {
    context->method->update(context->state, data, (u64)size);
}
