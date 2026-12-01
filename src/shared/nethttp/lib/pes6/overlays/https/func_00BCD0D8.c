// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD0D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCD0D8 ssl3_renegotiate_check
#define func_00BCF270 SSL_state

typedef struct {
    char reserved00[0x8c];
    int readLeft;
    char reserved90[0x14];
    int writeLeft;
    char reserveda8[0x6c];
    int renegotiate, total_renegotiations, num_renegotiations;
} SSL3_STATE;
typedef struct {
    char reserved00[0x30];
    int state;
    char reserved34[0x20];
    SSL3_STATE *s3;
} SSL;
extern int func_00BCF270(SSL *);

// src: PES6 src/overlays/https/func_00BCD0D8.c func_00BCD0D8
int func_00BCD0D8(SSL *s) {
    int ret = 0;
    if (s->s3->renegotiate) {
        if (((s->s3->readLeft == 0) && (s->s3->writeLeft == 0)) &&
            (!(func_00BCF270(s) & (0x1000 | 0x2000)))) {
            s->state = 0x04 | (0x1000 | 0x2000);
            s->s3->renegotiate = 0;
            s->s3->num_renegotiations++;
            s->s3->total_renegotiations++;
            ret = 1;
        }
    }
    return ret;
}
