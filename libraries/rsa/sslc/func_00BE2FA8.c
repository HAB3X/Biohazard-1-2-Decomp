// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE2FA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509: decodes a certificate and records its subject as a printable line.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2FA8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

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

extern ASN1_STRING *d2i_ASN1_BIT_STRING(ASN1_STRING **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

typedef struct X509_algor_st X509_ALGOR;

typedef struct X509_name_st X509_NAME;

typedef struct x509_cinf_st {
    unsigned char reserved_00[20];
    X509_NAME *subject;
    unsigned char reserved_18[16];
} X509_CINF;

typedef struct x509_st {
    unsigned char reserved_00[4];
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    unsigned char reserved_10[8];
    char *name;
} X509;

extern X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **a, unsigned char **pp, long length);

extern X509_CINF *d2i_X509_CINF(X509_CINF **a, unsigned char **pp, long length);

extern char *X509_NAME_oneline(X509_NAME *a, char *buf, int size);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509 *X509_new();

extern void X509_free(X509 *a);

/* Reads a whole packed certificate, making the record if none is given, and moves the read position past it. Out:
   the certificate, or nothing with an error noted.
   It reads (d2i; see libraries/README.md) packed bytes, as they travel inside a certificate, from the read position
   `*pp`; fills the caller's record (`*a`) or makes a new one; and moves `*pp` past what it read. `length` is the
   bytes there are (0: no limit). The c.line numbers are the original source lines of each check, kept for the error
   note.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); PEM_read_bio_X509,
   SSLCERT_normal_setup, d2i_X509_bio and others pass it on to be called; the library reaches it through a table of
   functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE2FA8.c func_00BE2FA8
X509 *d2i_X509(X509 **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509 *ret = (void *)0;
    /* Note where reading starts, for the error note. */
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    /* Use the caller's record, or make a new one. */
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509 *)X509_new()) == ((void *)0)) {
            c.line = 61;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    /* Read the head of the group (a sequence of parts) and note where it ends. */
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 64;
        goto err;
    }

    /* Read the `cert_info` part. */
    c.q = c.p;
    if (d2i_X509_CINF(&ret->cert_info, &c.p, c.slen) == ((void *)0)) {
        c.line = 65;
        goto err;
    }
    c.slen -= c.p - c.q;

    /* Read the `sig_alg` part. */
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->sig_alg, &c.p, c.slen) == ((void *)0)) {
        c.line = 66;
        goto err;
    }
    c.slen -= c.p - c.q;

    /* Read the `signature` part. */
    c.q = c.p;
    if (d2i_ASN1_BIT_STRING(&ret->signature, &c.p, c.slen) == ((void *)0)) {
        c.line = 67;
        goto err;
    }
    c.slen -= c.p - c.q;

    if (ret->name != ((void *)0)) {
        R_free((char *)ret->name);
    }
    ret->name = X509_NAME_oneline(ret->cert_info->subject, (void *)0, 0);
    /* Check the group ended where its head said, then hand back the record and the new read position. */
    if (!asn1_Finish(&c)) {
        c.line = 72;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err:
    /* On a fault: note the error and where it was found, and free a record made here. */
    ERR_put_error(13, 159, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_free(ret);
    }
    return (void *)0;
}
