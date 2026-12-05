// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_digest.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDEE8.c. */

#include "nethttp/sslc/stack.h"
#include "nethttp/sslc/asn1.h"

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

typedef struct env_md_st {
    int type;
    int pkey_type;
    int md_size;
    void (*init)();
    void (*update)();
    void (*final)();
    int (*sign)();
    int (*verify)();
    int required_pkey_type[5];
    int block_size;
    int ctx_size;
} EVP_MD;

typedef struct X509_name_st {
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned long hash;
} X509_NAME;

typedef struct pkcs7_issuer_and_serial_st {
    X509_NAME *issuer;
    ASN1_STRING *serial;
} PKCS7_ISSUER_AND_SERIAL;

extern int i2d_X509(PKCS7_ISSUER_AND_SERIAL *a, unsigned char **pp);

// src: PES6 src/overlays/https/func_00BDDEE8.c func_00BDDEE8
int X509_digest(PKCS7_ISSUER_AND_SERIAL *data, EVP_MD *type, unsigned char *md, unsigned int *len) {
    return ASN1_digest((int (*)())i2d_X509, type, (char *)data, md, len);
}
