// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE0D80.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_REVOKED: decodes one revoked-certificate entry: serial number, date and optional extensions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0D80.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct stack_st STACK;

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

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_STRING *d2i_ASN1_INTEGER(ASN1_STRING **a, unsigned char **pp, long length);

extern ASN1_STRING *d2i_ASN1_UTCTIME(ASN1_STRING **a, unsigned char **pp, long length);

extern STACK *d2i_ASN1_SET(STACK **a, unsigned char **pp, long length, char *(*func)(), void (*free_func)(), int ex_tag,
                           int ex_class);

/* Check the group ended where its head said, then hand back the record and the new read position. */
extern int asn1_Finish(ASN1_CTX *c);

typedef struct X509_extension_st X509_EXTENSION;

typedef struct X509_revoked_st {
    ASN1_STRING *serialNumber;
    ASN1_STRING *revocationDate;
    STACK *extensions;
    unsigned char reserved_0c[4];
} X509_REVOKED;

extern void X509_EXTENSION_free(X509_EXTENSION *a);

extern X509_EXTENSION *d2i_X509_EXTENSION(X509_EXTENSION **a, unsigned char **pp, long length);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_REVOKED *X509_REVOKED_new();

extern void X509_REVOKED_free(X509_REVOKED *a);

/* Reads one packed entry of a list of withdrawn certificates, making the record if none is given, and moves the read
   position past it. Out: the record, or nothing with an error noted.
   It reads (d2i; see libraries/README.md) packed bytes, as they travel inside a certificate, from the read position
   `*pp`; fills the caller's record (`*a`) or makes a new one; and moves `*pp` past what it read. `length` is the
   bytes there are (0: no limit). The c.line numbers are the original source lines of each check, kept for the error
   note.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); d2i_X509_CRL_INFO passes it on to
   be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE0D80.c func_00BE0D80
X509_REVOKED *d2i_X509_REVOKED(X509_REVOKED **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_REVOKED *ret = (void *)0;
    /* Note where reading starts, for the error note. */
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    /* Use the caller's record, or make a new one. */
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_REVOKED *)X509_REVOKED_new()) == ((void *)0)) {
            c.line = 56;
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
        c.line = 59;
        goto err;
    };
    /* Read the `serialNumber` part. */
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&ret->serialNumber, &c.p, c.slen) == ((void *)0)) {
        c.line = 60;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    /* Read the `revocationDate` part. */
    c.q = c.p;
    if (d2i_ASN1_UTCTIME(&ret->revocationDate, &c.p, c.slen) == ((void *)0)) {
        c.line = 61;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if ((c.slen != 0) && ((*c.p) == ((0x00 | 0x20) | 16))) {
        /* Read the `extensions` part. */
        c.q = c.p;
        if (d2i_ASN1_SET(&ret->extensions, &c.p, c.slen, (char *(*)())d2i_X509_EXTENSION,
                         (void (*)())X509_EXTENSION_free, 16, 0x00) == ((void *)0)) {
            c.line = 63;
            goto err;
        }
        c.slen -= c.p - c.q;
        ;
        ;
    };
    /* Check the group ended where its head said, then hand back the record and the new read position. */
    if (!asn1_Finish(&c)) {
        c.line = 64;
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
    ERR_put_error(13, 173, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_REVOKED_free(ret);
    }
    return (void *)0;
}
