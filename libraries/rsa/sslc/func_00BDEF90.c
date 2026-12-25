// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDEF90.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_verify_cert.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEF90.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

extern char D_0071FA68[];

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

extern void sk_free(STACK *);

extern char *sk_delete_ptr(STACK *st, char *p);

extern int sk_push(STACK *st, char *data);

extern char *sk_pop(STACK *st);

extern STACK *sk_dup(STACK *st);

extern int R_locked_add(int *pointer, int amount, int type, char *file, int line);

typedef struct evp_pkey_st EVP_PKEY;

typedef struct X509_name_st X509_NAME;

typedef struct x509_st {
    unsigned char reserved_00[20];
    int references;
    unsigned char reserved_18[4];
} X509;

typedef struct X509_crl_st X509_CRL;

typedef struct x509_object_st {
    int type;
    union {
        char *ptr;
        X509 *x509;
        X509_CRL *crl;
        EVP_PKEY *pkey;
    } data;
} X509_OBJECT;

typedef struct x509_store_st {
    unsigned char reserved_00[12];
    int (*verify)();
    int (*verify_cb)();
    unsigned char reserved_14[16];
} X509_STORE;

typedef struct x509_store_state_st {
    X509_STORE *ctx;
    unsigned char reserved_04[4];
    X509 *cert;
    STACK *untrusted;
    int depth;
    unsigned char reserved_14[4];
    int last_untrusted;
    STACK *chain;
    int error_depth;
    int error;
    X509 *current_cert;
    unsigned char reserved_2c[8];
} X509_STORE_CTX;

extern void X509_OBJECT_free_contents(X509_OBJECT *a);

extern int X509_STORE_get_by_subject(X509_STORE_CTX *vs, int type, X509_NAME *name, X509_OBJECT *ret);

extern void X509_free(X509 *a);

extern X509_NAME *X509_get_issuer_name(X509 *a);

extern X509_NAME *X509_get_subject_name(X509 *a);

extern int X509_NAME_cmp(X509_NAME *a, X509_NAME *b);

extern X509 *X509_find_by_subject(STACK *sk, X509_NAME *name);

extern int null_cb(int ok, X509_STORE_CTX *e);

extern int internal_verify(X509_STORE_CTX *ctx);

extern int X509_get_pubkey_parameters(EVP_PKEY *pkey, STACK *chain);

/* Checks a certificate: builds the chain from it up through the certificates that signed it, first from those the
   other side sent and then from the trusted store, until one that signed itself is reached; then checks every link.
   This is the step that decides whether the game trusts the server. Out: 1 when the chain holds; 0 or less when not,
   with the reason kept in the working record.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link; called by sslcert_do_verify_cb.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDEF90.c func_00BDEF90
int X509_verify_cert(X509_STORE_CTX *ctx) {
    X509 *x;
    X509 *xtmp;
    X509 *chain_ss = (void *)0;
    X509_NAME *xn;
    X509_OBJECT obj;
    int depth;
    int i;
    int ok = 0;
    int num;
    int (*cb)();
    STACK *sktmp = (void *)0;
    /* Step 1: there must be a certificate to check; start the chain (the list from the server's certificate up to
       a trusted one) with it. `cb` is the program's checking function, or null_cb, which passes on the answer. */
    if (ctx->cert == ((void *)0)) {
        ERR_put_error(11, 236, 159, (void *)0, 0);
        return -1;
    }
    cb = ctx->ctx->verify_cb;
    if (cb == ((void *)0)) {
        cb = null_cb;
    }
    if (ctx->chain == ((void *)0)) {
        if (((ctx->chain = sk_new((void *)0)) == ((void *)0)) || (!sk_push(ctx->chain, (char *)ctx->cert))) {
            ERR_put_error(11, 236, 1 | 32, (void *)0, 0);
            goto end;
        }
        R_locked_add(&ctx->cert->references, 1, 3, D_0071FA68, 92);
        ctx->last_untrusted = 1;
    }
    if ((ctx->untrusted != ((void *)0)) && ((sktmp = sk_dup(ctx->untrusted)) == ((void *)0))) {
        ERR_put_error(11, 236, 1 | 32, (void *)0, 0);
        goto end;
    }
    /* Step 2: add the issuers the server sent too (untrusted), one by one, up to the depth limit, until one
       signed itself. */
    num = ctx->chain->num;
    x = (X509 *)ctx->chain->data[num - 1];
    depth = ctx->depth;
    for (;;) {
        if (depth <= num) {
            break;
        }
        xn = X509_get_issuer_name(x);
        if (X509_NAME_cmp(X509_get_subject_name(x), xn) == 0) {
            break;
        }
        if (ctx->untrusted != ((void *)0)) {
            xtmp = X509_find_by_subject(sktmp, xn);
            if (xtmp != ((void *)0)) {
                if (!sk_push(ctx->chain, (char *)xtmp)) {
                    ERR_put_error(11, 236, 1 | 32, (void *)0, 0);
                    goto end;
                }
                R_locked_add(&xtmp->references, 1, 3, D_0071FA68, 129);
                sk_delete_ptr(sktmp, (char *)xtmp);
                ctx->last_untrusted++;
                x = xtmp;
                num++;
                continue;
            }
        }
        break;
    }

    /* Step 3: a self-signed last certificate. On its own it is error 18 (X509_V_ERR_DEPTH_ZERO_SELF_SIGNED_CERT,
       "self-signed"); further up the chain it is set aside to see whether the trusted store has it. */
    i = ctx->chain->num;
    x = (X509 *)ctx->chain->data[i - 1];
    if (X509_NAME_cmp(X509_get_subject_name(x), X509_get_issuer_name(x)) == 0) {
        if (ctx->chain->num == 1) {
            ctx->error = 18;
            ctx->current_cert = x;
            ctx->error_depth = i - 1;
            ok = cb(0, ctx);
            if (!ok) {
                goto end;
            }
        } else {
            chain_ss = (X509 *)sk_pop(ctx->chain);
            ctx->last_untrusted--;
            num--;
            x = (X509 *)ctx->chain->data[num - 1];
        }
    }
    for (;;) {
        if (depth <= num) {
            break;
        }
        xn = X509_get_issuer_name(x);
        if (X509_NAME_cmp(X509_get_subject_name(x), xn) == 0) {
            break;
        }
        /* Step 4: look the next issuer up in the trusted store and add it. */
        ok = X509_STORE_get_by_subject(ctx, 1, xn, &obj);
        if (ok != 1) {
            if (ok == (-1)) {
                X509_OBJECT_free_contents(&obj);
                ERR_put_error(11, 236, 160, (void *)0, 0);
                return ok;
            } else if (ok != 0) {
                X509_OBJECT_free_contents(&obj);
                return ok;
            }
            break;
        }
        x = obj.data.x509;
        if (!sk_push(ctx->chain, (char *)obj.data.x509)) {
            X509_OBJECT_free_contents(&obj);
            ERR_put_error(11, 236, 1 | 32, (void *)0, 0);
            return 0;
        }
        num++;
    }

    /* Step 5: the chain does not end in a trusted self-signed certificate. Error 20 (the issuer is not in the
       store), or 2 (the issuer could not be found), or 19 (a self-signed certificate the store does not trust);
       the checking function decides whether to go on. */
    xn = X509_get_issuer_name(x);
    if (X509_NAME_cmp(X509_get_subject_name(x), xn) != 0) {
        if ((chain_ss == ((void *)0)) || (X509_NAME_cmp(X509_get_subject_name(chain_ss), xn) != 0)) {
            if (ctx->last_untrusted >= num) {
                ctx->error = 20;
            } else {
                ctx->error = 2;
            }
            ctx->current_cert = x;
        } else {
            sk_push(ctx->chain, (char *)chain_ss);
            num++;
            ctx->last_untrusted = num;
            ctx->current_cert = chain_ss;
            ctx->error = 19;
            chain_ss = (void *)0;
        }
        ctx->error_depth = num - 1;
        ok = cb(0, ctx);
        if (!ok) {
            goto end;
        }
    }
    /* Step 6: check the signatures and dates along the chain (the program's own check, or internal_verify). */
    X509_get_pubkey_parameters((void *)0, ctx->chain);
    if (ctx->ctx->verify != ((void *)0)) {
        ok = ctx->ctx->verify(ctx);
    } else {
        ok = internal_verify(ctx);
    }
    if (0) {
    end:
        X509_get_pubkey_parameters((void *)0, ctx->chain);
    }
    if (sktmp != ((void *)0)) {
        sk_free(sktmp);
    }
    if (chain_ss != ((void *)0)) {
        X509_free(chain_ss);
    }
    return ok;
}
