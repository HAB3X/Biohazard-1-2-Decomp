// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCCED8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001C1AE8 __errno
#define func_00BB3560 ERR_get_error
#define func_00BCCED8 ssl3_read
#define func_00BCD0D8 ssl3_renegotiate_check
#define func_00BD3F80 ssl3_read_bytes

extern int *func_001C1AE8(void);
extern unsigned long func_00BB3560(void);
typedef struct ssl_st {
    unsigned char reserved_00[28];
    int in_handshake;
    unsigned char reserved_20[52];
    struct ssl3_ctx_st *s3;
    unsigned char reserved_58[112];
} SSL;
typedef struct ssl3_ctx_st {
    unsigned char reserved_00[276];
    int renegotiate;
    unsigned char reserved_118[8];
    int in_read_app_data;
    unsigned char reserved_124[572];
} SSL3_CTX;
extern int func_00BD3F80(SSL *s, int type, char *buf, int len);
extern int func_00BCD0D8(SSL *s);


// src: PES6 src/overlays/https/func_00BCCED8.c func_00BCCED8
int func_00BCCED8(SSL *s, char *buf, int len) {
    int ret;
    *func_001C1AE8() = 0;
    if (s->s3->renegotiate)
        func_00BCD0D8(s);
    s->s3->in_read_app_data = 1;
    ret = func_00BD3F80(s, 23, buf, len);
    if ((ret == (-1)) && (s->s3->in_read_app_data == 0)) {
        func_00BB3560();
        s->s3->in_read_app_data = 0;
        s->in_handshake++;
        ret = func_00BD3F80(s, 23, buf, len);
        s->in_handshake--;
    } else
        s->s3->in_read_app_data = 0;
    return ret;
}
