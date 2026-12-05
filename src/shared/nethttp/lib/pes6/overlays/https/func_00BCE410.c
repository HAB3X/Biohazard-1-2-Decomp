// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_SESSION_cmp.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE410.c. */

#include "pes6/https/ssleay_091b_types.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;

typedef struct x509_cinf_st {
    ASN1_STRING *version;
    ASN1_STRING *serialNumber;
    X509_ALGOR *signature;
    X509_NAME *issuer;
    X509_VAL *validity;
    X509_NAME *subject;
    X509_PUBKEY *key;
    ASN1_STRING *issuerUID;
    ASN1_STRING *subjectUID;
    STACK *extensions;
} X509_CINF;

typedef struct x509_st {
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    int valid;
    int references;
    char *name;
} X509;

typedef struct ssl_session_st {
    int ssl_version;
    unsigned int key_arg_length;
    unsigned char key_arg[8];
    int master_key_length;
    unsigned char master_key[48];
    unsigned int session_id_length;
    unsigned char session_id[32];
    int not_resumable;
    struct cert_st *cert;
    X509 *peer;
    int references;
    long timeout;
    long time;
    COMP_CTX *compress_meth;
    SSL_CIPHER *cipher;
    unsigned long cipher_id;
    STACK *ciphers;
    CRYPTO_EX_DATA ex_data;
    struct ssl_session_st *prev;
    struct ssl_session_st *next;
} SSL_SESSION;

typedef struct cert_pkey_st {
    X509 *x509;
    EVP_PKEY *privatekey;
} CERT_PKEY;

typedef struct cert_st {
    int cert_type;
    CERT_PKEY *key;
    int valid;
    unsigned long mask;
    unsigned long export_mask;
    RSA *rsa_tmp;
    DH *dh_tmp;
    RSA *(*rsa_tmp_cb)();
    DH *(*dh_tmp_cb)();
    CERT_PKEY pkeys[5];
    STACK *cert_chain;
    int references;
} CERT;

// src: PES6 src/overlays/https/func_00BCE410.c func_00BCE410
int SSL_SESSION_cmp(SSL_SESSION *a, SSL_SESSION *b) {
    if (a->ssl_version != b->ssl_version) {
        return 1;
    }
    if (a->session_id_length != b->session_id_length) {
        return 1;
    }
    return memcmp_call(a->session_id, b->session_id, a->session_id_length);
}
