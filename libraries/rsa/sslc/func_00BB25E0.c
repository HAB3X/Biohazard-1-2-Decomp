// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB25E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   do_DSAparams_dup: copies DSA parameters by encoding and decoding them (ASN1_dup).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/X509_NAME_ENTRY_dup.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct dsa_st DSA;

extern int i2d_DSAparams(DSA *a, unsigned char **pp);

extern DSA *d2i_DSAparams(DSA **a, unsigned char **pp, long length);

/* Copies a DSA key's shared numbers by packing and unpacking them.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/X509_NAME_ENTRY_dup.c X509_NAME_ENTRY_dup
DSA *do_DSAparams_dup(DSA *params) {
    return (DSA *)ASN1_dup((int (*)())i2d_DSAparams, (char *(*)())d2i_DSAparams, (char *)params);
}
