// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6020.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define func_00BB6818 D_006D5F40
#define func_00BC0A38 func_006E0128
#define func_00BC0A88 func_006E0178

typedef unsigned int size_t;
extern int strcmp(const char *, const char *);
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
typedef struct lhash_node_st LHASH_NODE;
typedef struct lhash_st {
    LHASH_NODE **b;
    int (*comp)();
    unsigned long (*hash)();
    unsigned int num_nodes;
    unsigned int num_alloc_nodes;
    unsigned int p;
    unsigned int pmax;
    unsigned long up_load;
    unsigned long down_load;
    unsigned long num_items;
    unsigned long num_expands;
    unsigned long num_expand_reallocs;
    unsigned long num_contracts;
    unsigned long num_contract_reallocs;
    unsigned long num_hash_calls;
    unsigned long num_comp_calls;
    unsigned long num_insert;
    unsigned long num_replace;
    unsigned long num_delete;
    unsigned long num_no_delete;
    unsigned long num_retrieve;
    unsigned long num_retrieve_miss;
    unsigned long num_hash_comps;
    int error;
} LHASH;
extern unsigned long func_00BB6818(char *c);


// src: PES6 src/overlays/https/func_00BB6020.c func_00BB6020
LHASH *func_006E6010(unsigned long (*h)(), int (*c)()) {
    LHASH *ret;
    int i;
    if ((ret = (LHASH *)func_00BC0A38(sizeof(LHASH))) == ((void *)0))
        goto err0;
    if ((ret->b = (LHASH_NODE **)func_00BC0A38((sizeof(LHASH_NODE *)) * 16)) == ((void *)0))
        goto err1;
    for (i = 0; i < 16; i++)
        ret->b[i] = (void *)0;

    ret->comp = (c == ((void *)0)) ? ((int (*)())strcmp) : (c);
    ret->hash = (h == ((void *)0)) ? ((unsigned long (*)())func_00BB6818) : (h);
    ret->num_nodes = 16 / 2;
    ret->num_alloc_nodes = 16;
    ret->p = 0;
    ret->pmax = 16 / 2;
    ret->up_load = 2 * 256;
    ret->down_load = 256;
    ret->num_items = 0;
    ret->num_expands = 0;
    ret->num_expand_reallocs = 0;
    ret->num_contracts = 0;
    ret->num_contract_reallocs = 0;
    ret->num_hash_calls = 0;
    ret->num_comp_calls = 0;
    ret->num_insert = 0;
    ret->num_replace = 0;
    ret->num_delete = 0;
    ret->num_no_delete = 0;
    ret->num_retrieve = 0;
    ret->num_retrieve_miss = 0;
    ret->num_hash_comps = 0;
    ret->error = 0;
    return ret;
err1:
    func_00BC0A88((char *)((char *)ret));

err0:
    return (void *)0;
}
