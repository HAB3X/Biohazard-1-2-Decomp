// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1A28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00BE1CD8 X509_REVOKED_cmp
#define func_00B9F628 ASN1_STRING_type_new
#define func_00B9FF40 X509_NAME_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BD9A70 sk_new
#define func_00BE0218 X509_ALGOR_new
#define func_00BE1A28 X509_CRL_INFO_new

typedef unsigned int size_t;
extern void *func_00BC0A38(size_t __size);
typedef struct stack_st {
    unsigned char reserved_00[16];
    int (*comp)();
} STACK;
extern STACK *func_00BD9A70(int (*cmp)());
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;
typedef struct asn1_string_st ASN1_STRING;
extern ASN1_STRING *func_00B9F628(int type);
typedef struct X509_algor_st X509_ALGOR;
typedef struct X509_name_st X509_NAME;
typedef struct X509_revoked_st X509_REVOKED;
typedef struct X509_crl_info_st {
    ASN1_STRING *version;
    X509_ALGOR *sig_alg;
    X509_NAME *issuer;
    ASN1_STRING *lastUpdate;
    ASN1_STRING *nextUpdate;
    STACK *revoked;
    STACK *extensions;
} X509_CRL_INFO;
extern X509_ALGOR *func_00BE0218(void);
extern X509_NAME *func_00B9FF40(void);
extern int D_00BE1CD8(X509_REVOKED **a, X509_REVOKED **b);


// src: PES6 src/overlays/https/func_00BE1A28.c func_00BE1A28
X509_CRL_INFO *func_00BE1A28() {
    X509_CRL_INFO *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_CRL_INFO *)func_00BC0A38(sizeof(X509_CRL_INFO))) == ((void *)0)) {
        c.line = 218;
        goto err2;
    };
    ret->version = (void *)0;
    if ((ret->sig_alg = func_00BE0218()) == ((void *)0))
        return (void *)0;
    if ((ret->issuer = func_00B9FF40()) == ((void *)0))
        return (void *)0;
    if ((ret->lastUpdate = (ASN1_STRING *)func_00B9F628(23)) == ((void *)0))
        return (void *)0;
    ret->nextUpdate = (void *)0;
    if ((ret->revoked = func_00BD9A70((void *)0)) == ((void *)0))
        return (void *)0;
    if ((ret->extensions = func_00BD9A70((void *)0)) == ((void *)0))
        return (void *)0;
    ret->revoked->comp = (int (*)())D_00BE1CD8;
    return ret;
err2:
    func_00BB3380(13, 205, 1 | 32, (void *)0, 0);

    return (void *)0;
}
