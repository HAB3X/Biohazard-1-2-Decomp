// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE0218.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_ALGOR_new: allocates an algorithm identifier with the undefined object.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0218.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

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

extern ASN1_OBJECT *OBJ_nid2obj(int n);

typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;

/* Makes an empty method record. Out: the record, or nothing with an error noted.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_CINF_new,
   X509_CRL_INFO_new, X509_CRL_new and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE0218.c func_00BE0218
X509_ALGOR *X509_ALGOR_new() {
    X509_ALGOR *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_ALGOR *)R_malloc(sizeof(X509_ALGOR))) == ((void *)0)) {
        c.line = 64;
        goto err2;
    };
    ret->algorithm = OBJ_nid2obj(0);
    ret->parameter = (void *)0;
    return ret;
err2:
    ERR_put_error(13, 202, 1 | 32, (void *)0, 0);

    return (void *)0;
}
