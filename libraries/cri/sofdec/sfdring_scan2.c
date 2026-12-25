// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdring_scan2.c */
/* CRI Sofdec time stamps (SFPTS): queuing one.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item);

/* Sets a ring area up with no list of time stamps (a time stamp says when the data after it should be shown).
   Runs when a movie decoder's data areas are set up (sfbuf_SetSupSj), as the game sets up a movie player.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdring.c SFPTS_InitPtsQue
void SFPTS_InitPtsQue(void *ringp) {
    SfdRing *ring = ringp;
    ring->items = 0;
    ring->size = 0;
    ring->count = 0;
    ring->wr = 0;
    ring->rd = 0;
}

/* Adds a time stamp to a ring area's list. A stamp whose place is below 0 is "no stamp" and is left out, as is any
   stamp when the area has no list. Out: 0; CRI's error 0xFF000421 when the list is full.
   No C code calls it; one function still in assembly in the game calls it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdring.c SFPTS_WritePtsQue
int SFPTS_WritePtsQue(void *sfd, int index, SfdItem *item, int *full) {
    SfdPly *h = sfd;
    SfdRing *ring;

    if (item->pos < 0) {
        return 0;
    }
    ring = &h->buf[index].u.ring.ptsque;
    if (ring->items == 0) {
        return 0;
    }
    if (sfpts_WritePtsQueSub(ring, item) == -1) {
        return SFLIB_SetErr(h, 0xFF000421);
    }
    return 0;
}
