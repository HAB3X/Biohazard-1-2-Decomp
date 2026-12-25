// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_StatPrep.c */
/* CRI Sofdec handles: the step of a movie getting prepared.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_IsPrepEnd(SfdPly *h);
void sfply_AdjustPrepEnd(SfdPly *h);
int sfply_IsStartSync(SfdPly *h);
int sfply_TrStart(SfdPly *h);

/* A decoder's round for a movie that is getting ready (state 1). Once every output is ready, it settles the movie's
   details (sfply_AdjustPrepEnd) and moves to the state that was asked for: 2 (ready) or 3 (standby) as asked; for 4
   (playing) or 6 (ended), it starts the sound and plays (state 4) unless the pictures must still wait for the screen,
   when it stands by (state 3). Out: the state to be in next. sfply_ExecOne runs it on each round while the movie gets
   ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_StatPrep
int sfply_StatPrep(SfdPly *h) {
    int st = h->stat;
    int req = h->reqStat;
    if (sfply_IsPrepEnd(h) == 0) {
        return st;
    }
    sfply_AdjustPrepEnd(h);
    switch (req) {
    case 2:
        st = 2;
        break;
    case 3:
        st = 3;
        break;
    case 4:
    case 6:
        if (sfply_IsStartSync(h) != 0) {
            st = 4;
            sfply_TrStart(h);
        } else {
            st = 3;
        }
        break;
    }
    return st;
}
