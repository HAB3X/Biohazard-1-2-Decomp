// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7F18.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001C1AE8 __errno
#define func_00BB3380 ERR_put_error
#define func_00BC7F18 ssl23_read
#define func_00BCDD00 SSL_read
#define func_00BCEF38 ssl_undefined_function
#define func_00BCF270 SSL_state

extern int *func_001C1AE8(void);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct ssl_st SSL;
extern struct ssl_st {
    unsigned char reserved_00[28];
    int in_handshake;
    int (*handshake_func)();
    unsigned char reserved_24[204];
};
extern int func_00BCDD00(SSL *ssl, char *buf, int num);
extern int func_00BCF270(SSL *ssl);
extern int func_00BCEF38(SSL *s);


// src: PES6 src/overlays/https/func_00BC7F18.c func_00BC7F18
int func_00BC7F18(SSL *s, char *buf, int len) {
    int n;
    *func_001C1AE8() = 0;
    if ((func_00BCF270(s) & (0x1000 | 0x2000)) && (!s->in_handshake)) {
        if (!s->handshake_func) {
            func_00BB3380(20, 120, 1101, 0, 0);
            return -1;
        }
        n = s->handshake_func(s);
        if (n < 0)
            return n;
        if (n == 0) {
            func_00BB3380(20, 120, 229, 0, 0);
            return -1;
        }
        return func_00BCDD00(s, buf, len);
    } else {
        func_00BCEF38(s);
        return -1;
    }
}
