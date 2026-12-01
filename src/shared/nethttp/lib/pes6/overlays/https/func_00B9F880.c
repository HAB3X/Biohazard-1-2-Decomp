// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F880.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E720 d2i_ASN1_OBJECT
#define func_00B9EA60 d2i_ASN1_PRINTABLE
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00B9F880 d2i_X509_NAME_ENTRY
#define func_00BA0018 X509_NAME_ENTRY_new
#define func_00BA0090 X509_NAME_ENTRY_free
#define func_00BB3380 ERR_put_error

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
extern ASN1_OBJECT *func_00B9E720(ASN1_OBJECT **a, unsigned char **pp, long length);
extern ASN1_STRING *func_00B9EA60(ASN1_STRING **a, unsigned char **pp, long l);
extern int func_00B9F3D0(ASN1_CTX *c);
typedef struct X509_name_entry_st {
    unsigned char reserved_00[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    unsigned char reserved_10[4];
} X509_NAME_ENTRY;
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern X509_NAME_ENTRY *func_00BA0018();
extern void func_00BA0090(X509_NAME_ENTRY *a);


// src: PES6 src/overlays/https/func_00B9F880.c func_00B9F880
X509_NAME_ENTRY *func_00B9F880(X509_NAME_ENTRY **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_NAME_ENTRY *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_NAME_ENTRY *)func_00BA0018()) == ((void *)0)) {
            c.line = 62;
            goto err;
        }
    } else
        ret = *a;

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!func_00B9F450(&c, &length)) {
        c.line = 65;
        goto err;
    }

    c.q = c.p;
    if (func_00B9E720(&ret->object, &c.p, c.slen) == ((void *)0)) {
        c.line = 66;
        goto err;
    }
    c.slen -= c.p - c.q;

    c.q = c.p;
    if (func_00B9EA60(&ret->value, &c.p, c.slen) == ((void *)0)) {
        c.line = 67;
        goto err;
    }
    c.slen -= c.p - c.q;

    ret->set = 0;
    if (!func_00B9F3D0(&c)) {
        c.line = 69;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;

err:
    func_00BB3380(13, 168, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BA0090(ret);
    return (void *)0;
}
