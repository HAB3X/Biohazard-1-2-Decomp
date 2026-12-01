// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2C38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9EBE8 d2i_ASN1_UTCTIME
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00BB3380 ERR_put_error
#define func_00BE2C38 d2i_X509_VAL
#define func_00BE2DF0 X509_VAL_new
#define func_00BE2E70 X509_VAL_free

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
extern ASN1_STRING *func_00B9EBE8(ASN1_STRING **a, unsigned char **pp, long length);
extern int func_00B9F3D0(ASN1_CTX *c);
typedef struct X509_val_st {
    ASN1_STRING *notBefore;
    ASN1_STRING *notAfter;
} X509_VAL;
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern X509_VAL *func_00BE2DF0();
extern void func_00BE2E70(X509_VAL *a);


// src: PES6 src/overlays/https/func_00BE2C38.c func_00BE2C38
X509_VAL *func_00BE2C38(X509_VAL **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_VAL *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_VAL *)func_00BE2DF0()) == ((void *)0)) {
            c.line = 41;
            goto err;
        }
    } else
        ret = *a;
    ;
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    if (!func_00B9F450(&c, &length)) {
        c.line = 44;
        goto err;
    };
    c.q = c.p;
    if (func_00B9EBE8(&ret->notBefore, &c.p, c.slen) == ((void *)0)) {
        c.line = 45;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (func_00B9EBE8(&ret->notAfter, &c.p, c.slen) == ((void *)0)) {
        c.line = 46;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if (!func_00B9F3D0(&c)) {
        c.line = 47;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;
    ;
err:
    func_00BB3380(13, 175, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BE2E70(ret);
    return (void *)0;
}
