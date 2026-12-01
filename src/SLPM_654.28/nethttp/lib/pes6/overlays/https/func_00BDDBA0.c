// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDBA0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C405F8 D_00719AB8
#define func_00BB4FC0 CRYPTO_free_ex_data
#define func_00BDA010 sk_pop_free
#define func_00BDDBA0 X509_STORE_CTX_cleanup
#define func_00BE3280 X509_free

#include "pes6/https/ssleay_091b_types.h"

extern void *memset(void *, int, size_t);
extern void func_00BDA010(STACK *st, void (*func)());
extern void func_00BB4FC0(STACK *meth, char *obj, CRYPTO_EX_DATA *ad);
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
extern void func_00BE3280(X509 *a);
extern STACK *D_00C405F8;

// src: PES6 src/overlays/https/func_00BDDBA0.c func_00BDDBA0
void func_00BDDBA0(X509_STORE_CTX *ctx) {
    if (ctx->chain != 0) {
        func_00BDA010(ctx->chain, func_00BE3280);
        ctx->chain = (void *)0;
    }
    func_00BB4FC0(D_00C405F8, (char *)ctx, &ctx->ex_data);
    memset(&ctx->ex_data, 0, sizeof(CRYPTO_EX_DATA));
}
