// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAED68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9DD38 d2i_ASN1_INTEGER
#define func_00B9F3D0 asn1_Finish
#define func_00B9F450 asn1_GetSequence
#define func_00B9F690 ASN1_STRING_free
#define func_00BA4890 BN_bin2bn
#define func_00BAED68 d2i_DSAPublicKey
#define func_00BB1FE0 DSA_new
#define func_00BB2260 DSA_free
#define func_00BB3380 ERR_put_error

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct bignum_st BIGNUM;
extern BIGNUM *func_00BA4890(unsigned char *s, int len, BIGNUM *ret);
typedef struct dsa_st {
    unsigned char reserved_00[8];
    int write_params;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    unsigned char reserved_1c[24];
} DSA;
extern DSA *func_00BB1FE0(void);
extern void func_00BB2260(DSA *r);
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
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;
extern void func_00B9F690(ASN1_STRING *a);
extern ASN1_STRING *func_00B9DD38(ASN1_STRING **a, unsigned char **pp, long length);
extern int func_00B9F3D0(ASN1_CTX *c);
extern int func_00B9F450(ASN1_CTX *c, long *length);


// src: PES6 src/overlays/https/func_00BAED68.c func_00BAED68
DSA *func_00BAED68(DSA **a, unsigned char **pp, long length) {
    int i = 130;
    ASN1_STRING *bs = (void *)0;
    ASN1_CTX c;
    DSA *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (DSA *)func_00BB1FE0()) == ((void *)0)) {
            c.line = 36;
            goto err;
        }
    } else
        ret = *a;

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if ((length != 0) && (((*c.p) & (~0x20)) == (0x00 | 2))) {
        c.slen = length;
        c.q = c.p;
        if (func_00B9DD38(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 43;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->pub_key = func_00BA4890(bs->data, bs->length, ret->pub_key)) == ((void *)0))
            goto err_bn;
        ret->write_params = 0;
    } else {
        if (!func_00B9F450(&c, &length)) {
            c.line = 50;
            goto err;
        }

        c.q = c.p;
        if (func_00B9DD38(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 51;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->pub_key = func_00BA4890(bs->data, bs->length, ret->p)) == ((void *)0))
            goto err_bn;
        c.q = c.p;
        if (func_00B9DD38(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 56;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->p = func_00BA4890(bs->data, bs->length, ret->p)) == ((void *)0))
            goto err_bn;
        c.q = c.p;
        if (func_00B9DD38(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 59;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->q = func_00BA4890(bs->data, bs->length, ret->q)) == ((void *)0))
            goto err_bn;
        c.q = c.p;
        if (func_00B9DD38(&bs, &c.p, c.slen) == ((void *)0)) {
            c.line = 62;
            goto err;
        }
        c.slen -= c.p - c.q;

        if ((ret->g = func_00BA4890(bs->data, bs->length, ret->g)) == ((void *)0))
            goto err_bn;
        ret->write_params = 1;
    }
    func_00B9F690((ASN1_STRING *)bs);
    bs = (void *)0;
    if (!func_00B9F3D0(&c)) {
        c.line = 70;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;

err_bn:
    i = 0x803;

err:
    func_00BB3380(13, 139, i, (void *)0, 0);

    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00BB2260(ret);
    if (bs != ((void *)0))
        func_00B9F690((ASN1_STRING *)bs);
    return (void *)0;
}
