// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDCCF0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_NAME_hash: the first four bytes of the MD5 of the DER name, as a little-endian word.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCCF0.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; digest: a
   fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern unsigned char *MD5(unsigned char *d, unsigned long n, unsigned char *md);

typedef struct X509_name_st X509_NAME;

extern int i2d_X509_NAME(X509_NAME *a, unsigned char **pp);

/* Works out the look-up number of a certificate name: the first four bytes of the MD5 fingerprint of its packed
   form.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDCCF0.c func_00BDCCF0
unsigned long X509_NAME_hash(X509_NAME *x) {
    unsigned long ret = 0;
    unsigned char md[16];
    unsigned char str[256];
    unsigned char *p;
    unsigned char *pp;
    int i;
    i = i2d_X509_NAME(x, 0);
    if (i > ((int)(sizeof(str)))) {
        p = R_malloc(i);
    } else {
        p = str;
    }
    pp = p;
    i2d_X509_NAME(x, &pp);
    MD5((unsigned char *)p, i, &md[0]);
    if (p != str) {
        R_free((char *)p);
    }
    ret = (((((unsigned long)md[0]) | (((unsigned long)md[1]) << 8L)) | (((unsigned long)md[2]) << 16L)) |
           (((unsigned long)md[3]) << 24L)) &
          0xffffffffL;
    return ret;
}
