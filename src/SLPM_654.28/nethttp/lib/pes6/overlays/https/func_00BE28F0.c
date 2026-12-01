// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE28F0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F740 asn1_add_error
#define func_00BA00F8 d2i_ASN1_OCTET_STRING
#define func_00BB3380 ERR_put_error
#define func_00BE0020 d2i_X509_ALGOR
#define func_00BE28F0 d2i_X509_SIG
#define func_00BE2AA8 X509_SIG_new
#define func_00BE2B28 X509_SIG_free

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
extern ASN1_STRING *func_00BA00F8(ASN1_STRING **a, unsigned char **pp, long l);
extern int func_00B9F3D0(ASN1_CTX *c);
typedef struct X509_pubkey_st X509_PUBKEY;
typedef struct Netscape_spkac_st {
    X509_PUBKEY *pubkey;
    ASN1_STRING *challenge;
} NETSCAPE_SPKAC;
extern X509_PUBKEY *func_00BE0020(X509_PUBKEY **a, unsigned char **pp, long length);
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern NETSCAPE_SPKAC *func_00BE2AA8();
extern void func_00BE2B28(NETSCAPE_SPKAC *a);


// src: PES6 src/overlays/https/func_00BE28F0.c func_00BE28F0
NETSCAPE_SPKAC *func_00BE28F0(NETSCAPE_SPKAC **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    NETSCAPE_SPKAC *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (NETSCAPE_SPKAC *)func_00BE2AA8()) == ((void *)0)) {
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
    if (func_00BE0020(&ret->pubkey, &c.p, c.slen) == ((void *)0)) {
        c.line = 45;
        goto err;
    }
    c.slen -= c.p - c.q;
    ;
    c.q = c.p;
    if (func_00BA00F8(&ret->challenge, &c.p, c.slen) == ((void *)0)) {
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
    func_00BB3380(13, 174, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BE2B28(ret);
    return (void *)0;
}
