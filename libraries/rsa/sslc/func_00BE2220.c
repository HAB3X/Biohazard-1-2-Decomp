// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BE2220.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   d2i_X509_PUBKEY: decodes a public key info record, dropping any cached key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2220.c.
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

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_STRING *d2i_ASN1_BIT_STRING(ASN1_STRING **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

typedef struct evp_pkey_st EVP_PKEY;

extern void EVP_PKEY_free(EVP_PKEY *pkey);

typedef struct X509_algor_st X509_ALGOR;

typedef struct X509_pubkey_st {
    X509_ALGOR *algor;
    ASN1_STRING *public_key;
    struct evp_pkey_st *pkey;
} X509_PUBKEY;

extern X509_ALGOR *d2i_X509_ALGOR(X509_ALGOR **a, unsigned char **pp, long length);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_PUBKEY *X509_PUBKEY_new();

extern void X509_PUBKEY_free(X509_PUBKEY *a);

/* Reads a certificate's packed public-key part (the method and the key bits), making the record if none is given,
   and moves the read position past it. Out: the record, or nothing with an error noted.
   It reads (d2i; see libraries/README.md) packed bytes, as they travel inside a certificate, from the read position
   `*pp`; fills the caller's record (`*a`) or makes a new one; and moves `*pp` past what it read. `length` is the
   bytes there are (0: no limit). The c.line numbers are the original source lines of each check, kept for the error
   note.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by d2i_X509_CINF and
   sslcert_do_d2i_PublicKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE2220.c func_00BE2220
X509_PUBKEY *d2i_X509_PUBKEY(X509_PUBKEY **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_PUBKEY *ret = (void *)0;
    /* Note where reading starts, for the error note. */
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    /* Use the caller's record, or make a new one. */
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_PUBKEY *)X509_PUBKEY_new()) == ((void *)0)) {
            c.line = 47;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    /* Read the head of the group (a sequence of parts) and note where it ends. */
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 50;
        goto err;
    }

    /* Read the `algor` part. */
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->algor, &c.p, c.slen) == ((void *)0)) {
        c.line = 51;
        goto err;
    }
    c.slen -= c.p - c.q;

    /* Read the `public_key` part. */
    c.q = c.p;
    if (d2i_ASN1_BIT_STRING(&ret->public_key, &c.p, c.slen) == ((void *)0)) {
        c.line = 52;
        goto err;
    }
    c.slen -= c.p - c.q;

    if (ret->pkey != ((void *)0)) {
        EVP_PKEY_free(ret->pkey);
        ret->pkey = (void *)0;
    }
    /* Check the group ended where its head said, then hand back the record and the new read position. */
    if (!asn1_Finish(&c)) {
        c.line = 58;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err:
    /* On a fault: note the error and where it was found, and free a record made here. */
    ERR_put_error(13, 170, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_PUBKEY_free(ret);
    }
    return (void *)0;
}
