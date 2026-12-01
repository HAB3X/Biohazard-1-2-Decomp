// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA658.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCA658 ssl3_send_finished
#define func_00BD4A88 ssl3_do_write

typedef struct SSL SSL;
typedef struct {
    unsigned char reserved00[0xf8];
    void *finish_dgst1, *finish_dgst2;
} SSL3_STATE;
typedef struct {
    char reserved00[0x14];
    int (*final_finish_mac)(SSL *, void *, void *, unsigned char *, int, unsigned char *);
} SSL3_ENC_METHOD;
typedef struct {
    char reserved00[0x54];
    SSL3_ENC_METHOD *ssl3_enc;
} SSL_METHOD;
typedef struct {
    int length;
    char *data;
} BUF_MEM;
extern struct SSL {
    char reserved00[8];
    SSL_METHOD *method;
    char reserved0c[0x24];
    int state;
    char reserved34[8];
    BUF_MEM *init_buf;
    int init_num, init_off;
    char reserved48[0xc];
    SSL3_STATE *s3;
};
extern int func_00BD4A88(SSL *, int);

// src: PES6 src/overlays/https/func_00BCA658.c func_00BCA658
int func_00BCA658(SSL *s, int a, int b, unsigned char *sender, int slen) {
    unsigned char *p;
    unsigned char *d;
    int i;
    unsigned long l;
    if (s->state == a) {
        d = (unsigned char *)s->init_buf->data;
        p = &d[4];
        i = s->method->ssl3_enc->final_finish_mac(s, s->s3->finish_dgst1, s->s3->finish_dgst2,
                                                  sender, slen, p);
        if (!i)
            return -1;
        p += i;
        l = i;
        *(d++) = 20;
        (d[0] = (unsigned char)((l >> 16) & 0xff), d[1] = (unsigned char)((l >> 8) & 0xff),
         d[2] = (unsigned char)(l & 0xff)),
            d += 3;
        s->init_num = ((int)l) + 4;
        s->init_off = 0;
        s->state = b;
    }
    return func_00BD4A88(s, 22);
}
