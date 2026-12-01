// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE0D80.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00BE1E10 d2i_X509_EXTENSION
#define D_00BE20F0 X509_EXTENSION_free
#define func_00B9DD38 d2i_ASN1_INTEGER
#define func_00B9EBE8 d2i_ASN1_UTCTIME
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00BA0268 d2i_ASN1_SET
#define func_00BB3380 ERR_put_error
#define func_00BE0D80 d2i_X509_REVOKED
#define func_00BE19A8 X509_REVOKED_new
#define func_00BE1B78 X509_REVOKED_free

typedef struct stack_st STACK;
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
extern ASN1_STRING *func_00B9DD38(ASN1_STRING **a, unsigned char **pp, long length);
extern ASN1_STRING *func_00B9EBE8(ASN1_STRING **a, unsigned char **pp, long length);
extern STACK *func_00BA0268(STACK **a, unsigned char **pp, long length, char *(*func)(),
                            void (*free_func)(), int ex_tag, int ex_class);
extern int func_00B9F3D0(ASN1_CTX *c);
typedef struct X509_extension_st X509_EXTENSION;
typedef struct X509_revoked_st {
    ASN1_STRING *serialNumber;
    ASN1_STRING *revocationDate;
    STACK *extensions;
    unsigned char reserved_0c[4];
} X509_REVOKED;
extern void D_00BE20F0(X509_EXTENSION *a);
extern X509_EXTENSION *D_00BE1E10(X509_EXTENSION **a, unsigned char **pp, long length);
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern X509_REVOKED *func_00BE19A8();
extern void func_00BE1B78(X509_REVOKED *a);


// src: PES6 src/overlays/https/func_00BE0D80.c func_00BE0D80
X509_REVOKED *func_00BE0D80(X509_REVOKED **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_REVOKED *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_REVOKED *)func_00BE19A8()) == ((void *)0)) {
            c.line = 56;
            goto err;
        }
    } else
        ret = *a;
    ;
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    if (!func_00B9F450(&c, &length)) {
        c.line = 59;
        goto err;
    };
    c.q = c.p;
    if (func_00B9DD38(&ret->serialNumber, &c.p, c.slen) == ((void *)0)) {
        c.line = 60;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (func_00B9EBE8(&ret->revocationDate, &c.p, c.slen) == ((void *)0)) {
        c.line = 61;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if ((c.slen != 0) && ((*c.p) == ((0x00 | 0x20) | 16))) {
        c.q = c.p;
        if (func_00BA0268(&ret->extensions, &c.p, c.slen, (char *(*)())D_00BE1E10,
                          (void (*)())D_00BE20F0, 16, 0x00) == ((void *)0)) {
            c.line = 63;
            goto err;
        }
        c.slen -= c.p - c.q;
        ;
        ;
    };
    if (!func_00B9F3D0(&c)) {
        c.line = 64;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;
    ;
err:
    func_00BB3380(13, 173, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BE1B78(ret);
    return (void *)0;
}
