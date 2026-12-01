// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7688.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00BB7858 add_cmp
#define D_00BB78D0 add_hash
#define D_00716FC0 added
#define func_00BB6020 lh_new
#define func_00BB7688 init_added

typedef struct lhash_node_st {
    char *data;
    struct lhash_node_st *next;
    unsigned long hash;
} LHASH_NODE;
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
extern LHASH *func_00BB6020(unsigned long (*h)(), int (*c)());
typedef struct asn1_object_st {
    const char *sn;
    const char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;

extern LHASH *D_00716FC0;
extern unsigned long D_00BB78D0(ADDED_OBJ *ca);
extern int D_00BB7858(ADDED_OBJ *ca, ADDED_OBJ *cb);


// src: PES6 src/overlays/https/func_00BB7688.c func_00BB7688
int func_00BB7688(void) {
    if (D_00716FC0 != ((void *)0))
        return 1;
    D_00716FC0 = func_00BB6020(D_00BB78D0, D_00BB7858);
    return D_00716FC0 != ((void *)0);
}
