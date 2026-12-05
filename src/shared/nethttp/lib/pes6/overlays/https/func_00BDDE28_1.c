// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: HTTPS library code not yet named: func_0070D378.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDE28.c. */

#include "nethttp/sslc/stack.h"

typedef struct crypto_ex_data_st {
    STACK *sk;
    int dummy;
} CRYPTO_EX_DATA;

typedef struct bio_method_st {
    int type;
    char *name;
    int (*bwrite)();
    int (*bread)();
    int (*bputs)();
    int (*bgets)();
    long (*ctrl)();
    int (*create)();
    int (*destroy)();
} BIO_METHOD;

typedef struct bio_st {
    BIO_METHOD *method;
    long (*callback)(struct bio_st *, int, char *, int, long, long);
    char *cb_arg;
    int init;
    int shutdown;
    int flags;
    int retry_reason;
    int num;
    char *ptr;
    struct bio_st *next_bio;
    struct bio_st *prev_bio;
    int references;
    unsigned long num_read;
    unsigned long num_write;
    CRYPTO_EX_DATA ex_data;
} BIO;

typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;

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

extern DSA *X509_CRL_new(void);

extern DSA *d2i_X509_CRL(DSA **a, unsigned char **pp, long length);

/* likely: d2i_X509_CRL_bio (high; hands X509_CRL_new and d2i_X509_CRL to ASN1_d2i_bio; name held: the symbol list
   gives it to the function before, which is d2i_X509_bio). The types are the donor's. */
// src: PES6 src/overlays/https/func_00BDDE28.c func_00BDDE28
DSA *func_0070D378(BIO *bp, DSA *dsa) {
    return (DSA *)ASN1_d2i_bio((char *(*)())X509_CRL_new, (char *(*)())d2i_X509_CRL, bp, (unsigned char **)dsa);
}
