// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE960.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BD9A70 sk_new
#define func_00BD9B10 sk_insert
#define func_00BDA038 sk_free
#define func_00BDDDF8 X509_EXTENSION_dup
#define func_00BDE960 X509v3_add_ext
#define func_00BE20F0 X509_EXTENSION_free

typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;
extern STACK *func_00BD9A70(int (*cmp)());
extern void func_00BDA038(STACK *);
extern int func_00BD9B10(STACK *sk, char *data, int where);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;
extern X509_EXTENSION *func_00BDDDF8(X509_EXTENSION *ex);
extern void func_00BE20F0(X509_EXTENSION *a);


// src: PES6 src/overlays/https/func_00BDE960.c func_00BDE960
STACK *func_00BDE960(STACK **x, X509_EXTENSION *ex, int loc) {
    X509_EXTENSION *new_ex = (void *)0;
    int n;
    STACK *sk = (void *)0;
    if ((x != ((void *)0)) && ((*x) == ((void *)0))) {
        if ((sk = func_00BD9A70((void *)0)) == ((void *)0))
            goto err;
    } else
        sk = *x;
    n = sk->num;
    if (loc > n)
        loc = n;
    else if (loc < 0)
        loc = n;
    if ((new_ex = func_00BDDDF8(ex)) == ((void *)0))
        goto err2;
    if (!func_00BD9B10(sk, (char *)new_ex, loc))
        goto err;
    if ((x != ((void *)0)) && ((*x) == ((void *)0)))
        *x = sk;
    return sk;
err:
    func_00BB3380(11, 217, 1 | 32, (void *)0, 0);

err2:
    if (new_ex != ((void *)0))
        func_00BE20F0(new_ex);

    if (sk != ((void *)0))
        func_00BDA038(sk);
    return (void *)0;
}
