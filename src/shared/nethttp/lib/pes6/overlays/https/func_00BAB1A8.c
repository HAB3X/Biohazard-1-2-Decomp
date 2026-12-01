// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB1A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA29D8 BIO_new
#define func_00BA2B20 BIO_free
#define func_00BA2FC0 BIO_ctrl
#define func_00BA92E0 BIO_s_file
#define func_00BAB1A8 X509_load_crl_file
#define func_00BB3380 ERR_put_error
#define func_00BB3538 ERR_clear_error
#define func_00BB3590 ERR_peek_error
#define func_00BDD8A8 X509_STORE_add_crl
#define func_00BE1C60 X509_CRL_free

typedef struct bio_method_st BIO_METHOD;
typedef struct bio_st BIO;
extern BIO_METHOD *func_00BA92E0(void);
extern BIO *func_00BA29D8(BIO_METHOD *type);
extern int func_00BA2B20(BIO *a);
extern long func_00BA2FC0(BIO *bp, int cmd, long larg, char *parg);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
extern unsigned long func_00BB3590(void);
extern void func_00BB3538(void);
typedef struct x509_st X509;
typedef struct x509_store_st X509_STORE;
typedef struct x509_lookup_st {
    unsigned char reserved_00[16];
    X509_STORE *store_ctx;
} X509_LOOKUP;
extern int func_00BDD8A8(X509_STORE *ctx, X509 *x);
extern X509 *func_0070D378(BIO *bp, X509 *x509);
extern void func_00BE1C60(X509 *a);
extern X509 *func_006EBA78(BIO *bp, X509 **x, int (*cb)());


// src: PES6 src/overlays/https/func_00BAB1A8.c func_00BAB1A8
int func_00BAB1A8(X509_LOOKUP *ctx, char *file, int type) {
    int ret = 0;
    BIO *in = (void *)0;
    int i;
    int count = 0;
    X509 *x = (void *)0;
    if (file == ((void *)0))
        return 1;
    in = func_00BA29D8(func_00BA92E0());
    if ((in == ((void *)0)) || (func_00BA2FC0(in, 108, 0x01 | 0x02, file) <= 0)) {
        func_00BB3380(11, 225, 2050, (void *)0, 0);
        goto err;
    }
    if (type == 1) {
        for (;;) {
            x = func_006EBA78(in, (void *)0, (void *)0);
            if (x == ((void *)0)) {
                if ((((int)(func_00BB3590() & 0xfffL)) == 108) && (count > 0)) {
                    func_00BB3538();
                    break;
                } else {
                    func_00BB3380(11, 225, 2057, (void *)0, 0);
                    goto err;
                }
            }
            i = func_00BDD8A8(ctx->store_ctx, x);
            if (!i)
                goto err;
            count++;
            func_00BE1C60(x);
            x = (void *)0;
        }

        ret = count;
    } else if (type == 2) {
        x = func_0070D378(in, (void *)0);
        if (x == ((void *)0)) {
            func_00BB3380(11, 225, 2061, (void *)0, 0);
            goto err;
        }
        i = func_00BDD8A8(ctx->store_ctx, x);
        if (!i)
            goto err;
        ret = i;
    } else {
        func_00BB3380(11, 225, 154, (void *)0, 0);
        goto err;
    }
err:
    if (x != ((void *)0))
        func_00BE1C60(x);

    if (in != ((void *)0))
        func_00BA2B20(in);
    return ret;
}
