// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_LOOKUP_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD210.c. */

#include "nethttp/sslc/mem.h"
#include "pes6/https/ssleay_091b_types.h"

typedef struct x509_lookup_method_st {
    char *name;
    int (*new_item)();
    void (*R_free)();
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

// src: PES6 src/overlays/https/func_00BDD210.c func_00BDD210
void X509_LOOKUP_free(X509_LOOKUP *ctx) {
    if (ctx == 0) {
        return;
    }
    if ((ctx->method != 0) && (ctx->method->R_free != 0)) {
        ctx->method->R_free(ctx);
    }
    R_free((char *)ctx);
}
