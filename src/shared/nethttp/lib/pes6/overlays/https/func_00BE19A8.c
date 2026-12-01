// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE19A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F628 ASN1_STRING_type_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BE19A8 X509_REVOKED_new

typedef unsigned int size_t;
extern void *func_00BC0A38(size_t __size);
typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;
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
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
extern ASN1_STRING *func_00B9F628(int type);
typedef struct X509_revoked_st {
    ASN1_STRING *serialNumber;
    ASN1_STRING *revocationDate;
    STACK *extensions;
    int sequence;
} X509_REVOKED;


// src: PES6 src/overlays/https/func_00BE19A8.c func_00BE19A8
X509_REVOKED *func_00BE19A8() {
    X509_REVOKED *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_REVOKED *)func_00BC0A38(sizeof(X509_REVOKED))) == ((void *)0)) {
        c.line = 205;
        goto err2;
    };
    if ((ret->serialNumber = (ASN1_STRING *)func_00B9F628(2)) == ((void *)0))
        return (void *)0;
    if ((ret->revocationDate = (ASN1_STRING *)func_00B9F628(23)) == ((void *)0))
        return (void *)0;
    ret->extensions = (void *)0;
    return ret;
err2:
    func_00BB3380(13, 218, 1 | 32, (void *)0, 0);

    return (void *)0;
}
