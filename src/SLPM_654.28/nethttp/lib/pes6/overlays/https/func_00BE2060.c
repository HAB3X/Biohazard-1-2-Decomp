// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2060.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F628 ASN1_STRING_type_new
#define func_00BB3380 ERR_put_error
#define func_00BB8168 OBJ_nid2obj
#define func_00BC0A38 R_malloc
#define func_00BE2060 X509_EXTENSION_new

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
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
extern ASN1_STRING *func_00B9F628(int type);
extern ASN1_OBJECT *func_00BB8168(int n);
typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;


// src: PES6 src/overlays/https/func_00BE2060.c func_00BE2060
X509_EXTENSION *func_00BE2060() {
    X509_EXTENSION *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_EXTENSION *)func_00BC0A38(sizeof(X509_EXTENSION))) == ((void *)0)) {
        c.line = 86;
        goto err2;
    };
    ret->object = func_00BB8168(0);
    if ((ret->value = (ASN1_STRING *)func_00B9F628(4)) == ((void *)0))
        return (void *)0;
    ret->critical = 0;
    ret->netscape_hack = 0;
    ret->argl = 0L;
    ret->argp = (void *)0;
    ret->ex_free = (void *)0;
    return ret;
err2:
    func_00BB3380(13, 208, 1 | 32, (void *)0, 0);

    return (void *)0;
}
