/* Declarations for Sony's web pages library (libhttp): the names, record layouts and function lists that the code in
   libraries/sony/libhttp shares.
   Nothing in this file runs by itself. The words these comments use are explained in libraries/README.md. */
/* NETHTTP.BIN: the SSL-C records several of the HTTPS library's files use: names, certificates, revocation lists, the
   certificate store and its lookups, and the SSL connection and session (laid out as in nethttp/sslc-2.1.0/ssl/ssl.h).
   The others are laid out as in SSLeay 0.9.1b, whose ssleay_091b_types.h holds the smaller records. */
#ifndef PES6_HTTPS_SSL_RECORDS_H
#define PES6_HTTPS_SSL_RECORDS_H

#include "http/ssleay_091b_types.h"
#include "http/x509_cinf.h"

typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;

typedef struct x509_st {
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    int valid;
    int references;
    char *name;
} X509;

typedef struct X509_crl_info_st {
    ASN1_STRING *version;
    X509_ALGOR *sig_alg;
    X509_NAME *issuer;
    ASN1_STRING *lastUpdate;
    ASN1_STRING *nextUpdate;
    STACK *revoked;
    STACK *extensions;
} X509_CRL_INFO;

typedef struct X509_crl_st {
    X509_CRL_INFO *crl;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    int references;
} X509_CRL;

typedef struct x509_object_st {
    int type;
    union {
        char *ptr;
        X509 *x509;
        X509_CRL *crl;
        EVP_PKEY *pkey;
    } data;
} X509_OBJECT;

typedef struct x509_lookup_method_st {
    char *name;
    int (*new_item)();
    void (*free_item)();
    int (*init)();
    int (*shutdown)();
    int (*ctrl)();
    int (*get_by_subject)();
    int (*get_by_issuer_serial)();
    int (*get_by_fingerprint)();
    int (*get_by_alias)();
} X509_LOOKUP_METHOD;

typedef struct x509_store_st {
    int cache;
    LHASH *certs;
    STACK *get_cert_methods;
    int (*verify)();
    int (*verify_cb)();
    CRYPTO_EX_DATA ex_data;
    int references;
    int depth;
} X509_STORE;

typedef struct x509_lookup_st {
    int init;
    int skip;
    X509_LOOKUP_METHOD *method;
    char *method_data;
    X509_STORE *store_ctx;
} X509_LOOKUP;

typedef struct x509_store_state_st {
    X509_STORE *ctx;
    int current_method;
    X509 *cert;
    STACK *untrusted;
    int depth;
    int valid;
    int last_untrusted;
    STACK *chain;
    int error_depth;
    int error;
    X509 *current_cert;
    CRYPTO_EX_DATA ex_data;
} X509_STORE_CTX;

typedef struct ssl_ctx_st SSL_CTX;

typedef struct ssl_session_st {
    int ssl_version;
    unsigned int key_arg_length;
    unsigned char key_arg[8];
    int master_key_length;
    unsigned char master_key[48];
    unsigned int session_id_length;
    unsigned char session_id[32];
    unsigned int sid_ctx_length;
    unsigned char sid_ctx[32];
    int not_resumable;
    struct cert_st *cert;
    X509 *peer;
    int references;
    long timeout;
    void *rtime;
    SSL_CIPHER *cipher;
    unsigned long cipher_id;
    STACK *ciphers;
    CRYPTO_EX_DATA ex_data;
    struct ssl_session_st *prev;
    struct ssl_session_st *next;
} SSL_SESSION;

typedef struct ssl_st {
    int version;
    int type;
    SSL_METHOD *method;
    BIO *rbio;
    BIO *wbio;
    BIO *bbio;
    int rwstate;
    int in_handshake;
    int (*handshake_func)();
    int server;
    int renegotiating;
    int shutdown;
    int state;
    int saved_state;            /* 0x34 */
    int rstate;                 /* 0x38 */
    BUF_MEM *init_buf;
    int init_num;
    int init_off;
    unsigned char *packet;
    unsigned int packet_length;
    struct ssl2_ctx_st *s2;
    struct ssl3_ctx_st *s3;     /* 0x54 */
    int read_ahead;
    int hit;
    STACK *cipher_list;
    STACK *cipher_list_by_id;
    int read_hash_size;         /* 0x68 */
    EVP_MD *read_hash;
    EVP_CIPHER_CTX *enc_read_ctx;
    int write_hash_size;        /* 0x74 */
    EVP_MD *write_hash;
    EVP_CIPHER_CTX *enc_write_ctx;
    void (*hash_free)();
    struct cert_st *cert;
    STACK *extra_certs;
    unsigned int sid_ctx_length;
    unsigned char sid_ctx[32];
    SSL_SESSION *session;       /* 0xB0 */
    int verify_mode;
    int verify_depth;
    int (*verify_callback)();
    void (*info_callback)();
    void (*alert_info_cb)();
    void *alert_info_cb_arg;
    void (*app_data_cb)();
    void *app_data_cb_arg;
    int error;
    int error_code;
    SSL_CTX *ctx;               /* 0xDC */
    int debug;
    long verify_result;
    CRYPTO_EX_DATA ex_data;
    STACK *client_CA;
    int references;
    unsigned long options;
    int first_packet;
    int client_version;
    int wbuf_size;
    int rbuf_size;
    long rcom_limit;
    long max_cert_list;
    EVP_MD_CTX *md_ctx;
} SSL;

#endif
