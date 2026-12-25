// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAB6B8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   sslcert_do_d2i_PublicKey: decodes a DER public key info record into an EVP key, replacing *out and holding a
   second reference for it. The type argument is not used.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB6B8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; EVP: SSL-C's
   one front door to every scrambling and fingerprint method; reference count: how many parts of the program still use a
   record; it is freed when that reaches 0. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_certificate.h"

extern X509_PUBKEY *d2i_X509_PUBKEY(X509_PUBKEY **key, u8 **input, long length);

extern EVP_PKEY *X509_PUBKEY_get(X509_PUBKEY *key);

extern void SSLCERT_PKEY_free(EVP_PKEY *key);

extern void SSLCERT_PKEY_reference_inc(EVP_PKEY *key);

extern void X509_PUBKEY_free(X509_PUBKEY *key);

/* Reads a packed public key (in the form certificates carry) into a key record. Out: the key, or 0.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAB6B8.c func_00BAB6B8
EVP_PKEY *sslcert_do_d2i_PublicKey(s32 type, EVP_PKEY **out, u8 **input, long length) {
    X509_PUBKEY *encoded;
    EVP_PKEY *key;
    encoded = d2i_X509_PUBKEY(0, input, length);
    if (!encoded) {
        return 0;
    }
    key = X509_PUBKEY_get(encoded);
    if (out && key) {
        if (*out) {
            SSLCERT_PKEY_free(*out);
        }
        *out = key;
        SSLCERT_PKEY_reference_inc(key);
    }
    X509_PUBKEY_free(encoded);
    return key;
}
