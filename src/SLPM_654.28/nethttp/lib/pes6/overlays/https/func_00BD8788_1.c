// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8788.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C40488 D_00719ABC
#define D_00C4048C D_00719AB8
#define func_00BB4C78 CRYPTO_get_ex_new_index
#define func_00BD8788 X509_STORE_CTX_get_ex_new_index

typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;
extern int func_00BB4C78(int idx, STACK **sk, long argl, char *argp, int (*new_func)(),
                         int (*dup_func)(), void (*free_func)());

extern int D_00C40488;

extern STACK *D_00C4048C;


// src: PES6 src/overlays/https/func_00BD8788.c func_00BD8788
int func_00BD8788(long argl, char *argp, int (*new_func)(), int (*dup_func)(),
                  void (*free_func)()) {
    D_00C40488++;
    return func_00BB4C78(D_00C40488 - 1, &D_00C4048C, argl, argp, new_func, dup_func, free_func);
}
