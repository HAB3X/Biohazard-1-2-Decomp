// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2E98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2E98 BIO_gets
#define func_00BB3380 ERR_put_error

typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;
typedef struct crypto_ex_data_st {
    STACK *sk;
    int dummy;
} CRYPTO_EX_DATA;
typedef struct bio_method_st {
    int type;
    char *name;
    int (*bwrite)();
    int (*bread)();
    int (*bputs)();
    int (*bgets)();
    long (*ctrl)();
    int (*create)();
    int (*destroy)();
} BIO_METHOD;
typedef struct bio_st {
    BIO_METHOD *method;
    long (*callback)(struct bio_st *, int, char *, int, long, long);
    char *cb_arg;
    int init;
    int shutdown;
    int flags;
    int retry_reason;
    int num;
    char *ptr;
    struct bio_st *next_bio;
    struct bio_st *prev_bio;
    int references;
    unsigned long num_read;
    unsigned long num_write;
    CRYPTO_EX_DATA ex_data;
} BIO;
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);


// src: PES6 src/overlays/https/func_00BA2E98.c func_00BA2E98
int func_00BA2E98(BIO *b, char *in, int inl) {
    int i;
    long (*cb)();
    if (((b == ((void *)0)) || (b->method == ((void *)0))) || (b->method->bgets == ((void *)0))) {
        func_00BB3380(32, 102, 111, (void *)0, 0);
        return -2;
    }
    cb = b->callback;
    if ((cb != ((void *)0)) && ((i = (int)cb(b, 0x05, in, inl, 0L, 1L)) <= 0))
        return i;
    if (!b->init) {
        func_00BB3380(32, 102, 110, (void *)0, 0);
        return -2;
    }
    i = b->method->bgets(b, in, inl);
    if (cb != ((void *)0))
        i = (int)cb(b, 0x05 | 0x80, in, inl, 0L, (long)i);
    return i;
}
