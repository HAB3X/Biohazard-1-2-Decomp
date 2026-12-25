/* BOTH GAMES | online > connection > packet_queue_swap.c */
/* Online packet queue: swapping two queue nodes while sorting.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/aqcmd03.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/aqcmd.h"

/* AQSwap: AQ stands for online packet queue.
   AQSwap: swaps two entries in the plain list the queue sorts its received commands with (AQ: the message queue between
   consoles). The sort (AQQuickSortSub) uses it to put the commands that came in from the other consoles in order of
   time stamp. In: a and b, the two places in the list.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F790
void AQSwap(AQNODE **a, AQNODE **b) {
    AQNODE *t = *a;

    *a = *b;
    *b = t;
}
