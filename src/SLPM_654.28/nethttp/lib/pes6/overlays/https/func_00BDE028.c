// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE028.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA850 X509_LOOKUP_hash_dir
#define func_00BAAF00 X509_LOOKUP_file
#define func_00BB3538 ERR_clear_error
#define func_00BDD2A8 X509_LOOKUP_ctrl
#define func_00BDD580 X509_STORE_add_lookup
#define func_00BDE028 X509_STORE_set_default_paths

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BB3538(void);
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
extern X509_LOOKUP *func_00BDD580(X509_STORE *v, X509_LOOKUP_METHOD *m);
extern X509_LOOKUP_METHOD *func_00BAA850(void);
extern X509_LOOKUP_METHOD *func_00BAAF00(void);
extern int func_00BDD2A8(X509_LOOKUP *ctx, int cmd, char *argc, long argl, char **ret);


// src: PES6 src/overlays/https/func_00BDE028.c func_00BDE028
int func_00BDE028(X509_STORE *ctx) {
    X509_LOOKUP *lookup;
    lookup = func_00BDD580(ctx, func_00BAAF00());
    if (lookup == 0)
        return 0;
    func_00BDD2A8(lookup, 1, (void *)0, (long)3, (void *)0);
    lookup = func_00BDD580(ctx, func_00BAA850());
    if (lookup == 0)
        return 0;
    func_00BDD2A8(lookup, 2, (void *)0, (long)3, (void *)0);
    func_00BB3538();
    return 1;
}
