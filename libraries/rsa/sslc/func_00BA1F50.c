// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA1F50.c */
/* NETHTTP.BIN: library code: buffer_read.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1F50.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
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
    int ibuf_size;
    unsigned char reserved_04[4];
    char *ibuf;
    int ibuf_len;
    int ibuf_off;
    unsigned char reserved_14[12];
} BIO_F_BUFFER_CTX;

extern int BIO_read(BIO *b, char *data, int len);

extern void BIO_copy_next_retry(BIO *b);

/* Reads `outl` bytes through a holding channel (see buffer_free): hands out what is held first; then a request
   bigger than the holding area goes straight to the channel behind it in the chain, and a smaller one refills the
   holding area. Out: the bytes read, or the channel behind's answer when nothing was read.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA1F50.c func_00BA1F50
int buffer_read(BIO *b, char *out, int outl) {
    int i;
    int num = 0;
    BIO_F_BUFFER_CTX *ctx;
    if (out == 0) {
        return 0;
    }
    ctx = (BIO_F_BUFFER_CTX *)b->ptr;
    if ((ctx == 0) || (b->next_bio == 0)) {
        return 0;
    }
    num = 0;
    BIO_clear_retry_flags(b);
start:
    i = ctx->ibuf_len;

    if (i != 0) {
        if (i > outl) {
            i = outl;
        }
        memcpy(out, &ctx->ibuf[ctx->ibuf_off], i);
        ctx->ibuf_off += i;
        ctx->ibuf_len -= i;
        num += i;
        if (outl == i) {
            return num;
        }
        outl -= i;
        out += i;
    }
    if (outl > ctx->ibuf_size) {
        for (;;) {
            i = BIO_read(b->next_bio, out, outl);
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
            if (outl == i) {
                return num;
            }
            out += i;
            outl -= i;
        }
    }
    i = BIO_read(b->next_bio, ctx->ibuf, ctx->ibuf_size);
    if (i <= 0) {
        BIO_copy_next_retry(b);
        if (i < 0) {
            return (num > 0) ? (num) : (i);
        }
        if (i == 0) {
            return num;
        }
    }
    ctx->ibuf_off = 0;
    ctx->ibuf_len = i;
    goto start;
}
