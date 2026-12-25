// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE1210.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_X509_CRL_INFO.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1210.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

extern char *sk_pop(STACK *st);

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

typedef struct asn1_string_st {
    unsigned char reserved_00[8];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

extern void ASN1_STRING_free(ASN1_STRING *a);

extern ASN1_STRING *d2i_ASN1_INTEGER(ASN1_STRING **a, unsigned char **pp, long length);

extern ASN1_STRING *d2i_ASN1_UTCTIME(ASN1_STRING **a, unsigned char **pp, long length);

extern STACK *d2i_ASN1_SET(STACK **a, unsigned char **pp, long length, char *(*func)(), void (*free_func)(), int ex_tag,
                           int ex_class);

/* Check the group ended where its head said, then hand back the record and the new read position. */
extern int asn1_Finish(ASN1_CTX *c);

extern int ASN1_get_object(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax);

typedef struct X509_algor_st X509_ALGOR;

typedef struct X509_name_st X509_NAME;

typedef struct X509_extension_st X509_EXTENSION;

typedef struct X509_revoked_st {
    unsigned char reserved_00[12];
    int sequence;
} X509_REVOKED;

typedef struct X509_crl_info_st {
    ASN1_STRING *version;
    X509_ALGOR *sig_alg;
    X509_NAME *issuer;
    ASN1_STRING *lastUpdate;
    ASN1_STRING *nextUpdate;
    STACK *revoked;
    STACK *extensions;
} X509_CRL_INFO;

extern X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **a, unsigned char **pp, long length);

extern void X509_EXTENSION_free(X509_EXTENSION *a);

extern X509_EXTENSION *d2i_X509_EXTENSION(X509_EXTENSION **a, unsigned char **pp, long length);

extern X509_NAME *d2i_X509_NAME(X509_NAME **a, unsigned char **pp, long length);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_REVOKED *d2i_X509_REVOKED(X509_REVOKED **a, unsigned char **pp, long length);

extern X509_CRL_INFO *X509_CRL_INFO_new();

extern void X509_REVOKED_free(X509_REVOKED *a);

extern void X509_CRL_INFO_free(X509_CRL_INFO *a);

/* Reads the packed main body of a list of withdrawn certificates, making the record if none is given, and moves the
   read position past it. Out: the record, or nothing with an error noted.
   It reads (d2i; see libraries/README.md) packed bytes, as they travel inside a certificate, from the read position
   `*pp`; fills the caller's record (`*a`) or makes a new one; and moves `*pp` past what it read. `length` is the
   bytes there are (0: no limit). The c.line numbers are the original source lines of each check, kept for the error
   note.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by d2i_X509_CRL.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE1210.c func_00BE1210
X509_CRL_INFO *d2i_X509_CRL_INFO(X509_CRL_INFO **a, unsigned char **pp, long length) {
    int i;
    int ver = 0;
    ASN1_CTX c;
    X509_CRL_INFO *ret = (void *)0;
    /* Note where reading starts, for the error note. */
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    /* Use the caller's record, or make a new one. */
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_CRL_INFO *)X509_CRL_INFO_new()) == ((void *)0)) {
            c.line = 115;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    /* Read the head of the group (a sequence of parts) and note where it ends. */
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 119;
        goto err;
    }

    if ((c.slen != 0) && (((*c.p) & (~0x20)) == (0x00 | 2))) {
        /* Read the `version` part. */
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&ret->version, &c.p, c.slen) == ((void *)0)) {
            c.line = 120;
            goto err;
        }
        c.slen -= c.p - c.q;
    }

    if (ret->version != ((void *)0)) {
        ver = ret->version->data[0];
    }
    if ((ver == 0) && (ret->version != ((void *)0))) {
        ASN1_STRING_free((ASN1_STRING *)ret->version);
        ret->version = (void *)0;
    }
    /* Read the `sig_alg` part. */
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->sig_alg, &c.p, c.slen) == ((void *)0)) {
        c.line = 129;
        goto err;
    }
    c.slen -= c.p - c.q;

    /* Read the `issuer` part. */
    c.q = c.p;
    if (d2i_X509_NAME(&ret->issuer, &c.p, c.slen) == ((void *)0)) {
        c.line = 130;
        goto err;
    }
    c.slen -= c.p - c.q;

    /* Read the `lastUpdate` part. */
    c.q = c.p;
    if (d2i_ASN1_UTCTIME(&ret->lastUpdate, &c.p, c.slen) == ((void *)0)) {
        c.line = 131;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((c.slen != 0) && (((*c.p) & (~0x20)) == (0x00 | 23))) {
        /* Read the `nextUpdate` part. */
        c.q = c.p;
        if (d2i_ASN1_UTCTIME(&ret->nextUpdate, &c.p, c.slen) == ((void *)0)) {
            c.line = 132;
            goto err;
        }
        c.slen -= c.p - c.q;
    }

    if (ret->revoked != ((void *)0)) {
        while (ret->revoked->num) {
            X509_REVOKED_free((X509_REVOKED *)sk_pop(ret->revoked));
        }
    }
    if ((c.slen != 0) && ((*c.p) == ((0x00 | 0x20) | 16))) {
        /* Read the `revoked` part. */
        c.q = c.p;
        if (d2i_ASN1_SET(&ret->revoked, &c.p, c.slen, (char *(*)())d2i_X509_REVOKED, (void (*)())X509_REVOKED_free, 16,
                         0x00) == ((void *)0)) {
            c.line = 138;
            goto err;
        }
        c.slen -= c.p - c.q;
    }

    if (ret->revoked != ((void *)0)) {
        for (i = 0; i < ret->revoked->num; i++) {
            ((X509_REVOKED *)ret->revoked->data[i])->sequence = i;
        }
    }
    if (ver >= 1) {
        if (ret->extensions != ((void *)0)) {
            while (ret->extensions->num) {
                X509_EXTENSION_free((X509_EXTENSION *)sk_pop(ret->extensions));
            }
        }
        if ((c.slen != 0) && ((*c.p) == ((0x20 | 0x80) | 0))) {
            int Tinf;
            int Ttag;
            int Tclass;
            long Tlen;
            c.q = c.p;
            Tinf = ASN1_get_object(&c.p, &Tlen, &Ttag, &Tclass, c.slen);
            if ((Tinf & 0x80) || (Tlen > (c.slen - (c.p - c.q)))) {
                c.error = 5;
                c.line = 158;
                goto err;
            }
            if (d2i_ASN1_SET(&ret->extensions, &c.p, Tlen, (char *(*)())d2i_X509_EXTENSION,
                             (void (*)())X509_EXTENSION_free, 16, 0x00) == ((void *)0)) {
                c.line = 158;
                goto err;
            }
            c.slen -= c.p - c.q;
        }
    }
    /* Check the group ended where its head said, then hand back the record and the new read position. */
    if (!asn1_Finish(&c)) {
        c.line = 161;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err:
    /* On a fault: note the error and where it was found, and free a record made here. */
    ERR_put_error(13, 164, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_CRL_INFO_free(ret);
    }
    return (void *)0;
}
