// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD788.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C4E4C8 D_00779728
#define func_00BB3380 func_006E3848
#define func_00BB61D0 func_006E61C0
#define func_00BB62C0 func_006E62B0
#define func_00BC0748 func_006F0700
#define func_00BC0A38 func_006F09F0
#define func_00BC0A88 func_006F0A40
#define func_00BDD620 func_0070CD30
#define func_00BDD640 func_0070CD50

extern char D_00C4E4C8[];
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


// src: PES6 src/overlays/https/func_00BDD788.c func_00BDD788
int func_0070CE98(X509_STORE *ctx, X509 *x) {
    X509_OBJECT *obj;
    X509_OBJECT *r;
    int ret = 1;
    if (x == 0)
        return 0;
    obj = (X509_OBJECT *)func_00BC0A38(sizeof(X509_OBJECT));
    if (obj == 0) {
        func_00BB3380(11, 232, 1 | 32, 0, 0);
        return 0;
    }
    obj->type = 1;
    obj->data.x509 = x;
    func_00BC0748(1 | 8, 11, D_00C4E4C8, 72);
    func_00BDD620(obj);
    r = (X509_OBJECT *)func_00BB61D0(ctx->certs, (char *)obj);
    if (r != 0) {
        func_00BB62C0(ctx->certs, (char *)obj);
        func_00BDD640(obj);
        func_00BC0A88((char *)obj);
        func_00BB61D0(ctx->certs, (char *)r);
        func_00BB3380(11, 232, 155, 0, 0);
        ret = 0;
    }
    func_00BC0748(2 | 8, 11, D_00C4E4C8, 87);
    return ret;
}
