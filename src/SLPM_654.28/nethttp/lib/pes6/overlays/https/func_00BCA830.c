// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA830.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCA830 ssl3_send_change_cipher_spec
#define func_00BD4A88 ssl3_do_write

typedef struct buf_mem_st {
    unsigned char reserved_00[4];
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;
typedef struct ssl_st {
    unsigned char reserved_00[48];
    int state;
    unsigned char reserved_34[8];
    BUF_MEM *init_buf;
    int init_num;
    int init_off;
    unsigned char reserved_48[128];
} SSL;
extern int func_00BD4A88(SSL *s, int type);


// src: PES6 src/overlays/https/func_00BCA830.c func_00BCA830
int func_00BCA830(SSL *s, int a, int b) {
    unsigned char *p;
    if (s->state == a) {
        p = (unsigned char *)s->init_buf->data;
        *p = 1;
        s->init_num = 1;
        s->init_off = 0;
        s->state = b;
    }
    return func_00BD4A88(s, 20);
}
