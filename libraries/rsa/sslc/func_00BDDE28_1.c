// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDDE28_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
      src/overlays/https/func_00BDDE28.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   revocation list (CRL): a signed list of certificates withdrawn before they ran out; DER: the plain binary layout of a
   certificate or key; d2i_ functions read it, i2d_ functions write it; BIO: SSL-C's stand-in for a file or a network
   line, so code reads and writes without caring which. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct bio_st BIO;
typedef struct x509_crl_st X509_CRL;

extern X509_CRL *X509_CRL_new(void);
extern X509_CRL *d2i_X509_CRL(X509_CRL **a, unsigned char **pp, long length);
char *ASN1_d2i_bio();

/* Reads a packed list of withdrawn certificates from a data channel. Out: the list, or nothing.
   Name: from the PlayStation BB Navigator's symbols (open-bn's decomp, the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_load_crl_file.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDDE28.c func_00BDDE28
X509_CRL *d2i_X509_CRL_bio(BIO *bp, X509_CRL **a) {
    return (X509_CRL *)ASN1_d2i_bio((char *(*)())X509_CRL_new, (char *(*)())d2i_X509_CRL, bp, (unsigned char **)a);
}
