// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAED68.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   d2i_DSAPublicKey: decodes a DSA public key, either a bare INTEGER or the sequence public key, p, q, g
   (write_params then 1).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAED68.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; RSA,
   DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides agree a
   shared key over an open line; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the
   library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus
   that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct bignum_st BIGNUM;

extern BIGNUM *BN_bin2bn(unsigned char *s, int len, BIGNUM *ret);

typedef struct dsa_st {
    unsigned char reserved_00[8];
    int write_params;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    unsigned char reserved_1c[24];
} DSA;

extern DSA *DSA_new(void);

extern void DSA_free(DSA *r);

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
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

extern void ASN1_STRING_free(ASN1_STRING *a);

extern ASN1_STRING *d2i_ASN1_INTEGER(ASN1_STRING **a, unsigned char **pp, long length);

extern int asn1_Finish(ASN1_CTX *c);

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

/* Reads a packed DSA public key into a DSA record: either the public number alone or, in the longer form, with the
   three shared numbers. Out: the record, or nothing with an error noted.
   @bug: in the sequence form the public key is decoded into ret->p's number, not ret->pub_key's; decoding into a key
   that already has p leaves both members pointing at one number holding p.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by d2i_PublicKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAED68.c func_00BAED68
DSA *d2i_DSAPublicKey(DSA **a, unsigned char **pp, long length) {
    int i = 130;
    ASN1_STRING *bs = (void *)0;
    ASN1_CTX c;
    DSA *ret = (void *)0;
    /* Set up the reading record: where the bytes are, and the fault to report if reading stops (130: the packed data
       could not be read). The c.line values below mark the step that failed; this build reports 0 for the line, so they
       are never seen. */
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    /* Use the caller's record, or make a new one. */
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (DSA *)DSA_new()) == ((void *)0)) {
            c.line = 36;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    /* Short form: the data starts with a whole number (packed kind 2), the public number alone. The key then writes no
       shared numbers (write_params 0). */
    if ((length != 0) && (((*c.p) & (~0x20)) == (0x00 | 2))) {
        c.slen = length;
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 43;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->pub_key = BN_bin2bn(bs->data, bs->length, ret->pub_key)) == ((void *)0)) {
            goto err_bn;
        }
        ret->write_params = 0;
    } else {
        /* Long form: a sequence of the public number and the three shared numbers p, q and g (the bug in the opening is
           in its first step). The key then writes its shared numbers (write_params 1). */
        if (!asn1_GetSequence(&c, &length)) {
            c.line = 50;
            goto err;
        }

        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 51;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->pub_key = BN_bin2bn(bs->data, bs->length, ret->p)) == ((void *)0)) {
            goto err_bn;
        }
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 56;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->p = BN_bin2bn(bs->data, bs->length, ret->p)) == ((void *)0)) {
            goto err_bn;
        }
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 59;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->q = BN_bin2bn(bs->data, bs->length, ret->q)) == ((void *)0)) {
            goto err_bn;
        }
        c.q = c.p;
        if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 62;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->g = BN_bin2bn(bs->data, bs->length, ret->g)) == ((void *)0)) {
            goto err_bn;
        }
        ret->write_params = 1;
    }
    /* Free the reading space and check the data ends where it should. */
    ASN1_STRING_free((ASN1_STRING *)bs);
    bs = (void *)0;
    if (!asn1_Finish(&c)) {
        c.line = 70;
        goto err;
    }
    /* Done: move the caller's place past the key and hand the record back. */
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

/* Turning bytes into a big number failed: report fault 0x803 (2051: the big-number code failed). */
err_bn:
    i = 0x803;

err:
    /* Error report 13/139/i (packed data): i is 130 (the data could not be read) or 2051 (big numbers). Then free a
       record made here (not the caller's) and the reading space. */
    ERR_put_error(13, 139, i, (void *)0, 0);

    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        DSA_free(ret);
    }
    if (bs != ((void *)0)) {
        ASN1_STRING_free((ASN1_STRING *)bs);
    }
    return (void *)0;
}
