// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA20C8.c */
/* NETHTTP.BIN: library code: buffer_write.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
      src/overlays/https/func_00BA20C8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   - @bug: a mistake in the original code, kept because the game has it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void BIO_clear_retry_flags(struct bio_st *);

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

extern int BIO_write(BIO *b, char *data, int len);

extern void BIO_copy_next_retry(BIO *b);

/* Writes `inl` bytes through a holding channel (see buffer_free): small writes gather in the write holding area; when
   it fills, it is sent on to the channel behind, and big writes go straight there. Out: the bytes taken.
   @bug: the holding area keeps where its unsent bytes start (`obuf_off`) and how far they go (`obuf_len`), but new
   bytes are copied in at `obuf_len` counted from the area's start, so once part has been sent they land on top of
   bytes not yet sent (SSLeay 0.9.1b does the same).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA20C8.c func_00BA20C8
int buffer_write(BIO *b, char *in, int inl) {
    int i;
    int num = 0;
    BIO_F_BUFFER_CTX *ctx;
    if ((in == 0) || (inl <= 0)) {
        return 0;
    }
    ctx = (BIO_F_BUFFER_CTX *)b->ptr;
    if ((ctx == 0) || (b->next_bio == 0)) {
        return 0;
    }
    BIO_clear_retry_flags(b);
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
            i = BIO_write(b->next_bio, &ctx->obuf[ctx->obuf_off], ctx->obuf_len);
            if (i <= 0) {
                BIO_copy_next_retry(b);
                if (i < 0) {
                    return (num > 0) ? (num) : (i);
                }
                if (i == 0) {
                    return num;
                }
            }
            ctx->obuf_off += i;
            ctx->obuf_len -= i;
            if (ctx->obuf_len == 0) {
                break;
            }
        }
    }
    ctx->obuf_off = 0;
    while (inl >= ctx->obuf_size) {
        i = BIO_write(b->next_bio, in, inl);
        if (i <= 0) {
            BIO_copy_next_retry(b);
            if (i < 0) {
                return (num > 0) ? (num) : (i);
            }
            if (i == 0) {
                return num;
            }
        }
        num += i;
        in += i;
        inl -= i;
        if (inl == 0) {
            return num;
        }
    }

    goto start;
}
