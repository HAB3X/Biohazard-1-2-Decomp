// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0020.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E720 d2i_ASN1_OBJECT
#define func_00B9EF68 ASN1_check_infinite_end
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00BA0730 d2i_ASN1_TYPE
#define func_00BA0AB0 ASN1_TYPE_free
#define func_00BB3380 ERR_put_error
#define func_00BE0020 d2i_X509_ALGOR
#define func_00BE0218 X509_ALGOR_new
#define func_00BE0280 X509_ALGOR_free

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
typedef struct asn1_type_st ASN1_TYPE;
extern void func_00BA0AB0(ASN1_TYPE *a);
extern ASN1_TYPE *func_00BA0730(ASN1_TYPE **a, unsigned char **pp, long length);
extern ASN1_OBJECT *func_00B9E720(ASN1_OBJECT **a, unsigned char **pp, long length);
extern int func_00B9F3D0(ASN1_CTX *c);
extern int func_00B9EF68(unsigned char **p, long len);
typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern X509_ALGOR *func_00BE0218();
extern void func_00BE0280(X509_ALGOR *a);


// src: PES6 src/overlays/https/func_00BE0020.c func_00BE0020
X509_ALGOR *func_00BE0020(X509_ALGOR **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_ALGOR *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_ALGOR *)func_00BE0218()) == ((void *)0)) {
            c.line = 44;
            goto err;
        }
    } else
        ret = *a;
    ;
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    if (!func_00B9F450(&c, &length)) {
        c.line = 47;
        goto err;
    };
    c.q = c.p;
    if (func_00B9E720(&ret->algorithm, &c.p, c.slen) == ((void *)0)) {
        c.line = 48;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if (!(((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = func_00B9EF68(&c.p, c.slen)))) {
        c.q = c.p;
        if (func_00BA0730(&ret->parameter, &c.p, c.slen) == ((void *)0)) {
            c.line = 50;
            goto err;
        }
        c.slen -= c.p - c.q;
        ;
    } else {
        func_00BA0AB0(ret->parameter);
        ret->parameter = (void *)0;
    }
    if (!func_00B9F3D0(&c)) {
        c.line = 56;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;
    ;
err:
    func_00BB3380(13, 160, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BE0280(ret);
    return (void *)0;
}
