// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0018.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F608 ASN1_STRING_new
#define func_00BA0018 X509_NAME_ENTRY_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc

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
typedef struct asn1_object_st ASN1_OBJECT;
typedef struct asn1_string_st ASN1_STRING;
extern ASN1_STRING *func_00B9F608(void);
typedef struct X509_name_entry_st {
    int reserved00;
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    int size;
} X509_NAME_ENTRY;


// src: PES6 src/overlays/https/func_00BA0018.c func_00BA0018
X509_NAME_ENTRY *func_00BA0018() {
    X509_NAME_ENTRY *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_NAME_ENTRY *)func_00BC0A38(sizeof(X509_NAME_ENTRY))) == ((void *)0)) {
        c.line = 238;
        goto err2;
    }

    ret->reserved00 = 0;
    ret->object = (void *)0;
    ret->set = 0;
    if ((ret->value = func_00B9F608()) == ((void *)0))
        return (void *)0;
    return ret;
err2:
    func_00BB3380(13, 211, 1 | 32, (void *)0, 0);

    return (void *)0;
}
