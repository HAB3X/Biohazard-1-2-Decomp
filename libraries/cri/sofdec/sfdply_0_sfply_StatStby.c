// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_StatStby.c */
/* CRI Sofdec handles: the step of a prepared movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_IsStartSync(SfdPly *h);
int sfply_TrStart(SfdPly *h);

/* A decoder's round for a movie on standby (state 3): moves to the state that was asked for, 2 (ready) or 3 (standby);
   for 4 (playing) or 6 (ended) it starts the sound and plays (state 4), once the pictures need not wait for the screen.
   Out: the state to be in next. sfply_ExecOne runs it on each round while the movie stands by.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_StatStby
int sfply_StatStby(SfdPly *h) {
    int st = h->stat;
    switch (h->reqStat) {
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
        }
        break;
    }
    return st;
}
