// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB5E18.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   i2d_DSAPublicKey: DER encoding of a DSA public key, as a sequence with p, q and g when write_params is set and as
   a bare INTEGER otherwise.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5E18.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; RSA,
   DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides agree a
   shared key over an open line; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the
   library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus
   that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct bignum_st {
    unsigned char reserved_00[12];
    int neg;
    unsigned char reserved_10[4];
} BIGNUM;

extern int BN_num_bits(BIGNUM *a);

extern int BN_bn2bin(BIGNUM *a, unsigned char *to);

typedef struct dsa_st {
    unsigned char reserved_00[8];
    int write_params;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    unsigned char reserved_1c[24];
} DSA;

extern int i2d_ASN1_INTEGER(ASN1_STRING *a, unsigned char **pp);

/* Packs a DSA public key: the public number alone, or with the three shared numbers when the key says to write them.
   With no output given it only works out the length. Out: the length.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by i2d_PublicKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5E18.c func_00BB5E18
int i2d_DSAPublicKey(DSA *a, unsigned char **pp) {
    BIGNUM *num[4];
    ASN1_STRING bs;
    unsigned int j;
    unsigned int i;
    unsigned int tot = 0;
    unsigned int len;
    unsigned int max = 0;
    unsigned int t = 0;
    unsigned int all;
    unsigned int n = 1;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    /* Which numbers to write: the public number alone, or (write_params set) with p, q and g after it. */
    all = a->write_params;
    num[0] = a->pub_key;
    if (all) {
        num[1] = a->p;
        num[2] = a->q;
        num[3] = a->g;
        n = 4;
    }
    /* Work out the packed size of each number (one byte more than its bits need, so the top bit stays clear). */
    for (i = 0; i < n; i++) {
        j = BN_num_bits(num[i]);
        len = (j == 0) ? (0) : ((j / 8) + 1);
        if (len > max) {
            max = len;
        }
        len = ASN1_object_size(0, len, (num[i]->neg) ? (2 + 0x100) : (2));
        tot += len;
    }

    /* With the shared numbers, the four go inside a sequence (packed kind 16); the public number alone goes bare. No
       output place: just give the length. */
    if (all) {
        t = ASN1_object_size(1, tot, 16);
        if (pp == ((void *)0)) {
            return t;
        }
    } else {
        if (pp == ((void *)0)) {
            return tot;
        }
    }
    p = *pp;
    if (all) {
        ASN1_put_object(&p, 1, tot, 16, 0x00);
    } else {
        t = tot;
    }
    /* Write each number as a whole number (packed kind 2) through a space big enough for the largest, then free it and
       move the caller's place on. */
    bs.type = 2;
    bs.data = (unsigned char *)R_malloc(max + 4);
    if (bs.data == ((void *)0)) {
        /* Error report 13/180/33 (packed data (ASN.1)): out of memory. */
        ERR_put_error(13, 180, 1 | 32, (void *)0, 0);
        return -1;
    }
    for (i = 0; i < n; i++) {
        bs.length = BN_bn2bin(num[i], bs.data);
        i2d_ASN1_INTEGER(&bs, &p);
    }

    R_free((char *)((char *)bs.data));
    *pp = p;
    return t;
}
