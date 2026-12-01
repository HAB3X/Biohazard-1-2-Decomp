// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCFA50.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA29D8 BIO_new
#define func_00BA2B20 BIO_free
#define func_00BA2FC0 BIO_ctrl
#define func_00BA92E0 BIO_s_file
#define func_00BACE68 SSLCERT_PKEY_free
#define func_00BB3380 ERR_put_error
#define func_00BBAC00 func_006EBAB0
#define func_00BCF9C8 SSL_CTX_use_PrivateKey
#define func_00BCFA50 SSL_CTX_use_PrivateKey_file

typedef struct bio_method_st BIO_METHOD;
typedef struct bio_st BIO;
extern BIO_METHOD *func_00BA92E0(void);
extern BIO *func_00BA29D8(BIO_METHOD *type);
extern int func_00BA2B20(BIO *a);
extern long func_00BA2FC0(BIO *bp, int cmd, long larg, char *parg);
typedef struct evp_pkey_st EVP_PKEY;
extern void func_00BACE68(EVP_PKEY *pkey);
typedef int pem_password_cb(char *buf, int size, int rwflag);
extern EVP_PKEY *func_00BBAC00(BIO *bp, EVP_PKEY **x, pem_password_cb *);
extern void func_00BB3380(int lib, int func, int reason, const char *file, int line);
typedef struct ssl_ctx_st SSL_CTX;
extern struct ssl_ctx_st {
    unsigned char reserved_00[216];
    pem_password_cb *default_passwd_callback;
    unsigned char reserved_dc[44];
};
extern int func_00BCF9C8(SSL_CTX *ctx, EVP_PKEY *pkey);


// src: PES6 src/overlays/https/func_00BCFA50.c func_00BCFA50
int func_00BCFA50(SSL_CTX *ctx, const char *file, int type) {
    int j;
    int ret = 0;
    BIO *in;
    EVP_PKEY *pkey = 0;
    in = func_00BA29D8(func_00BA92E0());
    if (in == 0) {
        func_00BB3380(20, 176, 2055, 0, 0);
        goto end;
    }
    if (func_00BA2FC0(in, 108, 0x01 | 0x02, (char *)file) <= 0) {
        func_00BB3380(20, 176, 2050, 0, 0);
        goto end;
    }
    if (type == 1) {
        j = 0x809;
        pkey = func_00BBAC00(in, 0, ctx->default_passwd_callback);
    } else {
        func_00BB3380(20, 176, 124, 0, 0);
        goto end;
    }
    if (pkey == 0) {
        func_00BB3380(20, 176, j, 0, 0);
        goto end;
    }
    ret = func_00BCF9C8(ctx, pkey);
    func_00BACE68(pkey);
end:
    if (in != 0)
        func_00BA2B20(in);

    return ret;
}
