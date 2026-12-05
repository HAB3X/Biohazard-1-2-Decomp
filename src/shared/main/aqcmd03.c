/* Online packet queue: swapping two queue nodes while sorting.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/aqcmd03.c. */
#include "mh1/types.h"

typedef struct AQNODE {
    struct AQNODE *prev;    /* 0x00 */
    struct AQNODE *next;    /* 0x04 */
    u32 time;               /* 0x08 packet time (sort key) */
    u8 x0C[3];
    u8 flag;                /* 0x0F bit 0x20: node in use */
} AQNODE;

void AQSwap(AQNODE **a, AQNODE **b);

// src: MH1 0x0022F790
void AQSwap(AQNODE **a, AQNODE **b) {
    AQNODE *t = *a;

    *a = *b;
    *b = t;
}
