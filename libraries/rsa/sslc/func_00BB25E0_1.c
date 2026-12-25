// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB25E0_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   X509_EXTENSION_dup: copies a certificate extension by encoding and decoding it (ASN1_dup).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/X509_NAME_ENTRY_dup.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct X509_extension_st X509_EXTENSION;

extern int i2d_X509_EXTENSION(X509_EXTENSION *a, unsigned char **pp);

extern X509_EXTENSION *d2i_X509_EXTENSION(X509_EXTENSION **a, unsigned char **pp, long length);

/* Copies a certificate extra by packing and unpacking it.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509v3_add_ext.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/X509_NAME_ENTRY_dup.c X509_NAME_ENTRY_dup
X509_EXTENSION *X509_EXTENSION_dup(X509_EXTENSION *extension) {
    return (X509_EXTENSION *)ASN1_dup((int (*)())i2d_X509_EXTENSION, (char *(*)())d2i_X509_EXTENSION,
                                      (char *)extension);
}
