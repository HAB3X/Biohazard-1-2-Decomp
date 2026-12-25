// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE0020.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_ALGOR: decodes an algorithm identifier, with or without a parameter.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0020.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;

typedef struct asn1_object_st ASN1_OBJECT;

typedef struct asn1_type_st ASN1_TYPE;

extern void ASN1_TYPE_free(ASN1_TYPE *a);

extern ASN1_TYPE *d2i_ASN1_TYPE(ASN1_TYPE **a, unsigned char **pp, long length);

extern ASN1_OBJECT *d2i_ASN1_OBJECT(ASN1_OBJECT **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

extern int ASN1_check_infinite_end(unsigned char **p, long len);

typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_ALGOR *X509_ALGOR_new();

extern void X509_ALGOR_free(X509_ALGOR *a);

/* Reads a packed method record, making the record if none is given, and moves the read position past it. Out: the
   record, or nothing with an error noted.
   It reads (d2i; see libraries/README.md) packed bytes, as they travel inside a certificate, from the read position
   `*pp`; fills the caller's record (`*a`) or makes a new one; and moves `*pp` past what it read. `length` is the
   bytes there are (0: no limit). The c.line numbers are the original source lines of each check, kept for the error
   note.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by d2i_X509,
   d2i_X509_CINF, d2i_X509_CRL and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE0020.c func_00BE0020
X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_ALGOR *ret = (void *)0;
    /* Note where reading starts, for the error note. */
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    /* Use the caller's record, or make a new one. */
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_ALGOR *)X509_ALGOR_new()) == ((void *)0)) {
            c.line = 44;
            goto err;
        }
    } else {
        ret = *a;
    };
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    /* Read the head of the group (a sequence of parts) and note where it ends. */
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 47;
        goto err;
    };
    /* Read the `algorithm` part. */
    c.q = c.p;
    if (d2i_ASN1_OBJECT(&ret->algorithm, &c.p, c.slen) == ((void *)0)) {
        c.line = 48;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if (!(((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = ASN1_check_infinite_end(&c.p, c.slen)))) {
        /* Read the `parameter` part. */
        c.q = c.p;
        if (d2i_ASN1_TYPE(&ret->parameter, &c.p, c.slen) == ((void *)0)) {
            c.line = 50;
            goto err;
        }
        c.slen -= c.p - c.q;
        ;
    } else {
        ASN1_TYPE_free(ret->parameter);
        ret->parameter = (void *)0;
    }
    /* Check the group ended where its head said, then hand back the record and the new read position. */
    if (!asn1_Finish(&c)) {
        c.line = 56;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;
    ;
err:
    /* On a fault: note the error and where it was found, and free a record made here. */
    ERR_put_error(13, 160, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_ALGOR_free(ret);
    }
    return (void *)0;
}
