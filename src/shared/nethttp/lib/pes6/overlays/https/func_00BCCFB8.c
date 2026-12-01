// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCCFB8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCCED8 ssl3_read
#define func_00BCCFB8 ssl3_peek

typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
typedef struct ssl_st {
    unsigned char reserved_00[84];
    struct ssl3_ctx_st *s3;
    unsigned char reserved_58[112];
} SSL;
typedef struct ssl3_record_st {
    int type;
    unsigned int length;
    unsigned int off;
    unsigned char *data;
    unsigned char *input;
    unsigned char *comp;
} SSL3_RECORD;
typedef struct ssl3_ctx_st {
    unsigned char reserved_00[180];
    SSL3_RECORD rrec;
    unsigned char reserved_cc[660];
} SSL3_CTX;
extern int func_00BCCED8(SSL *s, char *buf, int len);


// src: PES6 src/overlays/https/func_00BCCFB8.c func_00BCCFB8
int func_00BCCFB8(SSL *s, char *buf, int len) {
    SSL3_RECORD *rr;
    int n;
    rr = &s->s3->rrec;
    if ((rr->length == 0) || (rr->type != 23)) {
        n = func_00BCCED8(s, buf, 1);
        if (n <= 0)
            return n;
        rr->length++;
        rr->off--;
    }
    if (((unsigned int)len) > rr->length)
        n = rr->length;
    else
        n = len;
    memcpy(buf, &rr->data[rr->off], (unsigned int)n);
    return n;
}
