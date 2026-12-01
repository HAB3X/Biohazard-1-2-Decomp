// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA2D20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2D20 BIO_write
#define func_00BA2FC0 BIO_ctrl
#define func_00BB3380 ERR_put_error

typedef struct bio_method_st {
    unsigned char reserved_00[8];
    int (*bwrite)();
    unsigned char reserved_0c[24];
} BIO_METHOD;
typedef struct bio_st {
    BIO_METHOD *method;
    long (*callback)(struct bio_st *, int, char *, int, long, long);
    unsigned char reserved_08[4];
    int init;
    unsigned char reserved_10[4];
    int flags;
    unsigned char reserved_18[20];
    int references;
    unsigned char reserved_30[8];
    unsigned long num_write;
    unsigned char reserved_40[8];
} BIO;
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
extern long func_00BA2FC0(BIO *, int, long, void *);


// src: PES6 src/overlays/https/func_00BA2D20.c func_00BA2D20
int func_00BA2D20(BIO *b, char *in, int inl) {
    int i;
    long (*cb)();
    if (b == ((void *)0))
        return 0;
    cb = b->callback;
    if ((b->method == ((void *)0)) || (b->method->bwrite == ((void *)0))) {
        func_00BB3380(32, 106, 111, (void *)0, 0);
        return -2;
    }
    if ((cb != ((void *)0)) && ((i = (int)cb(b, 0x03, in, inl, 0L, 1L)) <= 0))
        return i;
    if (!b->init) {
        func_00BB3380(32, 106, 110, (void *)0, 0);
        return -2;
    }
    i = b->method->bwrite(b, in, inl);
    if (i > 0)
        b->num_write += (unsigned long)i;
    if (b->flags & 0x10) {
        if ((i = func_00BA2FC0(b, 11, 0, 0)) <= 0)
            return i;
    }
    if (b->references <= 0) {
        func_00BB3380(32, 106, 42, 0, 0);
        return 0;
    }
    if (cb != ((void *)0))
        i = (int)cb(b, 0x03 | 0x80, in, inl, 0L, (long)i);
    return i;
}
