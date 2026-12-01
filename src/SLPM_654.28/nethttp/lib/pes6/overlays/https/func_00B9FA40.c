// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FA40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9FA40 i2d_X509_NAME
#define func_00B9FAC8 i2d_X509_NAME_entries

typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;
typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;
typedef struct X509_name_st {
    unsigned char reserved_0000[8];
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;
extern int func_00B9FAC8(X509_NAME *a);


// src: PES6 src/overlays/https/func_00B9FA40.c func_00B9FA40
int func_00B9FA40(X509_NAME *a, unsigned char **pp) {
    int ret;
    if (a == ((void *)0))
        return 0;
    if (a->modified) {
        ret = func_00B9FAC8(a);
        if (ret < 0)
            return ret;
    }
    ret = a->bytes->length;
    if (pp != ((void *)0)) {
        memcpy(*pp, a->bytes->data, ret);
        *pp += ret;
    }
    return ret;
}
