// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9A70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#define func_00BD9A70 sk_new

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;


// src: PES6 src/overlays/https/func_00BD9A70.c func_00BD9A70
STACK *func_00BD9A70(int (*c)()) {
    STACK *ret;
    int i;
    if ((ret = (STACK *)func_00BC0A38(sizeof(STACK))) == ((void *)0))
        goto err0;
    if ((ret->data = (char **)func_00BC0A38((sizeof(char *)) * 40)) == ((void *)0))
        goto err1;
    for (i = 0; i < 40; i++)
        ret->data[i] = (void *)0;

    ret->comp = c;
    ret->num_alloc = 40;
    ret->num = 0;
    ret->sorted = 0;
    return ret;
err1:
    func_00BC0A88((char *)((char *)ret));

err0:
    return (void *)0;
}
