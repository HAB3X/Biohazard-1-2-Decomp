// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE1E10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_EXTENSION: decodes an extension; a critical flag written as false is remembered so it is encoded again.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1E10.c.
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

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_OBJECT *d2i_ASN1_OBJECT(ASN1_OBJECT **a, unsigned char **pp, long length);

extern int d2i_ASN1_BOOLEAN(int *a, unsigned char **pp, long length);

extern ASN1_STRING *d2i_ASN1_OCTET_STRING(ASN1_STRING **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    unsigned char reserved_0c[4];
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_EXTENSION *X509_EXTENSION_new();

extern void X509_EXTENSION_free(X509_EXTENSION *a);

/* Reads a packed certificate extra, making the record if none is given, and moves the read position past it. Out:
   the record, or nothing with an error noted.
   It reads (d2i; see libraries/README.md) packed bytes, as they travel inside a certificate, from the read position
   `*pp`; fills the caller's record (`*a`) or makes a new one; and moves `*pp` past what it read. `length` is the
   bytes there are (0: no limit). The c.line numbers are the original source lines of each check, kept for the error
   note.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); X509_EXTENSION_dup,
   d2i_X509_CINF, d2i_X509_CRL_INFO and d2i_X509_REVOKED pass it on to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE1E10.c func_00BE1E10
X509_EXTENSION *d2i_X509_EXTENSION(X509_EXTENSION **a, unsigned char **pp, long length) {
    int i;
    ASN1_CTX c;
    X509_EXTENSION *ret = (void *)0;
    /* Note where reading starts, for the error note. */
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    /* Use the caller's record, or make a new one. */
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_EXTENSION *)X509_EXTENSION_new()) == ((void *)0)) {
            c.line = 56;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    /* Read the head of the group (a sequence of parts) and note where it ends. */
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 59;
        goto err;
    }

    /* Read the `object` part. */
    c.q = c.p;
    if (d2i_ASN1_OBJECT(&ret->object, &c.p, c.slen) == ((void *)0)) {
        c.line = 60;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->argp != ((void *)0)) && (ret->ex_free != ((void *)0))) {
        ret->ex_free(ret);
    }
    ret->argl = 0;
    ret->argp = (void *)0;
    ret->netscape_hack = 0;
    if ((c.slen != 0) && ((*c.p) == (0x00 | 1))) {
        c.q = c.p;
        if (d2i_ASN1_BOOLEAN(&i, &c.p, c.slen) < 0) {
            goto err;
        }
        ret->critical = i;
        c.slen -= c.p - c.q;
        if (ret->critical == 0) {
            ret->netscape_hack = 1;
        }
    }
    /* Read the `value` part. */
    c.q = c.p;
    if (d2i_ASN1_OCTET_STRING(&ret->value, &c.p, c.slen) == ((void *)0)) {
        c.line = 76;
        goto err;
    }
    c.slen -= c.p - c.q;

    /* Check the group ended where its head said, then hand back the record and the new read position. */
    if (!asn1_Finish(&c)) {
        c.line = 78;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err:
    /* On a fault: note the error and where it was found, and free a record made here. */
    ERR_put_error(13, 165, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_EXTENSION_free(ret);
    }
    return (void *)0;
}
