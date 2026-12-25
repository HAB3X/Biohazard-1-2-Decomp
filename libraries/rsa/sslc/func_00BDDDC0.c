// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDDDC0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_verify: checks a certificate's signature over its signed part with a public key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDDC0.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct asn1_string_st ASN1_STRING;

typedef struct evp_pkey_st EVP_PKEY;

typedef struct X509_algor_st X509_ALGOR;

typedef struct x509_cinf_st X509_CINF;

typedef struct x509_st {
    unsigned char reserved_00[4];
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    unsigned char reserved_10[8];
} X509;

extern int i2d_X509_CINF(X509_CINF *a, unsigned char **pp);

/* Checks the signature on a certificate with the signer's public key. Out: 1 when good, 0 or less when not.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by internal_verify and ssl_verify_cb.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDDDC0.c func_00BDDDC0
int X509_verify(X509 *a, EVP_PKEY *r) {
    return ASN1_verify((int (*)())i2d_X509_CINF, a->sig_alg, a->signature, (char *)a->cert_info, r);
}
