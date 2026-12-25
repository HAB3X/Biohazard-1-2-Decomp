// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE2B70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_X509_VAL: DER encoding of a validity period.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2B70.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int i2d_ASN1_UTCTIME(ASN1_STRING *a, unsigned char **pp);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

/* Packs a certificate's validity record: its "not before" and "not after" dates. With no output given it only works
   out the length. Out: the length.
   It writes (i2d; see libraries/README.md) the record out as packed bytes at the write position `*pp` and moves
   `*pp` past them; with no `pp` it only works out the length. Out: the length in bytes.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by i2d_X509_CINF.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE2B70.c func_00BE2B70
int i2d_X509_VAL(X509_VAL *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    /* Add up the packed size of each part. */
    ret += i2d_ASN1_UTCTIME(a->notBefore, (void *)0);
    ret += i2d_ASN1_UTCTIME(a->notAfter, (void *)0);
    /* The whole group's size: the parts plus the group's own head. */
    r = ASN1_object_size(1, ret, 16);
    /* With nowhere to write, only the length is wanted. */
    if (pp == 0) {
        return r;
    }
    p = *pp;
    /* Write the group's head, then each part. */
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    i2d_ASN1_UTCTIME(a->notBefore, &p);
    i2d_ASN1_UTCTIME(a->notAfter, &p);
    *pp = p;
    return r;
}
