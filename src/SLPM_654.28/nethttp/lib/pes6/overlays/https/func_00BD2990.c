// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD2990.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BCACC0 ssl3_get_message
#define func_00BD2990 ssl3_get_server_done
#define func_00BD4858 ssl3_send_alert

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct ssl_st SSL;
extern void func_00BD4858(SSL *s, int level, int desc);
extern long func_00BCACC0(SSL *s, int st1, int stn, int mt, long max, int *ok);


// src: PES6 src/overlays/https/func_00BD2990.c func_00BD2990
int func_00BD2990(SSL *s) {
    int ok;
    int ret = 0;
    long n;
    n = func_00BCACC0(s, 0x160 | 0x1000, 0x161 | 0x1000, 14, 30, &ok);
    if (!ok)
        return (int)n;
    if (n > 0) {
        func_00BD4858(s, 2, 50);
        func_00BB3380(20, 145, 159, (void *)0, 0);
    }
    ret = 1;
    return ret;
}
