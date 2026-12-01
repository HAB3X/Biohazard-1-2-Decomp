// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA44D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA44D8 BN_CTX_new
#define func_00BA4520 BN_CTX_init
#define func_00BC0A38 R_malloc

typedef struct {
    int tos;
    unsigned char bignums[260];
    int flags;
    unsigned char reserved10c[4];
} BN_CTX;
extern void *func_00BC0A38(unsigned int);
extern void func_00BA4520(BN_CTX *);

// src: PES6 src/overlays/https/func_00BA44D8.c func_00BA44D8
BN_CTX *func_00BA44D8(void) {
    BN_CTX *ctx = (BN_CTX *)func_00BC0A38(sizeof(BN_CTX));
    if (!ctx)
        return (void *)0;
    func_00BA4520(ctx);
    ctx->flags = 1;
    return ctx;
}
