// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_STORE_set_default_paths.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE028.c. */

#include "pes6/https/ssleay_091b_types.h"

extern void ERR_clear_error(void);

typedef struct x509_lookup_method_st {
    char *name;
    int (*new_item)();
    void (*free)();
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
    char *certs;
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

extern X509_LOOKUP *X509_STORE_add_lookup(X509_STORE *v, X509_LOOKUP_METHOD *m);

extern X509_LOOKUP_METHOD *X509_LOOKUP_hash_dir(void);

extern X509_LOOKUP_METHOD *X509_LOOKUP_file(void);

extern int X509_LOOKUP_ctrl(X509_LOOKUP *ctx, int cmd, char *argc, long argl, char **ret);

// src: PES6 src/overlays/https/func_00BDE028.c func_00BDE028
int X509_STORE_set_default_paths(X509_STORE *ctx) {
    X509_LOOKUP *lookup;
    lookup = X509_STORE_add_lookup(ctx, X509_LOOKUP_file());
    if (lookup == 0) {
        return 0;
    }
    X509_LOOKUP_ctrl(lookup, 1, (void *)0, (long)3, (void *)0);
    lookup = X509_STORE_add_lookup(ctx, X509_LOOKUP_hash_dir());
    if (lookup == 0) {
        return 0;
    }
    X509_LOOKUP_ctrl(lookup, 2, (void *)0, (long)3, (void *)0);
    ERR_clear_error();
    return 1;
}
