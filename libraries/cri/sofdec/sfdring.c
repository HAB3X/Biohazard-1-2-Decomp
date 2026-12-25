// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdring.c */
/* CRI Sofdec time stamps (SFPTS): the memory of the video's queue.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfpts_SetupPtsQue(SfdRing *ring, char *buffer, int size);

/* Gives a movie decoder memory for its list of picture time stamps (a time stamp in the movie file says when the
   picture after it should be shown). The list belongs to data area 1, the picture data. Memory of size 0 or none is
   ignored. Out: 0. An invalid decoder record is reported as CRI's error 0xFF000165.
   Nothing in either game calls it; it came with CRI's library.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdring.c SFD_SetVideoPts
int SFD_SetVideoPts(void *sfd, void *data, int size) {
    SfdPly *h = sfd;
    if (data == 0 || size <= 0) {
        return 0;
    }
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000165);
    }
    sfpts_SetupPtsQue(&h->buf[1].u.ring.ptsque, data, size);
    return 0;
}
