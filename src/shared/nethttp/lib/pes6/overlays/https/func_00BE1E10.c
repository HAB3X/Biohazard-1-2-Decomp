// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1E10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CEB0 d2i_ASN1_BOOLEAN
#define func_00B9E720 d2i_ASN1_OBJECT
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00BA00F8 d2i_ASN1_OCTET_STRING
#define func_00BB3380 ERR_put_error
#define func_00BE1E10 d2i_X509_EXTENSION
#define func_00BE2060 X509_EXTENSION_new
#define func_00BE20F0 X509_EXTENSION_free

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
extern int func_00B9CEB0(int *a, unsigned char **pp, long length);
extern ASN1_STRING *func_00BA00F8(ASN1_STRING **a, unsigned char **pp, long length);
extern int func_00B9F3D0(ASN1_CTX *c);
typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    unsigned char reserved_0c[4];
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern X509_EXTENSION *func_00BE2060();
extern void func_00BE20F0(X509_EXTENSION *a);


// src: PES6 src/overlays/https/func_00BE1E10.c func_00BE1E10
X509_EXTENSION *func_00BE1E10(X509_EXTENSION **a, unsigned char **pp, long length) {
    int i;
    ASN1_CTX c;
    X509_EXTENSION *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_EXTENSION *)func_00BE2060()) == ((void *)0)) {
            c.line = 56;
            goto err;
        }
    } else
        ret = *a;

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!func_00B9F450(&c, &length)) {
        c.line = 59;
        goto err;
    }

    c.q = c.p;
    if (func_00B9E720(&ret->object, &c.p, c.slen) == ((void *)0)) {
        c.line = 60;
        goto err;
    }
    c.slen -= c.p - c.q;

    if ((ret->argp != ((void *)0)) && (ret->ex_free != ((void *)0)))
        ret->ex_free(ret);
    ret->argl = 0;
    ret->argp = (void *)0;
    ret->netscape_hack = 0;
    if ((c.slen != 0) && ((*c.p) == (0x00 | 1))) {
        c.q = c.p;
        if (func_00B9CEB0(&i, &c.p, c.slen) < 0)
            goto err;
        ret->critical = i;
        c.slen -= c.p - c.q;
        if (ret->critical == 0)
            ret->netscape_hack = 1;
    }
    c.q = c.p;
    if (func_00BA00F8(&ret->value, &c.p, c.slen) == ((void *)0)) {
        c.line = 76;
        goto err;
    }
    c.slen -= c.p - c.q;

    if (!func_00B9F3D0(&c)) {
        c.line = 78;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;

err:
    func_00BB3380(13, 165, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BE20F0(ret);
    return (void *)0;
}
