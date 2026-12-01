// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2220.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CC38 d2i_ASN1_BIT_STRING
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00BB3380 ERR_put_error
#define func_00BBA788 EVP_PKEY_free
#define func_00BE0020 d2i_X509_ALGOR
#define func_00BE2220 d2i_X509_PUBKEY
#define func_00BE23F0 X509_PUBKEY_new
#define func_00BE2470 X509_PUBKEY_free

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
typedef struct evp_pkey_st EVP_PKEY;
extern void func_00BBA788(EVP_PKEY *pkey);
typedef struct X509_algor_st X509_ALGOR;
typedef struct X509_pubkey_st {
    X509_ALGOR *algor;
    ASN1_STRING *public_key;
    struct evp_pkey_st *pkey;
} X509_PUBKEY;
extern X509_ALGOR *func_00BE0020(X509_ALGOR **a, unsigned char **pp, long length);
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern X509_PUBKEY *func_00BE23F0();
extern void func_00BE2470(X509_PUBKEY *a);


// src: PES6 src/overlays/https/func_00BE2220.c func_00BE2220
X509_PUBKEY *func_00BE2220(X509_PUBKEY **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_PUBKEY *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_PUBKEY *)func_00BE23F0()) == ((void *)0)) {
            c.line = 47;
            goto err;
        }
    } else
        ret = *a;

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!func_00B9F450(&c, &length)) {
        c.line = 50;
        goto err;
    }

    c.q = c.p;
    if (func_00BE0020(&ret->algor, &c.p, c.slen) == ((void *)0)) {
        c.line = 51;
        goto err;
    }
    c.slen -= c.p - c.q;

    c.q = c.p;
    if (func_00B9CC38(&ret->public_key, &c.p, c.slen) == ((void *)0)) {
        c.line = 52;
        goto err;
    }
    c.slen -= c.p - c.q;

    if (ret->pkey != ((void *)0)) {
        func_00BBA788(ret->pkey);
        ret->pkey = (void *)0;
    }
    if (!func_00B9F3D0(&c)) {
        c.line = 58;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;

err:
    func_00BB3380(13, 170, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BE2470(ret);
    return (void *)0;
}
