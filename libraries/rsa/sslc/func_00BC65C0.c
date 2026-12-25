// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC65C0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_enable_RSA: installs SSL's RSA signing and verification functions in the RSA layer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC65C0.c.
   Words: callback: a function handed over to be run later, when something happens; RSA, DSA, DH: key-pair methods; RSA
   and DSA sign and lock data with a public and a secret key, DH lets two sides agree a shared key over an open line.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/signature_methods.h"

extern s32 rsa_sign_cb(s32, const u8 *, u32, u8 *, u32 *, void *);

extern void RSA_set_sign_cb(PalSignMethod);

extern s32 rsa_verify_cb(s32, const u8 *, u32, const u8 *, u32, void *);

extern void RSA_set_verify_cb(PalVerifyMethod);

extern s32 rsa_sign_ASN1_OCTET_STRING_cb(s32, const u8 *, u32, u8 *, u32 *, void *);

extern void RSA_set_ASN1_OCTET_sign_cb(PalSignMethod);

extern s32 rsa_verify_ASN1_OCTET_STRING_cb(s32, const u8 *, u32, const u8 *, u32, void *);

extern void RSA_set_ASN1_OCTET_verify_cb(PalVerifyMethod);

/* Installs the RSA signing and checking functions, so secure connections can use RSA. Out: 1.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by SSL_library_evp_setup.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC65C0.c func_00BC65C0
s32 SSL_enable_RSA(void) {
    RSA_set_sign_cb(rsa_sign_cb);
    RSA_set_verify_cb(rsa_verify_cb);
    RSA_set_ASN1_OCTET_sign_cb(rsa_sign_ASN1_OCTET_STRING_cb);
    RSA_set_ASN1_OCTET_verify_cb(rsa_verify_ASN1_OCTET_STRING_cb);
    return 1;
}
