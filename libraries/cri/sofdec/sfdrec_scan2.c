// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_scan2.c */
/* CRI Sofdec seeking (SFSEE): how much of the input was read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gives how many bytes of the movie's input have been read; -1 when that is not known. ("InSj" is CRI's short name for
   the input pipe, the data holder that feeds the decoder.) It follows the input stage's output area to the stage that
   reads from it, and gives that stage's read count.
   Runs from sfsee_ExecFinAnaly, only for a movie with a jump record; neither game gives one.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_GetInSjReadTot
int sfsee_GetInSjReadTot(SfdPly *hn) {
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *bufs = hn->buf;
    SfdBufEnt *buf = &bufs[trn->bufOut[0]];
    int total;

    trn = &trn[buf->outTr];
    total = trn->readTot;
    if (total < 0) {
        total = -1;
    }
    return total;
}
