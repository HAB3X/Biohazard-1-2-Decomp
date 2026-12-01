// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA530.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA530 BUF_MEM_new
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc

typedef unsigned int size_t;
extern void *func_00BC0A38(size_t __size);
typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);


// src: PES6 src/overlays/https/func_00BAA530.c func_00BAA530
BUF_MEM *func_00BAA530() {
    BUF_MEM *ret;
    ret = (BUF_MEM *)func_00BC0A38(sizeof(BUF_MEM));
    if (ret == ((void *)0)) {
        func_00BB3380(7, 101, 1 | 32, (void *)0, 0);
        return (void *)0;
    }
    ret->length = 0;
    ret->max = 0;
    ret->data = (void *)0;
    return ret;
}
