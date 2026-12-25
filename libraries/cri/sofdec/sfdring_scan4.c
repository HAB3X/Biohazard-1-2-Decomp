// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdring_scan4.c */
/* CRI Sofdec time stamps (SFPTS): adding one to a queue.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Adds a time stamp to a list. Out: 0, or -1 when the list is full.
   Runs from SFPTS_WritePtsQue, while a movie plays.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdring.c sfpts_WritePtsQueSub
int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item) {
    int wr;
    if (ring->count == ring->size) {
        return -1;
    }
    wr = ring->wr;
    ring->items[wr] = *item;
    /* Next place; after the list's last place, back to its first. */
    ring->wr = (wr + 1 < ring->size) ? wr + 1 : wr - ring->size + 1;
    ring->count++;
    return 0;
}
