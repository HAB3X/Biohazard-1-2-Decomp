// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9E58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BA9E58 mem_write
#define func_00BAA5E0 BUF_MEM_grow
#define func_00BB3380 ERR_put_error

typedef unsigned int size_t;
extern void *memcpy(void *, const void *, size_t);
typedef struct buf_mem_st {
    int length;
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;
extern int func_00BAA5E0(BUF_MEM *str, int len);
typedef struct bio_st {
    unsigned char reserved_00[32];
    char *ptr;
    unsigned char reserved_24[36];
} BIO;
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
extern void func_00BA2910(BIO *);


// src: PES6 src/overlays/https/func_00BA9E58.c func_00BA9E58
int func_00BA9E58(BIO *b, char *in, int inl) {
    int ret = -1;
    int blen;
    BUF_MEM *bm;
    bm = (BUF_MEM *)b->ptr;
    if (in == ((void *)0)) {
        func_00BB3380(32, 111, 109, (void *)0, 0);
        goto end;
    }
    func_00BA2910(b);
    blen = bm->length;
    if (func_00BAA5E0(bm, blen + inl) != (blen + inl))
        goto end;
    memcpy(&bm->data[blen], in, inl);
    ret = inl;
end:
    return ret;
}
