// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2FA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CC38 d2i_ASN1_BIT_STRING
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00BB3380 ERR_put_error
#define func_00BC0A88 R_free
#define func_00BDE398 X509_NAME_oneline
#define func_00BE0020 d2i_X509_ALGOR
#define func_00BE0570 d2i_X509_CINF
#define func_00BE2FA8 d2i_X509
#define func_00BE31C8 X509_new
#define func_00BE3280 X509_free

extern void func_00BC0A88(void *);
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
extern ASN1_STRING *func_00B9CC38(ASN1_STRING **a, unsigned char **pp, long length);
extern int func_00B9F3D0(ASN1_CTX *c);
typedef struct X509_algor_st X509_ALGOR;
typedef struct X509_name_st X509_NAME;
typedef struct x509_cinf_st {
    unsigned char reserved_00[20];
    X509_NAME *subject;
    unsigned char reserved_18[16];
} X509_CINF;
typedef struct x509_st {
    unsigned char reserved_00[4];
    X509_CINF *cert_info;
    X509_ALGOR *sig_alg;
    ASN1_STRING *signature;
    unsigned char reserved_10[8];
    char *name;
} X509;
extern X509_ALGOR *func_00BE0020(X509_ALGOR **a, unsigned char **pp, long length);
extern X509_CINF *func_00BE0570(X509_CINF **a, unsigned char **pp, long length);
extern char *func_00BDE398(X509_NAME *a, char *buf, int size);
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern X509 *func_00BE31C8();
extern void func_00BE3280(X509 *a);


// src: PES6 src/overlays/https/func_00BE2FA8.c func_00BE2FA8
X509 *func_00BE2FA8(X509 **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509 *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509 *)func_00BE31C8()) == ((void *)0)) {
            c.line = 61;
            goto err;
        }
    } else
        ret = *a;

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!func_00B9F450(&c, &length)) {
        c.line = 64;
        goto err;
    }

    c.q = c.p;
    if (func_00BE0570(&ret->cert_info, &c.p, c.slen) == ((void *)0)) {
        c.line = 65;
        goto err;
    }
    c.slen -= c.p - c.q;

    c.q = c.p;
    if (func_00BE0020(&ret->sig_alg, &c.p, c.slen) == ((void *)0)) {
        c.line = 66;
        goto err;
    }
    c.slen -= c.p - c.q;

    c.q = c.p;
    if (func_00B9CC38(&ret->signature, &c.p, c.slen) == ((void *)0)) {
        c.line = 67;
        goto err;
    }
    c.slen -= c.p - c.q;

    if (ret->name != ((void *)0))
        func_00BC0A88((char *)ret->name);
    ret->name = func_00BDE398(ret->cert_info->subject, (void *)0, 0);
    if (!func_00B9F3D0(&c)) {
        c.line = 72;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;

err:
    func_00BB3380(13, 159, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BE3280(ret);
    return (void *)0;
}
