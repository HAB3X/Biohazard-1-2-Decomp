// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAE9C0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAE9C0.c.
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
    unsigned char reserved_00[4];
    int version;
    unsigned char reserved_08[4];
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    BIGNUM *priv_key;
    unsigned char reserved_20[20];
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

/* Reads a packed DSA private key (a version number, the three shared numbers, the public and the private number)
   into a DSA record. Out: the record, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by d2i_PrivateKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAE9C0.c func_00BAE9C0
DSA *d2i_DSAPrivateKey(DSA **a, unsigned char **pp, long length) {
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
            c.line = 38;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    /* The key is one packed sequence: open it. */
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 41;
        goto err;
    }

    c.q = c.p;
    /* First whole number: the version (its first byte, or 0 when it is empty). */
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 42;
        goto err;
    }
    c.slen -= c.p - c.q;

    if (bs->length == 0) {
        ret->version = 0;
    } else {
        ret->version = bs->data[0];
    }
    c.q = c.p;
    /* Then five whole numbers, each turned into a big number: p, q and g (the shared numbers), the public number and
       the private number. */
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 46;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->p = BN_bin2bn(bs->data, bs->length, ret->p)) == ((void *)0)) {
        goto err_bn;
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 48;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->q = BN_bin2bn(bs->data, bs->length, ret->q)) == ((void *)0)) {
        goto err_bn;
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 50;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->g = BN_bin2bn(bs->data, bs->length, ret->g)) == ((void *)0)) {
        goto err_bn;
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 52;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->pub_key = BN_bin2bn(bs->data, bs->length, ret->pub_key)) == ((void *)0)) {
        goto err_bn;
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == ((void *)0)) {
        c.line = 55;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->priv_key = BN_bin2bn(bs->data, bs->length, ret->priv_key)) == ((void *)0)) {
        goto err_bn;
    }
    /* Free the reading space and check the sequence ends where it should. */
    ASN1_STRING_free((ASN1_STRING *)bs);
    bs = 0;
    if (!asn1_Finish(&c)) {
        c.line = 61;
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
    /* Error report 13/138/i (packed data): i is 130 (the data could not be read) or 2051 (big numbers). Then free a
       record made here (not the caller's) and the reading space. */
    ERR_put_error(13, 138, i, (void *)0, 0);

    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        DSA_free(ret);
    }
    if (bs != ((void *)0)) {
        ASN1_STRING_free((ASN1_STRING *)bs);
    }
    return (void *)0;
}
