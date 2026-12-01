// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5BF8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9DB88 i2d_ASN1_INTEGER
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00BA4268 BN_num_bits
#define func_00BA49D0 BN_bn2bin
#define func_00BB3380 ERR_put_error
#define func_00BB5BF8 i2d_DSAparams
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;
extern int func_00BA4268(BIGNUM *a);
extern int func_00BA49D0(BIGNUM *a, unsigned char *to);
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
extern int func_00B9DB88(ASN1_STRING *a, unsigned char **pp);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);
typedef struct dsa_st {
    int pad;
    int version;
    int write_params;
    BIGNUM *p;
    BIGNUM *q;
    BIGNUM *g;
    BIGNUM *pub_key;
    BIGNUM *priv_key;
    BIGNUM *kinv;
    BIGNUM *r;
    int flags;
    char *method_mont_p;
    int references;
} DSA;


// src: PES6 src/overlays/https/func_00BB5BF8.c func_00BB5BF8
int func_00BB5BF8(DSA *a, unsigned char **pp) {
    BIGNUM *num[3];
    ASN1_STRING bs;
    unsigned int j;
    unsigned int i;
    unsigned int tot = 0;
    unsigned int len;
    unsigned int max = 0;
    int t;
    int ret = -1;
    unsigned char *p;
    if (a == ((void *)0))
        return 0;
    num[0] = a->p;
    num[1] = a->q;
    num[2] = a->g;
    for (i = 0; i < 3; i++) {
        if (num[i] == ((void *)0))
            continue;
        j = func_00BA4268(num[i]);
        len = (j == 0) ? (0) : ((j / 8) + 1);
        if (len > max)
            max = len;
        len = func_00B9F348(0, len, (num[i]->neg) ? (2 + 0x100) : (2));
        tot += len;
    }

    t = func_00B9F348(1, tot, 16);
    if (pp == ((void *)0))
        return t;
    p = *pp;
    func_00B9F1A0(&p, 1, tot, 16, 0x00);
    bs.type = 2;
    bs.data = (unsigned char *)func_00BC0A38(max + 4);
    if (bs.data == ((void *)0)) {
        func_00BB3380(13, 178, 1 | 32, (void *)0, 0);
        goto err;
    }
    for (i = 0; i < 3; i++) {
        if (num[i] == ((void *)0))
            continue;
        bs.length = func_00BA49D0(num[i], bs.data);
        func_00B9DB88(&bs, &p);
    }

    func_00BC0A88((char *)((char *)bs.data));
    ret = t;
err:
    *pp = p;

    return ret;
}
