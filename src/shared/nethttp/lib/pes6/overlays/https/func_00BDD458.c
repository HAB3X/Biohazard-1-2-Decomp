// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: library code: cleanup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD458.c. */

#include "pes6/m2c.h"

/* X509_OBJECT */
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 data;
} StoreObject;

M2C_UNK R_free(void *);

M2C_UNK X509_free(s32);

// src: PES6 src/overlays/https/func_00BDD458.c func_00BDD458
void cleanup(void *arg0) {
    if (((StoreObject *)arg0)->type == 1) {
        X509_free(((StoreObject *)arg0)->data);
    }
    R_free(arg0);
}
