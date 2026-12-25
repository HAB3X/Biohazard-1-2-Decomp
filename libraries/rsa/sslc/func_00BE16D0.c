// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE16D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2d_X509_CRL: DER encoding of a certificate revocation list.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE16D0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/asn1.h"

typedef struct asn1_type_st {
    int type;
    union {
        char *ptr;
        ASN1_STRING *asn1_string;
        ASN1_OBJECT *object;
        ASN1_STRING *integer;
        ASN1_STRING *bit_string;
        ASN1_STRING *octet_string;
        ASN1_STRING *printablestring;
        ASN1_STRING *t61string;
        ASN1_STRING *ia5string;
        ASN1_STRING *generalstring;
        ASN1_STRING *bmpstring;
        ASN1_STRING *universalstring;
        ASN1_STRING *utctime;
        ASN1_STRING *generalizedtime;
        ASN1_STRING *set;
        ASN1_STRING *sequence;
    } value;
} ASN1_TYPE;

typedef struct X509_crl_info_st X509_CRL_INFO;

extern int i2d_X509_CRL_INFO(X509_CRL_INFO *a, unsigned char **pp);

extern int i2d_ASN1_BIT_STRING(ASN1_STRING *a, unsigned char **pp);

typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;

extern int i2d_X509_ALGOR(X509_ALGOR *a, unsigned char **pp);

typedef struct X509_crl_st {
    X509_CRL_INFO *crl;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
} X509_CRL;

/* Packs a whole list of withdrawn certificates: main body, signing method and signature. With no output given it
   only works out the length. Out: the length.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE16D0.c func_00BE16D0
int i2d_X509_CRL(X509_CRL *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    /* Add up the packed size of each part. */
    ret += i2d_X509_CRL_INFO(a->crl, (void *)0);
    ret += i2d_X509_ALGOR(a->sig_alg, (void *)0);
    ret += i2d_ASN1_BIT_STRING(a->signature, (void *)0);
    /* The whole group's size: the parts plus the group's own head. */
    r = ASN1_object_size(1, ret, 16);
    /* With nowhere to write, only the length is wanted. */
    if (pp == ((void *)0)) {
        return r;
    }
    p = *pp;
    /* Write the group's head, then each part. */
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    i2d_X509_CRL_INFO(a->crl, &p);
    i2d_X509_ALGOR(a->sig_alg, &p);
    i2d_ASN1_BIT_STRING(a->signature, &p);
    *pp = p;
    return r;
    ;
}
