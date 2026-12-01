// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF088.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA1E20 BIO_f_buffer
#define func_00BA29D8 BIO_new
#define func_00BA2FA0 BIO_int_ctrl
#define func_00BA2FC0 BIO_ctrl
#define func_00BA30B8 BIO_push
#define func_00BA3138 BIO_pop
#define func_00BB3380 ERR_put_error
#define func_00BCF088 ssl_init_wbio_buffer

typedef struct bio_method_st BIO_METHOD;
typedef struct bio_st BIO;
extern BIO *func_00BA29D8(BIO_METHOD *type);
extern long func_00BA2FC0(BIO *bp, int cmd, long larg, char *parg);
extern long func_00BA2FA0(BIO *bp, int cmd, long larg, int iarg);
extern BIO *func_00BA30B8(BIO *b, BIO *append);
extern BIO *func_00BA3138(BIO *b);
extern BIO_METHOD *func_00BA1E20(void);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct ssl_st SSL;
extern struct ssl_st {
    unsigned char reserved_00[16];
    BIO *wbio;
    BIO *bbio;
    unsigned char reserved_18[216];
};


// src: PES6 src/overlays/https/func_00BCF088.c func_00BCF088
int func_00BCF088(SSL *s, int push) {
    BIO *bbio;
    if (s->bbio == 0) {
        bbio = func_00BA29D8(func_00BA1E20());
        if (bbio == 0)
            return 0;
        s->bbio = bbio;
    } else {
        bbio = s->bbio;
        if (s->bbio == s->wbio)
            s->wbio = func_00BA3138(s->wbio);
    }
    (int)func_00BA2FC0(bbio, 1, 0, 0);
    if ((!func_00BA2FA0(bbio, 117, 2048, 1)) && (!func_00BA2FA0(bbio, 117, 1, 0))) {
        func_00BB3380(20, 184, 2055, 0, 0);
        return 0;
    }
    if (push) {
        if (s->wbio != bbio)
            s->wbio = func_00BA30B8(bbio, s->wbio);
    } else {
        if (s->wbio == bbio)
            s->wbio = func_00BA3138(bbio);
    }
    return 1;
}
