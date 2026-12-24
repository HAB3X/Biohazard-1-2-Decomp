// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB2610.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   dsa_size_cb: the largest DER size of a signature under this key: a sequence of two integers the size of q.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB2610.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int BN_num_bits(BIGNUM *a);

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

extern int ASN1_object_size(int constructed, int length, int tag);

/* Works out the most bytes a DSA signature by this key can take, from the length of its number q.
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
