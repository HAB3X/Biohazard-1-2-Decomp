// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA5E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA5E0 BUF_MEM_grow
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A60 R_realloc

typedef unsigned int size_t;
extern void *func_00BC0A38(size_t __size);
extern void *func_00BC0A60(void *__r, size_t __size, size_t oldSize);
extern void *memset(void *, int, size_t);
typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);


// src: PES6 src/overlays/https/func_00BAA5E0.c func_00BAA5E0
int func_00BAA5E0(BUF_MEM *str, int len) {
    char *ret;
    unsigned int n;
    if (str->length >= len) {
        str->length = len;
        return len;
    }
    if (str->max >= len) {
        memset(&str->data[str->length], 0, len - str->length);
        str->length = len;
        return len;
    }
    n = len + 16;
    if (str->data == ((void *)0))
        ret = (char *)func_00BC0A38(n);
    else
        ret = (char *)func_00BC0A60(str->data, n, str->max);
    if (ret == ((void *)0)) {
        func_00BB3380(7, 100, 1 | 32, (void *)0, 0);
        len = 0;
    } else {
        str->data = ret;
        str->length = len;
        str->max = n;
    }
    return len;
}
