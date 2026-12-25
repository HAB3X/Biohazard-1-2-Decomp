// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB6020.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 1's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   lh_new: an empty hash table of 16 buckets (8 in use), with strcmp and lh_strhash as the defaults.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB6020.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern int strcmp(const char *, const char *);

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

extern unsigned long lh_strhash(char *c);

/* Makes an empty look-up table with the caller's two functions: one that works out a short number from an entry and
   one that compares two entries. Out: the table, or nothing when memory runs out.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by ERR_get_state, OBJ_NAME_init and 2
   more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB6020.c func_00BB6020
LHASH *lh_new(unsigned long (*h)(), int (*c)()) {
    LHASH *ret;
    int i;
    /* Get the table record and room for 16 slots, all empty. */
    if ((ret = (LHASH *)R_malloc(sizeof(LHASH))) == ((void *)0)) {
        goto err0;
    }
    if ((ret->b = (LHASH_NODE **)R_malloc((sizeof(LHASH_NODE *)) * 16)) == ((void *)0)) {
        goto err1;
    }
    for (i = 0; i < 16; i++) {
        ret->b[i] = (void *)0;
    }

    /* With no functions given, entries are taken as text: compared with strcmp and given a short number by
       lh_strhash. */
    ret->comp = (c == ((void *)0)) ? ((int (*)())strcmp) : (c);
    ret->hash = (h == ((void *)0)) ? ((unsigned long (*)())lh_strhash) : (h);
    /* Start with 8 slots in use. The load is counted in 256ths of an entry per slot: the table grows past 2 entries per
       slot (2 * 256) and shrinks below 1 (256). Then clear every count the table keeps about its use. */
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
/* No memory for the slots: free the record and give nothing. */
err1:
    R_free((char *)((char *)ret));

err0:
    return (void *)0;
}
