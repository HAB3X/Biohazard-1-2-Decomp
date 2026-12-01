// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD2A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDD2A8 X509_LOOKUP_ctrl

#include "pes6/https/ssleay_091b_types.h"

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


// src: PES6 src/overlays/https/func_00BDD2A8.c func_00BDD2A8
int func_00BDD2A8(X509_LOOKUP *ctx, int cmd, char *argc, long argl, char **ret) {
    if (ctx->method == 0)
        return -1;
    if (ctx->method->ctrl != 0)
        return ctx->method->ctrl(ctx, cmd, argc, argl, ret);
    else
        return 1;
}
