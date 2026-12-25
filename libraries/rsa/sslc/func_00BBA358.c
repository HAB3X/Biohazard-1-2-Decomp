// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBA358.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   EVP_PKEY_copy_parameters: copies the DSA parameters p, q and g from one key to another of the same type.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA358.c.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line; error report a/b/c: a note kept in a list for a developer (no player sees
   it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another
   part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct bignum_st BIGNUM;

extern void BN_free(BIGNUM *a);

extern BIGNUM *BN_dup(BIGNUM *a);

typedef struct dsa_st {
    unsigned char reserved_00[12];
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    unsigned char reserved_18[28];
} DSA;

typedef struct evp_pkey_st {
    int type;
    unsigned char reserved_04[8];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    unsigned char reserved_10[8];
} EVP_PKEY;

extern int EVP_PKEY_missing_parameters(EVP_PKEY *pkey);

/* Copies the shared numbers of one DSA key into another of the same kind. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by SSL_EVP_PKEY_copy_parameters and
   X509_get_pubkey_parameters.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBA358.c func_00BBA358
int EVP_PKEY_copy_parameters(EVP_PKEY *to, EVP_PKEY *from) {
    /* Both keys must be the same kind, and the source must have its shared numbers. */
    if (to->type != from->type) {
        /* Error report 6/104/102 (EVP): the two keys are of different kinds. */
        ERR_put_error(6, 104, 102, (void *)0, 0);
        goto err;
    }
    if (EVP_PKEY_missing_parameters(from)) {
        /* Error report 6/104/115 (EVP): the key has no shared numbers to copy. */
        ERR_put_error(6, 104, 115, (void *)0, 0);
        goto err;
    }
    /* Only DSA keys (kind 116) have shared numbers: copy p, q and g, freeing the old ones. Any other kind passes with
       nothing copied. */
    if (to->type == 116) {
        BIGNUM *a;
        if ((a = BN_dup(from->pkey.dsa->p)) == ((void *)0)) {
            goto err;
        }
        if (to->pkey.dsa->p != ((void *)0)) {
            BN_free(to->pkey.dsa->p);
        }
        to->pkey.dsa->p = a;
        if ((a = BN_dup(from->pkey.dsa->q)) == ((void *)0)) {
            goto err;
        }
        if (to->pkey.dsa->q != ((void *)0)) {
            BN_free(to->pkey.dsa->q);
        }
        to->pkey.dsa->q = a;
        if ((a = BN_dup(from->pkey.dsa->g)) == ((void *)0)) {
            goto err;
        }
        if (to->pkey.dsa->g != ((void *)0)) {
            BN_free(to->pkey.dsa->g);
        }
        to->pkey.dsa->g = a;
    }
    return 1;
err:
    return 0;
}
