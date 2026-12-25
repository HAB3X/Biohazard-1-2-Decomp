// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDCEB8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   X509_get_notBefore_buf: prints a certificate's start time into a buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCEB8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

s32 BIO_new(s32);

M2C_UNK BIO_free(s32);

M2C_UNK BIO_gets(s32, s8 *, s32);

extern s32 *BIO_s_mem(void);

s32 ASN1_UTCTIME_print(s32, s32);

s32 X509_get_notBefore(s32);

/* Writes the date a certificate starts to be valid into the caller's memory in a readable form. Out: that memory, or
   nothing on failure.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by print_cert_info.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDCEB8.c func_00BDCEB8
s8 *X509_get_notBefore_buf(s32 cert, s8 *buffer, s32 size) {
    s32 bio;

    *buffer = 0;
    bio = BIO_new(BIO_s_mem());
    if (bio != 0) {
        if (ASN1_UTCTIME_print(bio, X509_get_notBefore(cert)) != 0) {
            BIO_gets(bio, buffer, size);
            BIO_free(bio);
            return buffer;
        }
        BIO_free(bio);
        return NULL;
    }
    return NULL;
}
