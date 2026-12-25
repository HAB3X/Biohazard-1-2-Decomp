// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB65E8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   contract: the hash table's shrink step: merges the last bucket back into its split partner, halving the array when
   a round ends.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB65E8.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef unsigned int size_t;

extern void *R_realloc(void *__r, size_t __size, size_t oldBytes);

typedef struct lhash_node_st {
    unsigned char reserved_00[4];
    struct lhash_node_st *next;
    unsigned char reserved_08[8];
} LHASH_NODE;

typedef struct lhash_st {
    LHASH_NODE **b;
    unsigned char reserved_04[8];
    unsigned int num_nodes;
    unsigned int num_alloc_nodes;
    unsigned int p;
    unsigned int pmax;
    unsigned char reserved_1c[44];
    unsigned long num_contracts;
    unsigned long num_contract_reallocs;
    unsigned char reserved_58[72];
    int error;
    unsigned char reserved_a4[4];
} LHASH;

/* Shrinks a look-up table by one slot, joining the last slot's entries onto the slot they came from.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB65E8.c func_00BB65E8
void contract(LHASH *lh) {
    LHASH_NODE **n;
    LHASH_NODE *n1;
    LHASH_NODE *np;
    /* Take the chain of entries out of the last slot in use. */
    np = lh->b[(lh->p + lh->pmax) - 1];
    lh->b[(lh->p + lh->pmax) - 1] = (void *)0;
    /* The table splits slots in rounds: in a round, p walks from 0 up to pmax, one slot at a time. At the start of a
       round, halve the slot room and step back to the end of the round before (a failed shrink is counted as an error
       and the table is left as it was). */
    if (lh->p == 0) {
        n = (LHASH_NODE **)R_realloc((char *)lh->b, (lh->num_alloc_nodes >> 1) * (sizeof(*n)),
                                     (unsigned int)((sizeof(LHASH_NODE *)) * lh->num_alloc_nodes));
        if (n == ((void *)0)) {
            lh->error++;
            return;
        }
        lh->num_contract_reallocs++;
        lh->num_alloc_nodes /= 2;
        lh->pmax /= 2;
        lh->p = lh->pmax - 1;
        lh->b = n;
    } else {
        lh->p--;
    }
    /* One slot fewer in use; join the taken chain onto the end of slot p, where those entries came from. */
    lh->num_nodes--;
    lh->num_contracts++;
    n1 = lh->b[(int)lh->p];
    if (n1 == ((void *)0)) {
        lh->b[(int)lh->p] = np;
    } else {
        while (n1->next != ((void *)0)) {
            n1 = n1->next;
        }

        n1->next = np;
    }
}
