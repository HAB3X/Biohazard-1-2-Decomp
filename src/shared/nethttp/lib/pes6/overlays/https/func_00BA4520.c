// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA4520.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA4520 BN_CTX_init

typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
typedef struct bignum_st {
    unsigned long *d;
    int top;
    int max;
    int neg;
    int flags;
} BIGNUM;
typedef struct bignum_ctx {
    int tos;
    unsigned char reserved_0004[260];
    int flags;
    unsigned char reserved_010c[4];
} BN_CTX;


// src: PES6 src/overlays/https/func_00BA4520.c func_00BA4520
void func_00BA4520(BN_CTX *ctx) {
    memset(ctx, 0, sizeof(BN_CTX));
    ctx->tos = 0;
    ctx->flags = 0;
}
