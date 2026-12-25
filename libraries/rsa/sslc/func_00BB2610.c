// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB2610.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   dsa_size_cb: the largest DER size of a signature under this key: a sequence of two integers the size of q.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2610.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it;
   callback: a function handed over to be run later, when something happens; RSA, DSA, DH: key-pair methods; RSA and DSA
   sign and lock data with a public and a secret key, DH lets two sides agree a shared key over an open line. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int BN_num_bits(BIGNUM *a);

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

extern int ASN1_object_size(int constructed, int length, int tag);

/* Works out the most bytes a DSA signature by this key can take, from the length of its number q.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in ssl_lib_dsa.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB2610.c func_00BB2610
int dsa_size_cb(DSA *r) {
    int ret;
    int i;
    ASN1_STRING bs;
    unsigned char buf[4];
    i = BN_num_bits(r->q);
    bs.length = (i + 7) / 8;
    bs.data = buf;
    bs.type = 2;
    buf[0] = 0xff;
    i = i2d_ASN1_INTEGER(&bs, (void *)0);
    i += i;
    ret = ASN1_object_size(1, i, 16);
    return ret;
}
