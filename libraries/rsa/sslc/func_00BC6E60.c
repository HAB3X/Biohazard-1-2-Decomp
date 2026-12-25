// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC6E60.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   d2i_RSAPrivateKey: decodes a PKCS#1 private key into an RSA object, making one when the caller has none.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; RSA,
   DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides agree a
   shared key over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BBF9F0 PK_decode_rsa_private_key
#define func_00BC0210 R_EITEMS_compact
#define func_00BC6730 RSA_free
#define func_00BC67C8 RSA_new
#include "http/rsa_encoding.h"

/* Reads a packed RSA private key into an RSA record, making it if none is given. Out: the record, or 0.
   @bug: *input is not advanced past the key, unlike SSLeay's d2i functions.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by d2i_PrivateKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC6E60.c func_00BC6E60
struct rsa_st *d2i_RSAPrivateKey(struct rsa_st **owner, u8 **input, long length) {
    u64 consumed;
    struct rsa_st *rsa = 0;

    /* Use the caller's key record, or make a new one. */
    if (owner) {
        rsa = *owner;
    }
    if (!rsa) {
        rsa = (struct rsa_st *)RSA_new();
        if (!rsa) {
            goto done;
        }
    }
    /* Read the key's numbers into the record and tidy its list of parts. On a failure, free a record made here and give
       nothing. The caller's place in the data is not moved on. */
    if (PK_decode_rsa_private_key(((struct HttpsExtendedPropertyContext *)rsa)->parameters, *input, length,
                                  &consumed) ||
        R_EITEMS_compact(((struct HttpsExtendedPropertyContext *)rsa)->parameters, 0)) {
        if (!owner || *owner != rsa) {
            RSA_free(rsa);
        }
        rsa = 0;
    }
/* Give the record to the caller's place as well. */
done:
    if (rsa && owner) {
        *owner = rsa;
    }
    return rsa;
}
