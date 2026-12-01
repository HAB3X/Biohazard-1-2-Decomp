// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA3E40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA3248 BN_add
#define func_00BA3648 BN_sub
#define func_00BA3780 BN_div
#define func_00BA3E08 BN_mod
#define func_00BA3E40 BN_mod_inverse
#define func_00BA4338 BN_free
#define func_00BA4490 BN_new
#define func_00BA46D0 BN_copy
#define func_00BA4808 BN_set_word
#define func_00BA56E8 BN_mul

typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;
typedef struct bignum_ctx {
    int tos;
    BIGNUM bn[12 + 1];
    unsigned char reserved_108[4];
} BN_CTX;
extern BIGNUM *func_00BA4490(void);
extern BIGNUM *func_00BA46D0(BIGNUM *a, BIGNUM *b);
extern int func_00BA3648(BIGNUM *r, BIGNUM *a, BIGNUM *b);
extern int func_00BA3248(BIGNUM *r, BIGNUM *a, BIGNUM *b);
extern int func_00BA3E08(BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx);
extern int func_00BA3780(BIGNUM *dv, BIGNUM *rem, BIGNUM *m, BIGNUM *d, BN_CTX *ctx);
extern int func_00BA56E8(BIGNUM *r, BIGNUM *a, BIGNUM *b, BN_CTX *ctx);
extern int func_00BA4808(BIGNUM *a, unsigned long w);
extern void func_00BA4338(BIGNUM *a);


// src: PES6 src/overlays/https/func_00BA3E40.c func_00BA3E40
BIGNUM *func_00BA3E40(BIGNUM *in, BIGNUM *a, BIGNUM *n, BN_CTX *ctx) {
    BIGNUM *A;
    BIGNUM *B;
    BIGNUM *X;
    BIGNUM *Y;
    BIGNUM *M;
    BIGNUM *D;
    BIGNUM *R;
    BIGNUM *T;
    BIGNUM *ret = 0;
    int sign;

    A = &ctx->bn[ctx->tos];
    B = &ctx->bn[ctx->tos + 1];
    X = &ctx->bn[ctx->tos + 2];
    D = &ctx->bn[ctx->tos + 3];
    M = &ctx->bn[ctx->tos + 4];
    Y = &ctx->bn[ctx->tos + 5];
    ctx->tos += 6;
    if (in == 0)
        R = func_00BA4490();
    else
        R = in;
    if (R == 0)
        goto err;
    func_00BA4808(X, 0);
    func_00BA4808(Y, 1);
    if (func_00BA46D0(A, a) == 0)
        goto err;
    if (func_00BA46D0(B, n) == 0)
        goto err;
    sign = 1;
    while (!((B->top == 0) || ((B->top == 1) && (B->d[0] == ((unsigned long)0))))) {
        if (!func_00BA3780(D, M, A, B, ctx))
            goto err;
        T = A;
        A = B;
        B = M;
        if (!func_00BA56E8(T, D, X, ctx))
            goto err;
        if (!func_00BA3248(T, T, Y))
            goto err;
        M = Y;
        Y = X;
        X = T;
        sign = -sign;
    }

    if (sign < 0) {
        if (!func_00BA3648(Y, n, Y))
            goto err;
    }
    if ((A->top == 1) && (A->d[0] == ((unsigned long)1))) {
        if (!func_00BA3E08(R, Y, n, ctx))
            goto err;
    } else {
        goto err;
    }
    ret = R;
err:
    if ((ret == 0) && (in == 0))
        func_00BA4338(R);

    ctx->tos -= 6;
    return ret;
}
