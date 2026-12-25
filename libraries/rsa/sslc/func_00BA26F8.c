// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA26F8.c */
/* NETHTTP.BIN: library code: buffer_gets.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
      src/overlays/https/func_00BA26F8.c.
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

/* Reads one line through a holding channel (see buffer_free) into `buf`, room for `size` characters with the end
   mark. Out: its length; the channel behind's answer when nothing was read.
   @bug: the room left (`size`) is lowered by the bytes just copied before it is compared with that same count, so
   the line can be ended early, wherever the two happen to be equal.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA26F8.c func_00BA26F8
int buffer_gets(BIO *b, char *buf, int size) {
    BIO_F_BUFFER_CTX *ctx;
    int num = 0;
    int i;
    int flag;
    char *p;
    ctx = (BIO_F_BUFFER_CTX *)b->ptr;
    size--;
    BIO_clear_retry_flags(b);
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
            ctx->ibuf_len = i;
            ctx->ibuf_off = 0;
        }
    }
}
