// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA26F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA26F8 buffer_gets
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BA2C00 BIO_read
#define func_00BA3208 BIO_copy_next_retry

extern void func_00BA2910(struct bio_st *);
typedef struct bio_st {
    unsigned char reserved_00[32];
    char *ptr;
    struct bio_st *next_bio;
    unsigned char reserved_28[32];
} BIO;
typedef struct bio_f_buffer_ctx_struct {
    int ibuf_size;
    unsigned char reserved_04[4];
    char *ibuf;
    int ibuf_len;
    int ibuf_off;
    unsigned char reserved_14[12];
} BIO_F_BUFFER_CTX;
extern int func_00BA2C00(BIO *b, char *data, int len);
extern void func_00BA3208(BIO *b);


// src: PES6 src/overlays/https/func_00BA26F8.c func_00BA26F8
int func_00BA26F8(BIO *b, char *buf, int size) {
    BIO_F_BUFFER_CTX *ctx;
    int num = 0;
    int i;
    int flag;
    char *p;
    ctx = (BIO_F_BUFFER_CTX *)b->ptr;
    size--;
    func_00BA2910(b);
    for (;;) {
        if (ctx->ibuf_len > 0) {
            p = &ctx->ibuf[ctx->ibuf_off];
            flag = 0;
            for (i = 0; (i < ctx->ibuf_len) && (i < size); i++) {
                *(buf++) = p[i];
                if (p[i] == '\n') {
                    flag = 1;
                    i++;
                    break;
                }
            }

            num += i;
            size -= i;
            ctx->ibuf_len -= i;
            ctx->ibuf_off += i;
            if (flag || (i == size)) {
                *buf = '\0';
                return num;
            }
        } else {
            i = func_00BA2C00(b->next_bio, ctx->ibuf, ctx->ibuf_size);
            if (i <= 0) {
                func_00BA3208(b);
                if (i < 0)
                    return (num > 0) ? (num) : (i);
                if (i == 0)
                    return num;
            }
            ctx->ibuf_len = i;
            ctx->ibuf_off = 0;
        }
    }
}
