// cc: ee-gcc2.96 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7540.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD7540 ll_append_tail

#include "pes6/https/ssleay_091b_types.h"

typedef struct cipher_order_st {
    SSL_CIPHER *cipher;
    int active;
    int dead;
    struct cipher_order_st *next;
    struct cipher_order_st *prev;
} CIPHER_ORDER;

// src: PES6 src/overlays/https/func_00BD7540.c func_00BD7540
void func_00BD7540(CIPHER_ORDER **head, CIPHER_ORDER *curr, CIPHER_ORDER **tail) {
    if (curr == (*tail))
        return;
    if (curr == (*head))
        *head = curr->next;
    if (curr->prev != 0)
        curr->prev->next = curr->next;
    if (curr->next != 0)
        curr->next->prev = curr->prev;
    (*tail)->next = curr;
    curr->prev = *tail;
    curr->next = (void *)0;
    *tail = curr;
}
