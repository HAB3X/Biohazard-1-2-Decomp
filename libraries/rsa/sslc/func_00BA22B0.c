// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA22B0.c */
/* NETHTTP.BIN: library code: buffer_ctrl.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA22B0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   - @bug: a mistake in the original code, kept because the game has it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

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
    int obuf_size;
    char *ibuf;
    int ibuf_len;
    int ibuf_off;
    char *obuf;
    int obuf_len;
    int obuf_off;
} BIO_F_BUFFER_CTX;

extern int BIO_write(BIO *b, char *data, int len);

extern long BIO_ctrl(BIO *bp, int cmd, long larg, char *parg);

extern long BIO_int_ctrl(BIO *bp, int cmd, long larg, int iarg);

extern void BIO_copy_next_retry(BIO *b);

extern void BIO_clear_retry_flags(BIO *);

/* The holding channel's control function (see buffer_free): it takes every request, picked by its command number:
   1 empty both holding areas (and pass the reset on); 3 and 13 how much is waiting to be written; 10 how much is
   waiting to be read; 116 how many whole lines are held for reading; 122 put the given bytes in to be read; 117 set
   the holding areas' sizes; 101 pass a "connect" request on and copy back its "try again" marks; 11 send on all that
   is held (flush); 12 give another holding channel the same sizes. Any other command goes to the channel behind. Out:
   the command's answer.
   @bug: counting the held lines (command 116) looks from the read start (`ibuf_off`) up to place `ibuf_len`, but
   `ibuf_len` is a count, not a place, so it can miss lines or look past the held bytes.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA22B0.c func_00BA22B0
long buffer_ctrl(BIO *b, int cmd, long num, char *ptr) {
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
        ret = BIO_ctrl(b->next_bio, cmd, num, ptr);
        break;

    case 3:
        ret = (long)ctx->obuf_len;
        break;

    case 116:
        ret = 0;
        p1 = ctx->ibuf;
        for (i = ctx->ibuf_off; i < ctx->ibuf_len; i++) {
            if (p1[i] == '\n') {
                ret++;
            }
        }

        break;

    case 13:
        ret = (long)ctx->obuf_len;
        if (ret == 0) {
            ret = BIO_ctrl(b->next_bio, cmd, num, ptr);
        }
        break;

    case 10:
        ret = (long)ctx->ibuf_len;
        if (ret == 0) {
            ret = BIO_ctrl(b->next_bio, cmd, num, ptr);
        }
        break;

    case 122:
        if (num > ctx->ibuf_size) {
            p1 = R_malloc((int)num);
            if (p1 == ((void *)0)) {
                goto malloc_error;
            }
            if (ctx->ibuf != ((void *)0)) {
                R_free((char *)ctx->ibuf);
            }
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
            p1 = (char *)R_malloc((int)num);
            if (p1 == ((void *)0)) {
                goto malloc_error;
            }
        }
        if ((obs > 1024) && (obs != ctx->obuf_size)) {
            p2 = (char *)R_malloc((int)num);
            if (p2 == ((void *)0)) {
                if (p1 != ctx->ibuf) {
                    R_free((char *)p1);
                }
                goto malloc_error;
            }
        }
        if (ctx->ibuf != p1) {
            R_free((char *)ctx->ibuf);
            ctx->ibuf = p1;
            ctx->ibuf_off = 0;
            ctx->ibuf_len = 0;
            ctx->ibuf_size = ibs;
        }
        if (ctx->obuf != p2) {
            R_free((char *)ctx->obuf);
            ctx->obuf = p2;
            ctx->obuf_off = 0;
            ctx->obuf_len = 0;
            ctx->obuf_size = obs;
        }
        break;

    case 101:
        BIO_clear_retry_flags(b);
        ret = BIO_ctrl(b->next_bio, cmd, num, ptr);
        BIO_copy_next_retry(b);
        break;

    case 11:
        if (ctx->obuf_len > 0) {
            for (;;) {
                BIO_clear_retry_flags(b);
                if (ctx->obuf_len > ctx->obuf_off) {
                    r = BIO_write(b->next_bio, &ctx->obuf[ctx->obuf_off], ctx->obuf_len - ctx->obuf_off);
                    BIO_copy_next_retry(b);
                    if (r <= 0) {
                        return (long)r;
                    }
                    ctx->obuf_off += r;
                } else {
                    ctx->obuf_len = 0;
                    ctx->obuf_off = 0;
                    ret = 1;
                    break;
                }
            }
        }

        ret = BIO_ctrl(b->next_bio, cmd, num, ptr);
        break;

    case 12:
        dbio = (BIO *)ptr;
        if ((!BIO_int_ctrl(dbio, 117, ctx->ibuf_size, 0)) || (!BIO_int_ctrl(dbio, 117, ctx->obuf_size, 1))) {
            ret = 0;
        }
        break;

    default:
        ret = BIO_ctrl(b->next_bio, cmd, num, ptr);
        break;
    }

    return ret;
malloc_error:
    ERR_put_error(32, 107, 1 | 32, (void *)0, 0);

    return 0;
}
