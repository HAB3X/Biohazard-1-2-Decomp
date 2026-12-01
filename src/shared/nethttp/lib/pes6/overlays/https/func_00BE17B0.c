// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE17B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CC38 d2i_ASN1_BIT_STRING
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00BB3380 ERR_put_error
#define func_00BE0020 d2i_X509_ALGOR
#define func_00BE1210 d2i_X509_CRL_INFO
#define func_00BE17B0 d2i_X509_CRL
#define func_00BE1AE8 X509_CRL_new
#define func_00BE1C60 X509_CRL_free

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
typedef struct Netscape_spkac_st NETSCAPE_SPKAC;
typedef struct Netscape_spki_st {
    NETSCAPE_SPKAC *spkac;
    X509_ALGOR *sig_algor;
    ASN1_STRING *signature;
} NETSCAPE_SPKI;
extern X509_ALGOR *func_00BE0020(X509_ALGOR **a, unsigned char **pp, long length);
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern NETSCAPE_SPKAC *func_00BE1210(NETSCAPE_SPKAC **a, unsigned char **pp, long length);
extern NETSCAPE_SPKI *func_00BE1AE8();
extern void func_00BE1C60(NETSCAPE_SPKI *a);


// src: PES6 src/overlays/https/func_00BE17B0.c func_00BE17B0
NETSCAPE_SPKI *func_00BE17B0(NETSCAPE_SPKI **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    NETSCAPE_SPKI *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (NETSCAPE_SPKI *)func_00BE1AE8()) == ((void *)0)) {
            c.line = 188;
            goto err;
        }
    } else
        ret = *a;
    ;
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    ;
    if (!func_00B9F450(&c, &length)) {
        c.line = 191;
        goto err;
    };
    c.q = c.p;
    if (func_00BE1210(&ret->spkac, &c.p, c.slen) == ((void *)0)) {
        c.line = 192;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (func_00BE0020(&ret->sig_algor, &c.p, c.slen) == ((void *)0)) {
        c.line = 193;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (func_00B9CC38(&ret->signature, &c.p, c.slen) == ((void *)0)) {
        c.line = 194;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    if (!func_00B9F3D0(&c)) {
        c.line = 196;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;
    ;
err:
    func_00BB3380(13, 163, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BE1C60(ret);
    return (void *)0;
}
