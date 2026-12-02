// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FC88.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define func_00B9EF68 func_006CF900
#define func_00B9F3D0 func_006CFD68
#define func_00B9F450 func_006CFDE8
#define func_00B9F740 func_006D00D8
#define func_00B9F880 D_006D0218
#define func_00B9FF40 func_006D08D8
#define func_00B9FFD8 func_006D0970
#define func_00BA0090 D_006D0A28
#define func_00BA0268 func_006D0C00
#define func_00BAA5E0 func_006DAAA8
#define func_00BB3380 func_006E3848
#define func_00BD9F08 func_00709B20
#define memcpy func_00107B50

typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;
extern char *func_00BD9F08(STACK *st);
typedef struct buf_mem_st {
    int length;
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;
extern int func_00BAA5E0(BUF_MEM *str, int len);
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
extern STACK *func_00BA0268(STACK **a, unsigned char **pp, long length, char *(*func)(),
                            void (*free_func)(), int ex_tag, int ex_class);
extern int func_00B9F3D0(ASN1_CTX *c);
extern int func_00B9EF68(unsigned char **p, long len);
typedef struct X509_name_entry_st {
    unsigned char reserved_00[12];
    int set;
} X509_NAME_ENTRY;
typedef struct X509_name_st {
    unsigned char reserved_00[4];
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_10[8];
} X509_NAME;
extern int func_00B9F450(ASN1_CTX *c, long *length);
extern void func_00B9F740(unsigned char *address, int offset);
extern X509_NAME_ENTRY *func_00B9F880(X509_NAME_ENTRY **a, unsigned char **pp, long length);
extern X509_NAME *func_00B9FF40();
extern void func_00B9FFD8(X509_NAME *a);
extern void func_00BA0090(X509_NAME_ENTRY *a);


// src: PES6 src/overlays/https/func_00B9FC88.c func_00B9FC88
X509_NAME *func_006D0620(X509_NAME **a, unsigned char **pp, long length) {
    int set = 0;
    int i;
    int idx = 0;
    unsigned char *orig;
    ASN1_CTX c;
    X509_NAME *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_NAME *)func_00B9FF40()) == ((void *)0)) {
            c.line = 176;
            goto err;
        }
    } else
        ret = *a;

    orig = *pp;
    if (ret->entries->num > 0) {
        while (ret->entries->num > 0)
            func_00BA0090((X509_NAME_ENTRY *)func_00BD9F08(ret->entries));
    }
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!func_00B9F450(&c, &length)) {
        c.line = 187;
        goto err;
    }

    for (;;) {
        if (((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = func_00B9EF68(&c.p, c.slen)))
            break;
        c.q = c.p;
        if (func_00BA0268(&ret->entries, &c.p, c.slen, (char *(*)())func_00B9F880,
                          (void (*)())func_00BA0090, 17, 0x00) == ((void *)0)) {
            c.line = 192;
            goto err;
        }
        c.slen -= c.p - c.q;

        for (; idx < ret->entries->num; idx++) {
            ((X509_NAME_ENTRY *)ret->entries->data[idx])->set = set;
        }

        set++;
    }

    i = (int)(c.p - orig);
    if (!func_00BAA5E0(ret->bytes, i))
        goto err;
    memcpy(ret->bytes->data, orig, i);
    ret->bytes->length = i;
    ret->modified = 0;
    if (!func_00B9F3D0(&c)) {
        c.line = 207;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0))
        *a = ret;
    return ret;

err:
    func_00BB3380(13, 167, c.error, (void *)0, 0);

    func_00B9F740(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret)))
        func_00B9FFD8(ret);
    return (void *)0;
}
