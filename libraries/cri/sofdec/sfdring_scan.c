// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdring_scan.c */
/* CRI Sofdec time stamps (SFPTS): finding the one that belongs to a position.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span);
int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span);

/* Finds the time stamp that belongs to a place in a ring area. (A ring area is a block of memory that is filled from
   the start again once its end is reached; a time stamp in the file says when the data after it should be shown.) A
   place past the end of the area is first moved back by one area length, to where it really lies. A negative place in
   the answer stands for "none". Out: 0.
   Code note: the area's start is taken as h->buf and then indexed; written as &h->buf[index] the compiler adds the
   offset into every load.
   Runs as each picture is decoded while a movie plays (sfmpv_ReadPtsQue).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdring.c SFPTS_ReadPtsQue
int SFPTS_ReadPtsQue(SfdPly *h, int index, unsigned int pos, SfdItem *out) {
    SfdBufEnt *ents = h->buf;       /* see the code note above */
    SfdBufRing *buf;
    SfdRing *ring;
    unsigned int span;
    unsigned int base;

    out->pos = -1;
    buf = &ents[index].u.ring;
    ring = &buf->ptsque;
    span = buf->sup.size;
    base = (unsigned int)buf->sup.buf;
    if (ring->items == 0) {
        return 0;
    }
    /* A place past the area's end is moved back by one area length. */
    sfpts_ReadPtsQueSub(ring, pos < base + span ? pos : pos - span, out, base, span);
    return 0;
}

/* Throws away the time stamps that come before the one belonging to a place, and reads that one, which stays in the
   list.
   Runs as each picture is decoded while a movie plays (from SFPTS_ReadPtsQue).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdring.c sfpts_ReadPtsQueSub
void sfpts_ReadPtsQueSub(SfdRing *ring, unsigned int pos, SfdItem *out, unsigned int base, unsigned int span) {
    int skip;
    int rd;
    if (ring->count == 0) {
        return;
    }
    skip = sfpts_SearchPtsQue(ring, pos, base, span);
    if (skip == -1) {
        return;
    }
    rd = ring->rd + skip;
    if (rd >= ring->size) {
        rd -= ring->size;
    }
    ring->rd = rd;
    ring->count -= skip;
    *out = ring->items[rd];
}

/* Counts how many time stamps in the list stand before the one whose stretch of data holds a given place. The stretch
   may run round the end of the ring. Out: the count, or -1 when none holds it.
   Runs as each picture is decoded while a movie plays (from sfpts_ReadPtsQueSub).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdring.c sfpts_SearchPtsQue
int sfpts_SearchPtsQue(SfdRing *ring, unsigned int pos, unsigned int base, unsigned int span) {
    int size = ring->size;
    unsigned int end = base + span;
    int rd = ring->rd;
    int n;
    SfdItem *item;
    unsigned int start;
    unsigned int stop;
    for (n = 0; n < ring->count; n++) {
        item = &ring->items[rd];
        start = (unsigned int)item->addr;
        stop = start + item->size;
        if (stop <= end) {
            if (pos >= start && pos < stop) {
                return n;
            }
        } else if ((pos >= start && pos < end) || (pos >= base && pos < stop - span)) {
            return n;
        }
        /* Next stamp; after the list's last place, back to its first. */
        rd = (rd + 1 < size) ? rd + 1 : rd + 1 - size;
    }
    return -1;
}
