// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA588.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAA588 BUF_MEM_free
#define func_00BC0A88 R_free

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *memset(void *, int, size_t);
typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;


// src: PES6 src/overlays/https/func_00BAA588.c func_00BAA588
void func_00BAA588(BUF_MEM *a) {
    if (a == 0)
        return;
    if (a->data != 0) {
        memset(a->data, 0, (unsigned int)a->max);
        func_00BC0A88(a->data);
    }
    func_00BC0A88(a);
}
