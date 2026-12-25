// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC6F30.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   i2d_RSAPublicKey: encodes a public key as PKCS#1 DER and returns its length, or -1.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BBF920 PK_encode_rsa_public_key
#include "http/rsa_encoding.h"

/* Packs an RSA public key. With no output given it only works out the length. Out: the length, or -1 on failure.
   @bug: *output is not advanced past the key, unlike SSLeay's i2d functions.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by i2d_PublicKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC6F30.c func_00BC6F30
s32 i2d_RSAPublicKey(struct rsa_st *rsa, u8 **output) {
    u64 written;
    s32 length = -1;

    if (!PK_encode_rsa_public_key(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0, &written, 0)) {
        length = (s32)written;
        if (output && PK_encode_rsa_public_key(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *output,
                                               &written, written)) {
            length = -1;
        }
    }
    return length;
}
