// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF620.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BCD378 ssl_cert_new
#define func_00BCF620 SSL_CTX_use_certificate
#define func_00BCF6A8 ssl_set_cert

typedef struct x509_st X509;
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct ssl_ctx_st {
    unsigned char reserved_00[160];
    struct cert_st *default_cert;
    unsigned char reserved_a4[28];
} SSL_CTX;
typedef struct cert_st CERT;
extern CERT *func_00BCD378(void);
extern int func_00BCF6A8(CERT *c, X509 *cert);


// src: PES6 src/overlays/https/func_00BCF620.c func_00BCF620
int func_00BCF620(SSL_CTX *ctx, X509 *cert) {
    CERT *c;
    if (cert == ((void *)0)) {
        func_00BB3380(20, 171, 3 | 32, (void *)0, 0);
        return 0;
    }
    if (ctx->default_cert == ((void *)0)) {
        c = func_00BCD378();
        if (c == ((void *)0)) {
            func_00BB3380(20, 171, 1 | 32, (void *)0, 0);
            return 0;
        }
        ctx->default_cert = c;
    }
    c = ctx->default_cert;
    return func_00BCF6A8(c, cert);
}
