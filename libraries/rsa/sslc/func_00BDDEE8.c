// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDDEE8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_digest: a digest of the DER certificate.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDEE8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; digest: a
   fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); stack (sk_): SSL-C's growable
   list of pointers. Other words: libraries/README.md. */

#include "nethttp/sslc/asn1.h"

typedef struct env_md_st EVP_MD;

typedef struct X509_name_st X509_NAME;

typedef struct x509_st X509;

extern int i2d_X509(X509 *a, unsigned char **pp);

/* Works out a certificate's fingerprint with a given method. Out: 1, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there. */
// src: PES6 src/overlays/https/func_00BDDEE8.c func_00BDDEE8
int X509_digest(X509 *data, EVP_MD *type, unsigned char *md, unsigned int *len) {
    return ASN1_digest((int (*)())i2d_X509, type, (char *)data, md, len);
}
