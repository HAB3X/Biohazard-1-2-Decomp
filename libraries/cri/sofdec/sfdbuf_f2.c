// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdbuf_f2.c */
/* CRI Sofdec buffers: where a ring buffer can be written.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfbuf_RingGetSub(SfdPly *h, int index, SfdBufStat *stat, int id);

/* Gives the free room in one of a decoder's ring areas, as up to two pieces (a ring wraps round from its end to its
   front). Out: always 0. SFBUF_RingGetRoomSiz and sfmps_CopyDstBuft call it while a movie plays, to see where new data
   can go.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdbuf.c SFBUF_RingGetWrite
int SFBUF_RingGetWrite(void *sfd, int index, SfdBufStat *stat) {
    SfdPly *h = sfd;
    return sfbuf_RingGetSub(h, index, stat, 0);
}
