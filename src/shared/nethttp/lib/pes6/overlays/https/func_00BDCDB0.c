// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_find_by_subject.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCDB0.c. */

#include "pes6/https/ssleay_091b_types.h"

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

extern X509_NAME *X509_get_subject_name(X509 *a);

extern int X509_NAME_cmp(X509_NAME *a, X509_NAME *b);

// src: PES6 src/overlays/https/func_00BDCDB0.c func_00BDCDB0
X509 *X509_find_by_subject(STACK *sk, X509_NAME *name) {
    X509 *x509;
    int i;
    for (i = 0; i < sk->num; i++) {
        x509 = (X509 *)sk->data[i];
        if (X509_NAME_cmp(X509_get_subject_name(x509), name) == 0) {
            return x509;
        }
    }

    return (void *)0;
}
