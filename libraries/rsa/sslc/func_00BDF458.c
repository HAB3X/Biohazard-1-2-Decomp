// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDF458.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   internal_verify: checks each certificate of the built chain from the root down: signature and validity period,
   reporting through the verify callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDF458.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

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

extern int X509_verify(X509 *a, EVP_PKEY *r);

extern X509_NAME *X509_get_issuer_name(X509 *a);

extern X509_NAME *X509_get_subject_name(X509 *a);

extern int X509_NAME_cmp(X509_NAME *a, X509_NAME *b);

extern int null_cb(int ok, X509_STORE_CTX *e);

extern int X509_cmp_current_time(ASN1_STRING *ctm);

extern EVP_PKEY *X509_get_pubkey(X509 *x);

extern ASN1_STRING *X509_get_notBefore(X509 *);

extern ASN1_STRING *X509_get_notAfter(X509 *);

/* Walks a finished chain from the top down and checks each certificate: its signature by the one above, and its
   dates against the clock. Each fault goes to the checking function (the program's own, set with
   SSL_CTX_set_verify, or null_cb), which may let it pass by answering 1. Out: 1 when the chain holds, 0 when not.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by X509_verify_cert.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDF458.c func_00BDF458
int internal_verify(X509_STORE_CTX *ctx) {
    int i;
    int ok = 0;
    int n;
    X509 *xs;
    X509 *xi;
    EVP_PKEY *pkey = (void *)0;
    int (*cb)();
    cb = ctx->ctx->verify_cb;
    if (cb == ((void *)0)) {
        cb = null_cb;
    }
    /* Start at the top of the chain. A top certificate that is not self-signed, with nothing below it to check, is
       error 21 (X509_V_ERR_UNABLE_TO_VERIFY_LEAF_SIGNATURE). */
    n = ctx->chain->num;
    ctx->error_depth = n - 1;
    n--;
    xi = (X509 *)ctx->chain->data[n];
    if (X509_NAME_cmp(X509_get_subject_name(xi), X509_get_issuer_name(xi)) == 0) {
        xs = xi;
    } else {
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
    /* Walk down the chain: `xi` is the issuer, `xs` the certificate it signed. Each fault is handed to the checking
       function `cb`, which says whether to go on (0 stops). */
    while (n >= 0) {
        ctx->error_depth = n;
        if (!xs->valid) {
            /* Error 6: the issuer's public key cannot be read. Error 7: the signature does not match. */
            if ((pkey = X509_get_pubkey(xi)) == ((void *)0)) {
                ctx->error = 6;
                ctx->current_cert = xi;
                ok = (*cb)(0, ctx);
                if (!ok) {
                    goto end;
                }
            }
            if (X509_verify(xs, pkey) <= 0) {
                ctx->error = 7;
                ctx->current_cert = xs;
                ok = (*cb)(0, ctx);
                if (!ok) {
                    goto end;
                }
            }
            pkey = (void *)0;
            /* The "valid from" date: error 13 when it cannot be read, 9 when it is still in the future. */
            i = X509_cmp_current_time(X509_get_notBefore(xs));
            if (i == 0) {
                ctx->error = 13;
                ctx->current_cert = xs;
                ok = (*cb)(0, ctx);
                if (!ok) {
                    goto end;
                }
            }
            if (i > 0) {
                ctx->error = 9;
                ctx->current_cert = xs;
                ok = (*cb)(0, ctx);
                if (!ok) {
                    goto end;
                }
            }
            xs->valid = 1;
        }
        /* The "valid until" date: error 14 when it cannot be read, 10 when it has passed (expired). */
        i = X509_cmp_current_time(X509_get_notAfter(xs));
        if (i == 0) {
            ctx->error = 14;
            ctx->current_cert = xs;
            ok = (*cb)(0, ctx);
            if (!ok) {
                goto end;
            }
        }
        if (i < 0) {
            ctx->error = 10;
            ctx->current_cert = xs;
            ok = (*cb)(0, ctx);
            if (!ok) {
                goto end;
            }
        }
        /* This certificate passed: tell the checking function (1), then step down to the next. */
        ctx->current_cert = xs;
        ok = (*cb)(1, ctx);
        if (!ok) {
            goto end;
        }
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
