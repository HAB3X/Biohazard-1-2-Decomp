// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA20C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA20C8 buffer_write
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BA2D20 BIO_write
#define func_00BA3208 BIO_copy_next_retry

extern void func_00BA2910(struct bio_st *);
typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
typedef struct bio_st {
    unsigned char reserved_00[32];
    char *ptr;
    struct bio_st *next_bio;
    unsigned char reserved_28[32];
} BIO;
typedef struct bio_f_buffer_ctx_struct {
    unsigned char reserved_00[4];
    int obuf_size;
    unsigned char reserved_08[12];
    char *obuf;
    int obuf_len;
    int obuf_off;
} BIO_F_BUFFER_CTX;
extern int func_00BA2D20(BIO *b, char *data, int len);
extern void func_00BA3208(BIO *b);


// src: PES6 src/overlays/https/func_00BA20C8.c func_00BA20C8
int func_00BA20C8(BIO *b, char *in, int inl) {
    int i;
    int num = 0;
    BIO_F_BUFFER_CTX *ctx;
    if ((in == 0) || (inl <= 0))
        return 0;
    ctx = (BIO_F_BUFFER_CTX *)b->ptr;
    if ((ctx == 0) || (b->next_bio == 0))
        return 0;
    func_00BA2910(b);
start:
    i = ctx->obuf_size - (ctx->obuf_len + ctx->obuf_off);

    if (i >= inl) {
        memcpy(&ctx->obuf[ctx->obuf_len], in, inl);
        ctx->obuf_len += inl;
        return num + inl;
    }
    if (ctx->obuf_len != 0) {
        if (i > 0) {
            memcpy(&ctx->obuf[ctx->obuf_len], in, i);
            in += i;
            inl -= i;
            num += i;
            ctx->obuf_len += i;
        }
        for (;;) {
            i = func_00BA2D20(b->next_bio, &ctx->obuf[ctx->obuf_off], ctx->obuf_len);
            if (i <= 0) {
                func_00BA3208(b);
                if (i < 0)
                    return (num > 0) ? (num) : (i);
                if (i == 0)
                    return num;
            }
            ctx->obuf_off += i;
            ctx->obuf_len -= i;
            if (ctx->obuf_len == 0)
                break;
        }
    }
    ctx->obuf_off = 0;
    while (inl >= ctx->obuf_size) {
        i = func_00BA2D20(b->next_bio, in, inl);
        if (i <= 0) {
            func_00BA3208(b);
            if (i < 0)
                return (num > 0) ? (num) : (i);
            if (i == 0)
                return num;
        }
        num += i;
        in += i;
        inl -= i;
        if (inl == 0)
            return num;
    }

    goto start;
}
