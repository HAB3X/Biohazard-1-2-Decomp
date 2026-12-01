// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0268.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9EF68 ASN1_check_infinite_end
#define func_00B9EFB0 ASN1_get_object
#define func_00B9F740 asn1_add_error
#define func_00BA0268 d2i_ASN1_SET
#define func_00BB3380 ERR_put_error
#define func_00BD9A70 sk_new
#define func_00BD9E98 sk_push
#define func_00BDA010 sk_pop_free
#define func_00BDA038 sk_free

typedef struct stack_st STACK;
extern STACK *func_00BD9A70(int (*cmp)());
extern void func_00BDA038(STACK *);
extern void func_00BDA010(STACK *st, void (*func)());
extern int func_00BD9E98(STACK *st, char *data);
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
extern int func_00B9EFB0(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax);
extern int func_00B9EF68(unsigned char **p, long len);
extern void func_00B9F740(unsigned char *address, int offset);


// src: PES6 src/overlays/https/func_00BA0268.c func_00BA0268
STACK *func_00BA0268(STACK **a, unsigned char **pp, long length, char *(*func)(),
                     void (*free_func)(), int ex_tag, int ex_class) {
    ASN1_CTX c;
    STACK *ret = (void *)0;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = func_00BD9A70((void *)0)) == ((void *)0))
            goto err;
    } else
        ret = *a;
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    c.inf = func_00B9EFB0(&c.p, &c.slen, &c.tag, &c.xclass, c.max - c.p);
    if (c.inf & 0x80)
        goto err;
    if (ex_class != c.xclass) {
        func_00BB3380(13, 132, 100, (void *)0, 0);
        goto err;
    }
    if (ex_tag != c.tag) {
        func_00BB3380(13, 132, 105, (void *)0, 0);
        goto err;
    }
    if ((c.slen + c.p) > c.max) {
        func_00BB3380(13, 132, 125, (void *)0, 0);
        goto err;
    }
    if (c.inf == (0x20 + 1))
        c.slen = length + ((*pp) - c.p);
    c.max = c.p + c.slen;
    while (c.p < c.max) {
        char *s;
        if (((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = func_00B9EF68(&c.p, c.slen)))
            break;
        if ((s = func((void *)0, &c.p, c.slen, c.max - c.p)) == ((void *)0)) {
            func_00BB3380(13, 132, 112, (void *)0, 0);
            func_00B9F740(*pp, (int)(c.q - (*pp)));
            goto err;
        }
        if (!func_00BD9E98(ret, s))
            goto err;
    }

    if (a != ((void *)0))
        *a = ret;
    *pp = c.p;
    return ret;
err:
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        if (free_func != ((void *)0))
            func_00BDA010(ret, free_func);
        else
            func_00BDA038(ret);
    }

    return (void *)0;
}
