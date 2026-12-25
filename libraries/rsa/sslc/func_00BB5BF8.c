// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB5BF8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   i2d_DSAparams: DER encoding of p, q and g; returns the length, and writes only when pp is given.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5BF8.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; RSA,
   DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides agree a
   shared key over an open line; reference count: how many parts of the program still use a record; it is freed when
   that reaches 0; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part,
   b the function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's
   number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

extern int BN_num_bits(BIGNUM *a);

extern int BN_bn2bin(BIGNUM *a, unsigned char *to);

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

typedef struct dsa_st {
    int pad;
    int version;
    int write_params;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    BIGNUM *priv_key;
    BIGNUM *kinv;
    BIGNUM *r;
    int flags;
    char *method_mont_p;
    int references;
} DSA;

/* Packs a DSA key's three shared numbers. With no output given it only works out the length. Out: the length.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_PUBKEY_set.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5BF8.c func_00BB5BF8
int i2d_DSAparams(DSA *a, unsigned char **pp) {
    BIGNUM *num[3];
    ASN1_STRING bs;
    unsigned int j;
    unsigned int i;
    unsigned int tot = 0;
    unsigned int len;
    unsigned int max = 0;
    int t;
    int ret = -1;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    /* First pass: work out the packed size of each of the three numbers (one byte more than its bits need, so the top
       bit stays clear) and of the sequence around them. */
    num[0] = a->p;
    num[1] = a->q;
    num[2] = a->g;
    for (i = 0; i < 3; i++) {
        if (num[i] == ((void *)0)) {
            continue;
        }
        j = BN_num_bits(num[i]);
        len = (j == 0) ? (0) : ((j / 8) + 1);
        if (len > max) {
            max = len;
        }
        len = ASN1_object_size(0, len, (num[i]->neg) ? (2 + 0x100) : (2));
        tot += len;
    }

    t = ASN1_object_size(1, tot, 16);
    /* No output place: just give the length. */
    if (pp == ((void *)0)) {
        return t;
    }
    p = *pp;
    /* Write the sequence's heading (packed kind 16), then each number as a whole number (kind 2) through a space big
       enough for the largest. */
    ASN1_put_object(&p, 1, tot, 16, 0x00);
    bs.type = 2;
    bs.data = (unsigned char *)R_malloc(max + 4);
    if (bs.data == ((void *)0)) {
        /* Error report 13/178/33 (packed data (ASN.1)): out of memory. */
        ERR_put_error(13, 178, 1 | 32, (void *)0, 0);
        goto err;
    }
    for (i = 0; i < 3; i++) {
        if (num[i] == ((void *)0)) {
            continue;
        }
        bs.length = BN_bn2bin(num[i], bs.data);
        i2d_ASN1_INTEGER(&bs, &p);
    }

    /* Free the space and move the caller's place past what was written. */
    R_free((char *)((char *)bs.data));
    ret = t;
err:
    *pp = p;

    return ret;
}
