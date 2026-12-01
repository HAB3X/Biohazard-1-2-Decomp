// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCEE70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BCEE70 SSL_do_handshake
#define func_00BCF270 SSL_state

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct ssl_st SSL;
typedef struct ssl_method_st {
    unsigned char reserved_00[44];
    int (*ssl_renegotiate_check)(SSL *s);
    unsigned char reserved_30[44];
} SSL_METHOD;
extern struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[20];
    int (*handshake_func)();
    unsigned char reserved_24[204];
};
extern int func_00BCF270(SSL *ssl);


// src: PES6 src/overlays/https/func_00BCEE70.c func_00BCEE70
int func_00BCEE70(SSL *s) {
    int ret = 1;
    if (s->handshake_func == ((void *)0)) {
        func_00BB3380(20, 180, 144, (void *)0, 0);
        return -1;
    }
    s->method->ssl_renegotiate_check(s);
    if ((func_00BCF270(s) & (0x1000 | 0x2000)) || (func_00BCF270(s) & 0x4000)) {
        ret = s->handshake_func(s);
    }
    return ret;
}
