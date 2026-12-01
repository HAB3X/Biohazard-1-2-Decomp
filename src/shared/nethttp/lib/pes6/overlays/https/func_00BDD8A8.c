// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD8A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BB61D0 lh_insert
#define func_00BB62C0 lh_delete
#define func_00BC0748 R_lock_ctrl
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BDD620 X509_OBJECT_up_ref_count
#define func_00BDD640 X509_OBJECT_free_contents
#define func_00BDD8A8 X509_STORE_add_crl

extern char D_0071F988[];
typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern void func_00BC0748(int mode, int type, char *file, int line);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct lhash_st LHASH;
extern char *func_00BB61D0(LHASH *lh, char *data);
extern char *func_00BB62C0(LHASH *lh, char *data);
typedef struct evp_pkey_st EVP_PKEY;
typedef struct x509_st X509;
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
    unsigned char reserved_00[4];
    LHASH *certs;
    unsigned char reserved_08[24];
} X509_STORE;
extern void func_00BDD620(X509_OBJECT *a);
extern void func_00BDD640(X509_OBJECT *a);


// src: PES6 src/overlays/https/func_00BDD8A8.c func_00BDD8A8
int func_00BDD8A8(X509_STORE *ctx, X509_CRL *x) {
    X509_OBJECT *obj;
    X509_OBJECT *r;
    int ret = 1;
    if (x == 0)
        return 0;
    obj = (X509_OBJECT *)func_00BC0A38(sizeof(X509_OBJECT));
    if (obj == 0) {
        func_00BB3380(11, 233, 1 | 32, 0, 0);
        return 0;
    }
    /* The PAL CRL path uses x for the initial presence check. */
    func_00BC0748(1 | 8, 11, D_0071F988, 113);
    func_00BDD620(obj);
    r = (X509_OBJECT *)func_00BB61D0(ctx->certs, (char *)obj);
    if (r != 0) {
        func_00BB62C0(ctx->certs, (char *)obj);
        func_00BDD640(obj);
        func_00BC0A88((char *)obj);
        func_00BB61D0(ctx->certs, (char *)r);
        func_00BB3380(11, 233, 155, 0, 0);
        ret = 0;
    }
    func_00BC0748(2 | 8, 11, D_0071F988, 128);
    return ret;
}
