// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE278.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BCE278 ssl_bytes_to_cipher_list
#define func_00BD9A70 sk_new
#define func_00BD9E98 sk_push
#define func_00BD9F40 sk_zero
#define func_00BDA038 sk_free

typedef struct stack_st STACK;
extern STACK *func_00BD9A70(int (*cmp)());
extern void func_00BDA038(STACK *);
extern int func_00BD9E98(STACK *st, char *data);
extern void func_00BD9F40(STACK *st);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct ssl_cipher_st SSL_CIPHER;
typedef struct ssl_method_st {
    unsigned char reserved_00[56];
    SSL_CIPHER *(*get_cipher_by_char)();
    int (*put_cipher_by_char)();
    unsigned char reserved_40[24];
} SSL_METHOD;
typedef struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[188];
} SSL;


// src: PES6 src/overlays/https/func_00BCE278.c func_00BCE278
STACK *func_00BCE278(SSL *s, unsigned char *p, int num, STACK **skp) {
    SSL_CIPHER *c;
    STACK *sk;
    int i;
    int n;
    n = s->method->put_cipher_by_char((void *)0, (void *)0);
    if ((num % n) != 0) {
        func_00BB3380(20, 162, 151, (void *)0, 0);
        return (void *)0;
    }
    if ((skp == ((void *)0)) || ((*skp) == ((void *)0)))
        sk = func_00BD9A70((void *)0);
    else {
        sk = *skp;
        func_00BD9F40(sk);
    }
    for (i = 0; i < num; i += n) {
        c = s->method->get_cipher_by_char(p);
        p += n;
        if (c != ((void *)0)) {
            if (!func_00BD9E98(sk, (char *)c)) {
                func_00BB3380(20, 162, 1 | 32, (void *)0, 0);
                goto err;
            }
        }
    }

    if (skp != ((void *)0))
        *skp = sk;
    return sk;
err:
    if ((skp == ((void *)0)) || ((*skp) == ((void *)0)))
        func_00BDA038(sk);

    return (void *)0;
}
