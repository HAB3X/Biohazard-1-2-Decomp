// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA22B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA22B0 buffer_ctrl
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BA2D20 BIO_write
#define func_00BA2FA0 BIO_int_ctrl
#define func_00BA2FC0 BIO_ctrl
#define func_00BA3208 BIO_copy_next_retry
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern void *memcpy(void *, const void *, size_t);
typedef struct bio_st {
    unsigned char reserved_00[32];
    char *ptr;
    struct bio_st *next_bio;
    unsigned char reserved_28[32];
} BIO;
typedef struct bio_f_buffer_ctx_struct {
    int ibuf_size;
    int obuf_size;
    char *ibuf;
    int ibuf_len;
    int ibuf_off;
    char *obuf;
    int obuf_len;
    int obuf_off;
} BIO_F_BUFFER_CTX;
extern int func_00BA2D20(BIO *b, char *data, int len);
extern long func_00BA2FC0(BIO *bp, int cmd, long larg, char *parg);
extern long func_00BA2FA0(BIO *bp, int cmd, long larg, int iarg);
extern void func_00BA3208(BIO *b);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
extern void func_00BA2910(BIO *);


// src: PES6 src/overlays/https/func_00BA22B0.c func_00BA22B0
long func_00BA22B0(BIO *b, int cmd, long num, char *ptr) {
    BIO *dbio;
    BIO_F_BUFFER_CTX *ctx;
    long ret = 1;
    char *p1;
    char *p2;
    int r;
    int i;
    int *ip;
    int ibs;
    int obs;
    ctx = (BIO_F_BUFFER_CTX *)b->ptr;
    switch (cmd) {
    case 1:
        ctx->ibuf_off = 0;
        ctx->ibuf_len = 0;
        ctx->obuf_off = 0;
        ctx->obuf_len = 0;
        ret = func_00BA2FC0(b->next_bio, cmd, num, ptr);
        break;

    case 3:
        ret = (long)ctx->obuf_len;
        break;

    case 116:
        ret = 0;
        p1 = ctx->ibuf;
        for (i = ctx->ibuf_off; i < ctx->ibuf_len; i++) {
            if (p1[i] == '\n')
                ret++;
        }

        break;

    case 13:
        ret = (long)ctx->obuf_len;
        if (ret == 0)
            ret = func_00BA2FC0(b->next_bio, cmd, num, ptr);
        break;

    case 10:
        ret = (long)ctx->ibuf_len;
        if (ret == 0)
            ret = func_00BA2FC0(b->next_bio, cmd, num, ptr);
        break;

    case 122:
        if (num > ctx->ibuf_size) {
            p1 = func_00BC0A38((int)num);
            if (p1 == ((void *)0))
                goto malloc_error;
            if (ctx->ibuf != ((void *)0))
                func_00BC0A88((char *)ctx->ibuf);
            ctx->ibuf = p1;
        }
        ctx->ibuf_off = 0;
        ctx->ibuf_len = (int)num;
        memcpy(ctx->ibuf, ptr, (int)num);
        ret = 1;
        break;

    case 117:
        if (ptr != ((void *)0)) {
            ip = (int *)ptr;
            if ((*ip) == 0) {
                ibs = (int)num;
                obs = ctx->obuf_size;
            } else {
                ibs = ctx->ibuf_size;
                obs = (int)num;
            }
        } else {
            ibs = (int)num;
            obs = (int)num;
        }
        p1 = ctx->ibuf;
        p2 = ctx->obuf;
        if ((ibs > 1024) && (ibs != ctx->ibuf_size)) {
            p1 = (char *)func_00BC0A38((int)num);
            if (p1 == ((void *)0))
                goto malloc_error;
        }
        if ((obs > 1024) && (obs != ctx->obuf_size)) {
            p2 = (char *)func_00BC0A38((int)num);
            if (p2 == ((void *)0)) {
                if (p1 != ctx->ibuf)
                    func_00BC0A88((char *)p1);
                goto malloc_error;
            }
        }
        if (ctx->ibuf != p1) {
            func_00BC0A88((char *)ctx->ibuf);
            ctx->ibuf = p1;
            ctx->ibuf_off = 0;
            ctx->ibuf_len = 0;
            ctx->ibuf_size = ibs;
        }
        if (ctx->obuf != p2) {
            func_00BC0A88((char *)ctx->obuf);
            ctx->obuf = p2;
            ctx->obuf_off = 0;
            ctx->obuf_len = 0;
            ctx->obuf_size = obs;
        }
        break;

    case 101:
        func_00BA2910(b);
        ret = func_00BA2FC0(b->next_bio, cmd, num, ptr);
        func_00BA3208(b);
        break;

    case 11:
        if (ctx->obuf_len > 0)
            for (;;) {
                func_00BA2910(b);
                if (ctx->obuf_len > ctx->obuf_off) {
                    r = func_00BA2D20(b->next_bio, &ctx->obuf[ctx->obuf_off],
                                      ctx->obuf_len - ctx->obuf_off);
                    func_00BA3208(b);
                    if (r <= 0)
                        return (long)r;
                    ctx->obuf_off += r;
                } else {
                    ctx->obuf_len = 0;
                    ctx->obuf_off = 0;
                    ret = 1;
                    break;
                }
            }

        ret = func_00BA2FC0(b->next_bio, cmd, num, ptr);
        break;

    case 12:
        dbio = (BIO *)ptr;
        if ((!func_00BA2FA0(dbio, 117, ctx->ibuf_size, 0)) ||
            (!func_00BA2FA0(dbio, 117, ctx->obuf_size, 1)))
            ret = 0;
        break;

    default:
        ret = func_00BA2FC0(b->next_bio, cmd, num, ptr);
        break;
    }

    return ret;
malloc_error:
    func_00BB3380(32, 107, 1 | 32, (void *)0, 0);

    return 0;
}
