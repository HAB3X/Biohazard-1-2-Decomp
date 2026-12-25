// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB25E0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   do_DSAparams_dup: copies DSA parameters by encoding and decoding them (ASN1_dup).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/X509_NAME_ENTRY_dup.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; RSA, DSA, DH:
   key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides agree a shared key
   over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct dsa_st DSA;

extern int i2d_DSAparams(DSA *a, unsigned char **pp);

extern DSA *d2i_DSAparams(DSA **a, unsigned char **pp, long length);

/* Copies a DSA key's shared numbers by packing and unpacking them.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing calls it by name; it sits in a table
   of functions (in ssl_lib_dsa.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/X509_NAME_ENTRY_dup.c X509_NAME_ENTRY_dup
DSA *do_DSAparams_dup(DSA *params) {
    return (DSA *)ASN1_dup((int (*)())i2d_DSAparams, (char *(*)())d2i_DSAparams, (char *)params);
}
