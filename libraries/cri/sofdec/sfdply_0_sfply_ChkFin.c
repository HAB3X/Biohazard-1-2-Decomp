// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_ChkFin.c */
/* CRI Sofdec handles: looking for the end of a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_IsEtime(SfdPly *h);
int sfply_IsEtrg(SfdPly *h);
int sfply_IsStagnant(SfdPly *h);
int sfply_IsPlayTimeAutoStop(SfdPly *h);
int sfply_Fin(SfdPly *h);

/* Ends a playing movie when any of four things has happened: the end time the game set has passed, the outputs have
   finished by the chosen rule, the clock has stopped moving, or the playing-time limit is reached. Out: what sfply_Fin
   gives (0, or the stages' error); 0 when none has happened. sfply_StatPlay calls it on each round while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_ChkFin
int sfply_ChkFin(SfdPly *h) {
    if (sfply_IsEtime(h) != 0 || sfply_IsEtrg(h) != 0 || sfply_IsStagnant(h) != 0 || sfply_IsPlayTimeAutoStop(h) != 0) {
        return sfply_Fin(h);
    }
    return 0;
}
