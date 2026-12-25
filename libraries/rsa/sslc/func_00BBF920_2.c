// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBF920_2.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   PK_decode_rsa_private_key: PKCS#1 DER decoding of an RSA private key through OP_decode.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBF920.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern s32 OP_rsa_pkcs1_private_key_decode(void);

s32 OP_decode(M2C_UNK, s32, s32, s32, s32, s32);

/* Reads a packed RSA private key, by running the unpacking script for it.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by d2i_RSAPrivateKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBF920.c func_00BBF920
s32 PK_decode_rsa_private_key(s32 key, s32 buffer, s32 length, s32 mode) {
    return OP_decode(0, OP_rsa_pkcs1_private_key_decode(), key, buffer, length, mode);
}
