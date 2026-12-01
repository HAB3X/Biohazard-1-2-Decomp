// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA998.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA588 BUF_MEM_free
#define func_00BAA998 free_dir
#define func_00BC0A88 R_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00BC0A88(void *);
extern void func_00BAA588(BUF_MEM *a);
typedef struct x509_lookup_method_st {
    char *name;
    int (*new_item)();
    void (*func_00BC0A88)();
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
typedef struct lookup_dir_st {
    BUF_MEM *buffer;
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
} BY_DIR;


// src: PES6 src/overlays/https/func_00BAA998.c func_00BAA998
void func_00BAA998(X509_LOOKUP *lu) {
    BY_DIR *a;
    int i;
    a = (BY_DIR *)lu->method_data;
    for (i = 0; i < a->num_dirs; i++)
        if (a->dirs[i] != 0)
            func_00BC0A88((char *)a->dirs[i]);

    if (a->dirs != 0)
        func_00BC0A88((char *)a->dirs);
    if (a->dirs_type != 0)
        func_00BC0A88((char *)a->dirs_type);
    if (a->buffer != 0)
        func_00BAA588(a->buffer);
    func_00BC0A88((char *)a);
}
