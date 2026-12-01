// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDF458.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDCB80 X509_get_issuer_name
#define func_00BDCB90 X509_get_subject_name
#define func_00BDCBB0 X509_NAME_cmp
#define func_00BDCE40 X509_get_pubkey
#define func_00BDD038 X509_get_notBefore
#define func_00BDD048 X509_get_notAfter
#define func_00BDDDC0 X509_verify
#define func_00BDDF98 X509_cmp_current_time
#define func_00BDEF88 null_cb
#define func_00BDF458 internal_verify

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;
typedef struct asn1_string_st ASN1_STRING;
typedef struct evp_pkey_st EVP_PKEY;
typedef struct X509_name_st X509_NAME;
typedef struct x509_st {
    unsigned char reserved_00[16];
    int valid;
    unsigned char reserved_14[8];
} X509;
typedef struct x509_store_st {
    unsigned char reserved_00[16];
    int (*verify_cb)();
    unsigned char reserved_14[12];
} X509_STORE;
typedef struct x509_store_state_st {
    X509_STORE *ctx;
    unsigned char reserved_04[24];
    STACK *chain;
    int error_depth;
    int error;
    X509 *current_cert;
    unsigned char reserved_2c[4];
} X509_STORE_CTX;
extern int func_00BDDDC0(X509 *a, EVP_PKEY *r);
extern X509_NAME *func_00BDCB80(X509 *a);
extern X509_NAME *func_00BDCB90(X509 *a);
extern int func_00BDCBB0(X509_NAME *a, X509_NAME *b);
extern int func_00BDEF88(int ok, X509_STORE_CTX *e);
extern int func_00BDDF98(ASN1_STRING *ctm);
extern EVP_PKEY *func_00BDCE40(X509 *x);
extern ASN1_STRING *func_00BDD038(X509 *);
extern ASN1_STRING *func_00BDD048(X509 *);


// src: PES6 src/overlays/https/func_00BDF458.c func_00BDF458
int func_00BDF458(X509_STORE_CTX *ctx) {
    int i;
    int ok = 0;
    int n;
    X509 *xs;
    X509 *xi;
    EVP_PKEY *pkey = (void *)0;
    int (*cb)();
    cb = ctx->ctx->verify_cb;
    if (cb == ((void *)0))
        cb = func_00BDEF88;
    n = ctx->chain->num;
    ctx->error_depth = n - 1;
    n--;
    xi = (X509 *)ctx->chain->data[n];
    if (func_00BDCBB0(func_00BDCB90(xi), func_00BDCB80(xi)) == 0)
        xs = xi;
    else {
        if (n <= 0) {
            ctx->error = 21;
            ctx->current_cert = xi;
            ok = cb(0, ctx);
            goto end;
        } else {
            n--;
            ctx->error_depth = n;
            xs = (X509 *)ctx->chain->data[n];
        }
    }
    while (n >= 0) {
        ctx->error_depth = n;
        if (!xs->valid) {
            if ((pkey = func_00BDCE40(xi)) == ((void *)0)) {
                ctx->error = 6;
                ctx->current_cert = xi;
                ok = (*cb)(0, ctx);
                if (!ok)
                    goto end;
            }
            if (func_00BDDDC0(xs, pkey) <= 0) {
                ctx->error = 7;
                ctx->current_cert = xs;
                ok = (*cb)(0, ctx);
                if (!ok)
                    goto end;
            }
            pkey = (void *)0;
            i = func_00BDDF98(func_00BDD038(xs));
            if (i == 0) {
                ctx->error = 13;
                ctx->current_cert = xs;
                ok = (*cb)(0, ctx);
                if (!ok)
                    goto end;
            }
            if (i > 0) {
                ctx->error = 9;
                ctx->current_cert = xs;
                ok = (*cb)(0, ctx);
                if (!ok)
                    goto end;
            }
            xs->valid = 1;
        }
        i = func_00BDDF98(func_00BDD048(xs));
        if (i == 0) {
            ctx->error = 14;
            ctx->current_cert = xs;
            ok = (*cb)(0, ctx);
            if (!ok)
                goto end;
        }
        if (i < 0) {
            ctx->error = 10;
            ctx->current_cert = xs;
            ok = (*cb)(0, ctx);
            if (!ok)
                goto end;
        }
        ctx->current_cert = xs;
        ok = (*cb)(1, ctx);
        if (!ok)
            goto end;
        n--;
        if (n >= 0) {
            xi = xs;
            xs = (X509 *)ctx->chain->data[n];
        }
    }

    ok = 1;
end:
    return ok;
}
