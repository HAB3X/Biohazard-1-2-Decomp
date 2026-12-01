// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDD40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BCDD40 SSL_write

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct ssl_method_st {
    unsigned char reserved_00[32];
    int (*ssl_write)();
    unsigned char reserved_24[52];
} SSL_METHOD;
typedef struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[12];
    int rwstate;
    unsigned char reserved_1c[16];
    int shutdown;
    unsigned char reserved_30[152];
} SSL;


// src: PES6 src/overlays/https/func_00BCDD40.c func_00BCDD40
int func_00BCDD40(SSL *s, char *buf, int num) {
    if (s->shutdown & 1) {
        s->rwstate = 1;
        func_00BB3380(20, 209, 207, (void *)0, 0);
        return -1;
    }
    return s->method->ssl_write(s, buf, num);
}
