// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1AE8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F628 ASN1_STRING_type_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BE0218 X509_ALGOR_new
#define func_00BE1A28 X509_CRL_INFO_new
#define func_00BE1AE8 X509_CRL_new

typedef unsigned int size_t;
extern void *func_00BC0A38(size_t __size);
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
typedef struct X509_crl_info_st X509_CRL_INFO;
typedef struct X509_crl_st {
    X509_CRL_INFO *crl;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    int references;
} X509_CRL;
extern X509_ALGOR *func_00BE0218(void);
extern X509_CRL_INFO *func_00BE1A28();


// src: PES6 src/overlays/https/func_00BE1AE8.c func_00BE1AE8
X509_CRL *func_00BE1AE8() {
    X509_CRL *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_CRL *)func_00BC0A38(sizeof(X509_CRL))) == ((void *)0)) {
        c.line = 236;
        goto err2;
    };
    ret->references = 1;
    if ((ret->crl = func_00BE1A28()) == ((void *)0))
        return (void *)0;
    if ((ret->sig_alg = func_00BE0218()) == ((void *)0))
        return (void *)0;
    if ((ret->signature = (ASN1_STRING *)func_00B9F628(3)) == ((void *)0))
        return (void *)0;
    return ret;
err2:
    func_00BB3380(13, 206, 1 | 32, (void *)0, 0);

    return (void *)0;
}
