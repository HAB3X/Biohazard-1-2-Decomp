// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB5DB8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   i2d_PublicKey: DER encoding of an RSA or DSA public key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5DB8.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; RSA,
   DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides agree a
   shared key over an open line; reference count: how many parts of the program still use a record; it is freed when
   that reaches 0; stack (sk_): SSL-C's growable list of pointers; extra data (ex_data): numbered places where the
   program using the library can hang its own values on a record; error report a/b/c: a note kept in a list for a
   developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one
   passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/stack.h"

typedef struct crypto_ex_data_st {
    STACK *sk;
    int dummy;
} CRYPTO_EX_DATA;

typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

typedef struct bn_blinding_st {
    int init;
    BIGNUM *A;
    BIGNUM *Ai;
    BIGNUM *mod;
} BN_BLINDING;

typedef struct rsa_meth_st {
    char *name;
    int (*rsa_pub_enc)();
    int (*rsa_pub_dec)();
    int (*rsa_priv_enc)();
    int (*rsa_priv_dec)();
    int (*rsa_mod_exp)();
    int (*bn_mod_exp)();
    int (*init)();
    int (*finish)();
    int flags;
    char *app_data;
} RSA_METHOD;

typedef struct rsa_st {
    int pad;
    int version;
    RSA_METHOD *meth;
    BIGNUM *n;
    BIGNUM *e;
    BIGNUM *d;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *dmp1;
    BIGNUM *dmq1;
    BIGNUM *iqmp;
    CRYPTO_EX_DATA ex_data;
    int references;
    int flags;
    char *method_mod_n;
    char *method_mod_p;
    char *method_mod_q;
    char *bignum_data;
    BN_BLINDING *blinding;
} RSA;

extern int i2d_RSAPublicKey(RSA *a, unsigned char **pp);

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

extern int i2d_DSAPublicKey(DSA *a, unsigned char **pp);

typedef struct dh_st {
    int pad;
    int version;
    BIGNUM *p;
    BIGNUM *g;
    int length;
    BIGNUM *pub_key;
    BIGNUM *priv_key;
    int flags;
    char *method_mont_p;
} DH;

typedef struct evp_pkey_st {
    int type;
    int save_type;
    int references;
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    int save_parameters;
    STACK *attributes;
} EVP_PKEY;

/* Packs a public key, by the writer for its kind (RSA or DSA). Out: the length, or -1 with an error noted for
   another kind.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_PUBKEY_set.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5DB8.c func_00BB5DB8
int i2d_PublicKey(EVP_PKEY *a, unsigned char **pp) {
    switch (a->type) {
    case 6:
        return i2d_RSAPublicKey(a->pkey.rsa, pp);

    case 116:
        return i2d_DSAPublicKey(a->pkey.dsa, pp);

    default:
        /* Error report 13/184/146 (packed data (ASN.1)): the key kind is not handled here. */
        ERR_put_error(13, 184, 146, (void *)0, 0);
        return -1;
    }
}
