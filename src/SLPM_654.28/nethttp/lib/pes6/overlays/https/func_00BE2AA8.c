// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2AA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F628 ASN1_STRING_type_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BE0218 X509_ALGOR_new
#define func_00BE2AA8 X509_SIG_new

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
typedef struct asn1_type_st {
    int type;
    union {
        char *ptr;
        ASN1_STRING *asn1_string;
        ASN1_OBJECT *object;
        ASN1_STRING *integer;
        ASN1_STRING *bit_string;
        ASN1_STRING *octet_string;
        ASN1_STRING *printablestring;
        ASN1_STRING *t61string;
        ASN1_STRING *ia5string;
        ASN1_STRING *generalstring;
        ASN1_STRING *bmpstring;
        ASN1_STRING *universalstring;
        ASN1_STRING *utctime;
        ASN1_STRING *generalizedtime;
        ASN1_STRING *set;
        ASN1_STRING *sequence;
    } value;
} ASN1_TYPE;
extern ASN1_STRING *func_00B9F628(int type);
typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;
typedef struct X509_sig_st {
    X509_ALGOR *algor;
    ASN1_STRING *digest;
} X509_SIG;
extern X509_ALGOR *func_00BE0218(void);


// src: PES6 src/overlays/https/func_00BE2AA8.c func_00BE2AA8
X509_SIG *func_00BE2AA8() {
    X509_SIG *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_SIG *)func_00BC0A38(sizeof(X509_SIG))) == ((void *)0)) {
        c.line = 55;
        goto err2;
    };
    if ((ret->algor = func_00BE0218()) == ((void *)0))
        return (void *)0;
    if ((ret->digest = (ASN1_STRING *)func_00B9F628(4)) == ((void *)0))
        return (void *)0;
    return ret;
err2:
    func_00BB3380(13, 219, 1 | 32, (void *)0, 0);

    return (void *)0;
}
