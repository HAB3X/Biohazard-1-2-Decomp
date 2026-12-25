// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_SFSEE_ExecServer.c */
/* CRI Sofdec seeking (SFSEE): its server step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfsee_ExecHeadAnaly(SfdPly *hn);
void sfsee_ExecFinAnaly(SfdPly *hn);

/* Gives a movie decoder's jump record one turn of work, if it has one: it finishes reading the header's rates
   (sfsee_ExecHeadAnaly), then learns the size and length from the movie's end (sfsee_ExecFinAnaly).
   Runs over and over while a movie plays (from sfply_ExecOneSub), but does nothing in either game: neither gives a jump
   record.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFSEE_ExecServer
void SFSEE_ExecServer(void *sfd) {
    SfdPly *hn = sfd;
    if (hn->see.rec == 0) {
        return;
    }
    sfsee_ExecHeadAnaly(hn);
    sfsee_ExecFinAnaly(hn);
}
