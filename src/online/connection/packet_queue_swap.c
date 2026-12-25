/* BOTH GAMES | online > connection > packet_queue_swap.c */
/* Online packet queue: swapping two queue nodes while sorting.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/aqcmd03.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/aqcmd.h"

/* AQSwap: swaps two entries of the list of network packets waiting to be sent (AQ: online packet queue). The sorting
   code uses it to put the packets in order. In: a and b, the two places in the list.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F790
void AQSwap(AQNODE **a, AQNODE **b) {
    AQNODE *t = *a;

    *a = *b;
    *b = t;
}
