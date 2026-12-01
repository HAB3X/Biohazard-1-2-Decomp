// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FF40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9FF40 X509_NAME_new
#define func_00BAA530 BUF_MEM_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BD9A70 sk_new

typedef unsigned int size_t;
extern void *func_00BC0A38(size_t __size);
typedef struct buf_mem_st BUF_MEM;
extern BUF_MEM *func_00BAA530(void);
extern void func_00BB3380(int lib, int func, int reason, const char *file, int line);
typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;
typedef struct X509_name_entry_st X509_NAME_ENTRY;
typedef struct stack_st_X509_NAME_ENTRY STACK_X509_NAME_ENTRY;
typedef struct X509_name_st {
    int reserved00;
    STACK_X509_NAME_ENTRY *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;
extern STACK_X509_NAME_ENTRY *func_00BD9A70(int (*cmp)(X509_NAME_ENTRY **, X509_NAME_ENTRY **));


// src: PES6 src/overlays/https/func_00B9FF40.c func_00B9FF40
X509_NAME *func_00B9FF40(void) {
    X509_NAME *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_NAME *)func_00BC0A38(sizeof(X509_NAME))) == ((void *)0)) {
        c.line = 219;
        goto err2;
    }

    ret->reserved00 = 0;
    if ((ret->entries = func_00BD9A70((void *)0)) == ((void *)0)) {
        c.line = 222;
        goto err2;
    }
    if ((ret->bytes = func_00BAA530()) == ((void *)0))
        return (void *)0;
    ret->modified = 1;
    return ret;
err2:
    func_00BB3380(13, 212, 1 | 32, (void *)0, 0);

    return (void *)0;
}
