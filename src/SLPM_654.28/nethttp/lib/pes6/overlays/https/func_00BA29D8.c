// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA29D8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA29D8 BIO_new
#define func_00BA2A58 BIO_set
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free

typedef unsigned int size_t;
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
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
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
extern int func_00BA2A58(BIO *bio, BIO_METHOD *method);


// src: PES6 src/overlays/https/func_00BA29D8.c func_00BA29D8
BIO *func_00BA29D8(BIO_METHOD *method) {
    BIO *ret = (void *)0;
    ret = (BIO *)func_00BC0A38(sizeof(BIO));
    if (ret == ((void *)0)) {
        func_00BB3380(32, 103, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    if (!func_00BA2A58(ret, method)) {
        func_00BC0A88((char *)ret);
        ret = (void *)0;
    }
    return ret;
}
